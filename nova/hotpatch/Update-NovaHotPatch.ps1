# Nova 输入法轻量覆盖热更新脚本（仅替换变更的 DLL/EXE/Lua/YAML，保留大模型与全部个人配置/插件）
#Requires -Version 5.1
$ErrorActionPreference = 'Stop'

# 1. 自动提权到管理员（修改 C:\Program Files\Nova 需要管理员权限）
$principal = New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())
if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    Write-Host "[Nova 热更新] 正在请求管理员权限..." -ForegroundColor Yellow
    $argList = "-NoProfile -ExecutionPolicy Bypass -File `"$PSCommandPath`""
    Start-Process -FilePath "powershell.exe" -ArgumentList $argList -Verb RunAs
    exit 0
}

$PatchDir = Split-Path -Parent $PSCommandPath
$Stamp = Get-Date -Format "yyyyMMdd_HHmmss"

Write-Host "=====================================================" -ForegroundColor Cyan
Write-Host "  Nova 星语输入法 · CAD/游戏/混输增强版 轻量热更新" -ForegroundColor Cyan
Write-Host "=====================================================" -ForegroundColor Cyan
Write-Host ""

# 2. 自动定位本机已安装的 Nova 目录
function Find-NovaInstallDir {
    foreach ($regPath in @(
        'HKLM:\SOFTWARE\WOW6432Node\Nova\Weasel',
        'HKLM:\SOFTWARE\Nova\Weasel',
        'HKCU:\Software\Nova\Weasel'
    )) {
        if (Test-Path $regPath) {
            $root = (Get-ItemProperty -Path $regPath -ErrorAction SilentlyContinue).WeaselRoot
            if ($root -and (Test-Path (Join-Path $root 'NovaServer.exe'))) {
                return $root
            }
        }
    }
    $base = Join-Path $env:ProgramFiles 'Nova'
    if (Test-Path $base) {
        $candidates = Get-ChildItem -Path $base -Directory -Filter 'nova-*' |
            Where-Object { Test-Path (Join-Path $_.FullName 'NovaServer.exe') } |
            Sort-Object LastWriteTime -Descending
        if ($candidates) { return $candidates[0].FullName }
    }
    return $null
}

$InstallDir = Find-NovaInstallDir
if (-not $InstallDir) {
    Write-Host "[错误] 未找到已安装的 Nova 输入法目录（C:\Program Files\Nova\nova-*）。" -ForegroundColor Red
    Write-Host "请先安装一次完整版 Nova 安装包，之后升级均可使用本轻量补丁。" -ForegroundColor Yellow
    Read-Host "按回车键退出"
    exit 1
}

Write-Host "[1/5] 已定位安装目录: $InstallDir" -ForegroundColor Green

# 3. 优雅停止 NovaServer.exe
Write-Host "[2/5] 正在停止 NovaServer.exe..." -ForegroundColor Green
$ServerExe = Join-Path $InstallDir 'NovaServer.exe'
if (Test-Path $ServerExe) {
    try { Start-Process -FilePath $ServerExe -ArgumentList '/q' -WindowStyle Hidden -Wait -ErrorAction SilentlyContinue } catch {}
}
Start-Sleep -Milliseconds 600
Get-Process -Name 'NovaServer', 'WeaselServer' -ErrorAction SilentlyContinue | Stop-Process -Force -ErrorAction SilentlyContinue
Start-Sleep -Milliseconds 400

# 清理此前热更新残留且现已解锁的 *.old.* 文件
Get-ChildItem -Path $InstallDir -Filter '*.old.*' -File -ErrorAction SilentlyContinue | ForEach-Object {
    try { Remove-Item -Path $_.FullName -Force -ErrorAction Stop } catch {}
}

# 4. 备份并覆盖文件（被占用 DLL 自动采用 Windows 安全热替换：先改名再写入）
$BackupDir = Join-Path $InstallDir ("_hotpatch_backup_" + $Stamp)
New-Item -ItemType Directory -Path $BackupDir -Force | Out-Null

$LockedDllSwapped = @()

function Replace-FileSafe {
    param(
        [string]$Source,
        [string]$Dest
    )
    if (-not (Test-Path $Source)) { return }
    $destParent = Split-Path -Parent $Dest
    if (-not (Test-Path $destParent)) {
        New-Item -ItemType Directory -Path $destParent -Force | Out-Null
    }
    if (Test-Path $Dest) {
        $rel = $Dest.Substring($InstallDir.Length).TrimStart('\')
        $bakTarget = Join-Path $BackupDir $rel
        $bakParent = Split-Path -Parent $bakTarget
        if (-not (Test-Path $bakParent)) { New-Item -ItemType Directory -Path $bakParent -Force | Out-Null }
        try { Copy-Item -Path $Dest -Destination $bakTarget -Force -ErrorAction SilentlyContinue } catch {}
    }
    try {
        Copy-Item -Path $Source -Destination $Dest -Force -ErrorAction Stop
        Write-Host "  [OK] 已更新 $(Split-Path -Leaf $Dest)" -ForegroundColor Gray
    } catch {
        # 文件正被资源管理器/AutoCAD 等进程加载：Windows 允许对加载中的 DLL 改名再写入新文件
        $oldName = "$Dest.old.$Stamp"
        Move-Item -Path $Dest -Destination $oldName -Force -ErrorAction Stop
        Copy-Item -Path $Source -Destination $Dest -Force -ErrorAction Stop
        $script:LockedDllSwapped += (Split-Path -Leaf $Dest)
        Write-Host "  [热替换] $(Split-Path -Leaf $Dest) 正在使用中，已改名旧文件并写入新版本" -ForegroundColor Yellow
    }
}

Write-Host "[3/5] 正在覆盖核心程序、DLL 与混输/v模式脚本..." -ForegroundColor Green
foreach ($bin in @('weasel.dll', 'weaselx64.dll', 'NovaServer.exe', 'rime.dll', 'WeaselDeployer.exe')) {
    Replace-FileSafe -Source (Join-Path $PatchDir $bin) -Dest (Join-Path $InstallDir $bin)
}

$PatchData = Join-Path $PatchDir 'data'
if (Test-Path $PatchData) {
    Get-ChildItem -Path $PatchData -Recurse -File | ForEach-Object {
        $relPath = $_.FullName.Substring($PatchData.Length).TrimStart('\')
        Replace-FileSafe -Source $_.FullName -Dest (Join-Path (Join-Path $InstallDir 'data') $relPath)
    }
}

# 5. 触发 Rime 重新部署并重启 NovaServer.exe
Write-Host "[4/5] 正在重新部署输入方案（生效 nova.schema.yaml 与 Lua 脚本）..." -ForegroundColor Green
$UserNovaBuild = Join-Path $env:APPDATA 'Nova\build\nova.schema.yaml'
if (Test-Path $UserNovaBuild) {
    try { Remove-Item -Path $UserNovaBuild -Force -ErrorAction SilentlyContinue } catch {}
}
$DeployerExe = Join-Path $InstallDir 'WeaselDeployer.exe'
if (Test-Path $DeployerExe) {
    $p = Start-Process -FilePath $DeployerExe -ArgumentList '/deploy' -PassThru -WindowStyle Hidden
    $null = $p.WaitForExit(30000)
}

Write-Host "[5/5] 正在重新启动 NovaServer.exe..." -ForegroundColor Green
if (Test-Path $ServerExe) {
    # 通过当前桌面 explorer.exe 以普通用户权限拉起，避免提权残留导致普通应用无法连上服务
    try {
        Start-Process -FilePath 'explorer.exe' -ArgumentList "`"$ServerExe`""
    } catch {
        Start-Process -FilePath $ServerExe -WorkingDirectory $InstallDir
    }
}

Write-Host ""
Write-Host "=====================================================" -ForegroundColor Green
Write-Host "  更新完成！备份已保存在: $BackupDir" -ForegroundColor Green
if ($LockedDllSwapped.Count -gt 0) {
    Write-Host "  提示: $($LockedDllSwapped -join ', ') 已采用热替换方式更新。" -ForegroundColor Yellow
    Write-Host "        如 AutoCAD 或游戏之前已打开，请重启该软件以加载新版光标追踪 DLL。" -ForegroundColor Yellow
}
Write-Host "  你的个人词库、nova_app_rules.ini 和已安装模型插件均已完整保留。" -ForegroundColor Cyan
Write-Host "=====================================================" -ForegroundColor Green
Write-Host ""
Read-Host "按回车键关闭窗口"

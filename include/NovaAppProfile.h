#pragma once
// Nova CAD / Game / DCC per-app rules & game overlay anchor configuration.
// Header-only and safe under MSVC /Zc:threadSafeInit- (uses compile-time
// constexpr tables; zero static non-trivial initializers).
//
// Config file: %APPDATA%\Nova\nova_app_rules.ini
// Auto-created with documented defaults on first load; hot-reloaded every 3s.

#include <windows.h>
#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace nova {

enum class AppKind {
  kNormal = 0,
  kCad = 1,
  kDcc = 2,
  kGame = 3,
};

enum class CadMode : int {
  // 1-2 letters and ~220 CAD commands -> Space sends raw ASCII + real Space;
  // >=3-letter non-CAD pinyin/shuangpin -> Space commits Chinese directly;
  // Tab / 1-6 always commit Chinese; Enter sends raw ASCII + real Enter.
  kSmart = 0,
  // Space always sends raw ASCII + real Space; Tab / 1-6 commit Chinese.
  kTabOnly = 1,
};

enum class GameChatGate : int {
  kOff = 0,
  kEnterOnly = 1,
  kEnterYU = 2,
  kEnterYTU = 3,
};

enum class PopupPosition : int {
  kBelow = 0,  // Always prefer below caret; flip above only if clipped
  kAuto = 1,   // Nova upstream behavior (flips above in lower 1/3 of screen)
  kAbove = 2,  // Always prefer above caret
};

struct AppRulesConfig {
  bool cad_enabled = true;
  CadMode cad_mode = CadMode::kSmart;
  bool cad_hide_short_popup = true;

  bool game_enabled = true;
  GameChatGate game_chat_gate = GameChatGate::kEnterYTU;
  bool game_auto_caret_unlock = true;
  bool game_force_overlay = true;
  int game_anchor_bottom_pct = 12;
  bool game_always_safe_anchor = false;

  PopupPosition ui_popup_position = PopupPosition::kBelow;
  bool ui_classic_bar = true;

  std::vector<std::string> extra_cad_exes;
  std::vector<std::string> extra_cad_commands;
  std::vector<std::string> extra_game_exes;
};

namespace detail {

inline std::string ToLowerAscii(std::string s) {
  for (char& ch : s) {
    if (ch >= 'A' && ch <= 'Z')
      ch = static_cast<char>(ch - 'A' + 'a');
  }
  return s;
}

inline std::string TrimAscii(const std::string& s) {
  size_t b = 0;
  while (b < s.size() &&
         (s[b] == ' ' || s[b] == '\t' || s[b] == '\r' || s[b] == '\n'))
    ++b;
  size_t e = s.size();
  while (e > b &&
         (s[e - 1] == ' ' || s[e - 1] == '\t' || s[e - 1] == '\r' ||
          s[e - 1] == '\n'))
    --e;
  return s.substr(b, e - b);
}

inline std::vector<std::string> SplitCsvLower(const std::string& val) {
  std::vector<std::string> out;
  std::string cur;
  for (char ch : val) {
    if (ch == ',' || ch == ';' || ch == ' ' || ch == '\t') {
      if (!cur.empty()) {
        out.push_back(ToLowerAscii(cur));
        cur.clear();
      }
    } else {
      cur.push_back(ch);
    }
  }
  if (!cur.empty())
    out.push_back(ToLowerAscii(cur));
  return out;
}

inline bool ContainsInArray(const char* const* arr,
                            size_t count,
                            const std::string& key) {
  for (size_t i = 0; i < count; ++i) {
    if (key == arr[i])
      return true;
  }
  return false;
}

inline bool ContainsInVec(const std::vector<std::string>& vec,
                          const std::string& key) {
  for (const auto& item : vec) {
    if (item == key)
      return true;
  }
  return false;
}

// CAD engineering software (Space-confirmed command-line workflow)
static constexpr const char* const kCadExes[] = {
    "acad.exe",       "acadlt.exe",     "zwcad.exe",     "gcad.exe",
    "gstarcad.exe",   "bricscad.exe",   "draftsight.exe", "revit.exe",
    "rhino.exe",      "sketchup.exe",   "3dsmax.exe",    "sldworks.exe",
    "ugraf.exe",      "cnext.exe",      "xtop.exe",      "inventor.exe",
    "archicad.exe",   "vectorworks.exe", "caxa.exe",     "eb.exe",
};

// Single-key DCC tools (no-Space shortcuts like B/V/G/R/X): default English
static constexpr const char* const kDccExes[] = {
    "photoshop.exe",          "illustrator.exe", "afterfx.exe",
    "adobe premiere pro.exe", "indesign.exe",    "lightroom.exe",
    "blender.exe",            "maya.exe",        "c4d.exe",
    "cinema 4d.exe",          "figma.exe",       "zbrush.exe",
};

// Game launchers / stores: NOT combat games (allow normal typing in search/chat)
static constexpr const char* const kGameLauncherExes[] = {
    "steam.exe",
    "steamwebhelper.exe",
    "epicgameslauncher.exe",
    "epicwebhelper.exe",
    "battle.net.exe",
    "wegame.exe",
    "wegamelauncher.exe",
    "riotclientservices.exe",
    "riotclientuxrender.exe",
    "leagueclientuxrender.exe",
    "eadesktop.exe",
    "ubisoftconnect.exe",
    "upc.exe",
    "gog galaxy.exe",
    "hyp.exe",
};

// Popular PC games
static constexpr const char* const kGameExes[] = {
    "cs2.exe",
    "csgo.exe",
    "dota2.exe",
    "valorant-win64-shipping.exe",
    "league of legends.exe",
    "tslgame.exe",
    "pubg.exe",
    "overwatch.exe",
    "r5apex.exe",
    "naraka.exe",
    "yuanshen.exe",
    "genshinimpact.exe",
    "starrail.exe",
    "zenlesszonezero.exe",
    "wuthering waves.exe",
    "client-win64-shipping.exe",
    "b1-win64-shipping.exe",
    "eldenring.exe",
    "cyberpunk2077.exe",
    "bg3.exe",
    "bg3_dx11.exe",
    "palworld-win64-shipping.exe",
    "helldivers2.exe",
    "monsterhunterwilds.exe",
    "monsterhunterworld.exe",
    "gta5.exe",
    "rdr2.exe",
    "minecraft.exe",
    "javaw.exe",
    "deltaforceclient-win64-shipping.exe",
    "marvel-win64-shipping.exe",
    "poe2.exe",
    "pathofexile.exe",
    "pathofexilesteam.exe",
    "destiny2.exe",
    "warframe.x64.exe",
    "rustclient.exe",
    "escapefromtarkov.exe",
    "wow.exe",
    "wowclassic.exe",
    "ffxiv_dx11.exe",
    "d2r.exe",
    "diablo iv.exe",
    "crossfire.exe",
    "dnf.exe",
    "nz.exe",
    "lostark.exe",
    "rainbowsix.exe",
    "rainbowsix_vulkan.exe",
    "cod.exe",
    "bf2042.exe",
    "deadlock.exe",
    "project8.exe",
};

// Path substrings that strongly identify game executables
static constexpr const char* const kGamePathSubstrs[] = {
    "-win64-shipping",  "ue4game",       "ue5game",     "unityplayer",
    "steamapps\\common", "epic games\\", "wegameapps\\", "riot games\\",
    "xboxgames\\",      "mihoyo\\",      "hoyoverse\\",
};

// 2-letter consonant-only CAD shortcuts that are never valid Quanpin syllables
// (suppress popup flicker when hide_short_popup=1)
static constexpr const char* const kCadShortSilentPairs[] = {
    "tr", "pl", "xl", "cp", "mv", "sc", "br", "dr", "gr", "pr", "st", "sp",
    "cl", "bl", "vw", "qs", "qc", "dt", "mt", "lt", "lw", "vp", "wb", "xr",
    "dd", "bh", "ml", "ch", "sh", "zh", "fr", "fl", "cr", "sl", "sn", "sw",
    "tx", "uc", "xc", "xf", "pt", "ps", "ms", "os", "op", "ed", "el", "ex",
    "ar", "al", "aa", "ap",
};

// Comprehensive >=3-letter AutoCAD / ZWCAD / GstarCAD / Revit / Rhino commands
// & common engineering tokens: Space commits raw ASCII + passes real Space.
static constexpr const char* const kCadCommands[] = {
    // Draw & modify aliases
    "rec", "rect", "rectang", "rectangle", "pol", "polygon", "spl", "spline",
    "ell", "ellipse", "don", "donut", "ray", "xli", "xline", "mli", "mline",
    "arc", "cir", "circle", "line", "pli", "pline", "rev", "revcloud",
    "ext", "extrude", "fil", "fillet", "cha", "chamfer", "off", "offset",
    "mir", "mirror", "rot", "rotate", "sca", "scale", "str", "stretch",
    "len", "lengthen", "div", "divide", "mea", "measure", "reg", "region",
    "uni", "union", "sub", "subtract", "int", "intersect", "sol", "solid",
    "arr", "array", "exp", "explode", "tri", "trim", "brk", "break",
    "joi", "join", "ped", "pedit", "hat", "hatch", "hed", "hatchedit",
    "bnd", "boundary", "wip", "wipeout", "align", "mov", "move",
    "cop", "copy", "era", "erase", "del", "delete", "und", "undo",
    "red", "redo", "oof", "oops", "chg", "change", "chp", "chprop",
    // Dimension & annotation aliases
    "dim", "dli", "dimlinear", "dal", "dimaligned", "dra", "dimradius",
    "ddi", "dimdiameter", "dan", "dimangular", "dar", "dimarc", "dco",
    "dimcontinue", "dba", "dimbaseline", "dce", "dimcenter", "ded",
    "dimedit", "dst", "dimstyle", "dor", "dimordinate", "djo", "dimjogged",
    "mte", "mtext", "dte", "dtext", "tex", "text", "tab", "table",
    "lea", "leader", "mle", "mleader", "qle", "qleader", "sty", "style",
    "tol", "tolerance", "fiel", "field", "spe", "spell", "fin", "find",
    // Layer, block, xref, properties
    "lay", "layer", "lman", "layoff", "layon", "layiso", "layuniso",
    "layfrz", "laythw", "laylck", "layulk", "laycur", "laymch", "laydel",
    "laymrg", "laywalk", "blk", "block", "wbl", "wblock", "ins", "insert",
    "att", "attdef", "ate", "attedit", "ref", "refedit", "xre", "xref",
    "xcl", "xclip", "xbi", "xbind", "img", "image", "pdf", "pdfattach",
    "mat", "matchprop", "pro", "prop", "properties", "qse", "qselect",
    "grp", "group", "ung", "ungroup", "iso", "isolateobjects",
    // Inquiry, view, 3D, utility
    "dis", "dist", "are", "area", "lis", "list", "mas", "massprop",
    "tim", "time", "sta", "status", "set", "setvar", "cal", "calc",
    "zoo", "zoom", "pan", "orb", "3do", "3dorbit", "3df", "3dface",
    "3dp", "3dpoly", "3dm", "3dmove", "3dr", "3drotate", "3ds", "3dscale",
    "box", "cyl", "cylinder", "sph", "sphere", "wed", "wedge", "tor", "torus",
    "swe", "sweep", "lof", "loft", "sli", "slice", "shell",
    "pre", "presspull", "preview", "plt", "plot", "pub", "publish",
    "pur", "purge", "aud", "audit", "recover", "sav", "save", "saveas",
    "qsa", "qsave", "ope", "open", "new", "clo", "close", "exi", "exit",
    "qui", "quit", "rea", "regen", "regenall", "redr", "redraw",
    "shademode", "hid", "hide", "render", "lig", "light",
    "cam", "camera", "vpo", "vports", "ucs", "pla", "plan", "dvi", "dview",
    "vie", "view", "uni", "units", "lim", "limits", "osn", "osnap",
    "ort", "ortho", "gri", "grid", "sna", "snap", "pol", "polar",
    "menu", "cui", "app", "appload", "vli", "vlide", "scr", "script",
    "overkill", "burst", "flatten", "tcount", "txt2mtxt", "txtexp",
    "ncopy", "mocoro", "superhatch", "mkltype", "mkshape", "etran",
    // Common engineering / file extensions
    "cad", "dwg", "dxf", "dwt", "bak", "bim", "cnc", "stl", "obj", "fbx",
    "stp", "step", "igs", "iges", "xyz", "rgb", "dpi", "fps", "cmd",
};

inline std::wstring GetConfigFilePath() {
  wchar_t appdata[MAX_PATH] = {0};
  const DWORD len = ::GetEnvironmentVariableW(L"APPDATA", appdata, MAX_PATH);
  if (len > 0 && len < MAX_PATH) {
    std::wstring dir(appdata, len);
    dir += L"\\Nova";
    ::CreateDirectoryW(dir.c_str(), nullptr);
    return dir + L"\\nova_app_rules.ini";
  }
  return L"";
}

inline void EnsureDefaultConfigFile(const std::wstring& path) {
  if (path.empty())
    return;
  if (::GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES)
    return;
  HANDLE hf = ::CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ,
                            nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (hf == INVALID_HANDLE_VALUE)
    return;
  static constexpr const char kDefaultIni[] =
      "; Nova CAD & Game Enhancement Rules (UTF-8, hot-reloads every 3s)\r\n"
      "; Changes here never affect Nova's GPT-2 model or plugins.\r\n"
      "\r\n"
      "[cad]\r\n"
      "enabled=1\r\n"
      "; mode: smart = 1-2 letters & CAD commands send English+Space, >=3-letter pinyin commits Chinese on Space, Tab/1-6 always commit Chinese, Enter sends raw English+Enter\r\n"
      ";       tab_only = Space always sends English+Space to CAD, Tab/1-6 commit Chinese\r\n"
      "mode=smart\r\n"
      "; Hide candidate bar flash on 1-letter / consonant-only CAD shortcuts (l, e, tr, pl)\r\n"
      "hide_short_popup=1\r\n"
      "; Extra CAD exe names (comma-separated, e.g. mycad.exe,pkpm.exe)\r\n"
      "extra_exes=\r\n"
      "; Extra CAD commands that should always send English+Space (comma-separated)\r\n"
      "extra_commands=\r\n"
      "\r\n"
      "[game]\r\n"
      "enabled=1\r\n"
      "; chat_gate: enter_y_t_u (Enter/Y/T/U open chat Chinese, default)\r\n"
      ";            enter_y_u   (Enter/Y/U open chat Chinese)\r\n"
      ";            enter_only  (only Enter opens chat Chinese)\r\n"
      ";            off         (disable game chat gate)\r\n"
      "chat_gate=enter_y_t_u\r\n"
      "; Automatically unlock Chinese in games whenever a live text caret is detected\r\n"
      "; (IMM32 / Win32 Caret / MSAA / TSF GetTextExt) — allows mouse-clicking lobby chat\r\n"
      "; boxes without pressing Enter/Y first, and auto-relocks English when leaving chat\r\n"
      "auto_caret_unlock=1\r\n"
      "; Force safe topmost non-activating overlay in games (zero D3D/Vulkan DLL injection)\r\n"
      "force_overlay=1\r\n"
      "; Bottom-center fallback anchor distance from monitor bottom (5..40 percent)\r\n"
      "safe_anchor_bottom_pct=12\r\n"
      "; Set to 1 if a game reports jumping caret coordinates and you prefer fixed bottom-center\r\n"
      "always_safe_anchor=0\r\n"
      "; Extra game exe names (comma-separated)\r\n"
      "extra_exes=\r\n"
      "\r\n"
      "[ui]\r\n"
      "; popup_position: below = prefer below caret (default, never covers text above)\r\n"
      ";                 auto  = Nova default (flips above in lower 1/3 of screen)\r\n"
      ";                 above = prefer above caret\r\n"
      "popup_position=below\r\n"
      "; classic_bar: 1 = traditional continuous horizontal candidate bar (Google/Sogou style, default)\r\n"
      ";              0 = Nova segmented word-block tree view\r\n"
      "classic_bar=1\r\n";
  DWORD written = 0;
  ::WriteFile(hf, kDefaultIni, static_cast<DWORD>(sizeof(kDefaultIni) - 1),
              &written, nullptr);
  ::CloseHandle(hf);
}

}  // namespace detail

inline AppRulesConfig LoadAppRulesConfig(bool allow_create = false) {
  AppRulesConfig cfg;
  const std::wstring path = detail::GetConfigFilePath();
  if (path.empty())
    return cfg;
  if (allow_create)
    detail::EnsureDefaultConfigFile(path);

  HANDLE hf = ::CreateFileW(path.c_str(), GENERIC_READ,
                            FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (hf == INVALID_HANDLE_VALUE)
    return cfg;
  LARGE_INTEGER fsz = {};
  if (!::GetFileSizeEx(hf, &fsz) || fsz.QuadPart <= 0 ||
      fsz.QuadPart > 256 * 1024) {
    ::CloseHandle(hf);
    return cfg;
  }
  std::string content(static_cast<size_t>(fsz.QuadPart), '\0');
  DWORD bytes_read = 0;
  const BOOL ok = ::ReadFile(hf, &content[0], static_cast<DWORD>(content.size()),
                             &bytes_read, nullptr);
  ::CloseHandle(hf);
  if (!ok)
    return cfg;
  content.resize(bytes_read);
  // Strip UTF-8 BOM if present
  if (content.size() >= 3 && static_cast<unsigned char>(content[0]) == 0xEF &&
      static_cast<unsigned char>(content[1]) == 0xBB &&
      static_cast<unsigned char>(content[2]) == 0xBF) {
    content.erase(0, 3);
  }

  std::istringstream iss(content);
  std::string line;
  std::string section;
  while (std::getline(iss, line)) {
    std::string trimmed = detail::TrimAscii(line);
    if (trimmed.empty() || trimmed[0] == ';' || trimmed[0] == '#')
      continue;
    if (trimmed.front() == '[' && trimmed.back() == ']') {
      section = detail::ToLowerAscii(
          detail::TrimAscii(trimmed.substr(1, trimmed.size() - 2)));
      continue;
    }
    const size_t eq = trimmed.find('=');
    if (eq == std::string::npos)
      continue;
    const std::string key =
        detail::ToLowerAscii(detail::TrimAscii(trimmed.substr(0, eq)));
    const std::string val = detail::TrimAscii(trimmed.substr(eq + 1));
    const std::string val_low = detail::ToLowerAscii(val);
    const bool bool_val =
        (val_low == "1" || val_low == "true" || val_low == "yes" ||
         val_low == "on");

    if (section == "cad") {
      if (key == "enabled")
        cfg.cad_enabled = bool_val;
      else if (key == "mode")
        cfg.cad_mode = (val_low == "tab_only") ? CadMode::kTabOnly
                                               : CadMode::kSmart;
      else if (key == "hide_short_popup")
        cfg.cad_hide_short_popup = bool_val;
      else if (key == "extra_exes")
        cfg.extra_cad_exes = detail::SplitCsvLower(val);
      else if (key == "extra_commands")
        cfg.extra_cad_commands = detail::SplitCsvLower(val);
    } else if (section == "game") {
      if (key == "enabled")
        cfg.game_enabled = bool_val;
      else if (key == "chat_gate") {
        if (val_low == "off" || val_low == "0" || val_low == "none")
          cfg.game_chat_gate = GameChatGate::kOff;
        else if (val_low == "enter_only")
          cfg.game_chat_gate = GameChatGate::kEnterOnly;
        else if (val_low == "enter_y_u")
          cfg.game_chat_gate = GameChatGate::kEnterYU;
        else
          cfg.game_chat_gate = GameChatGate::kEnterYTU;
      } else if (key == "auto_caret_unlock")
        cfg.game_auto_caret_unlock = bool_val;
      else if (key == "force_overlay")
        cfg.game_force_overlay = bool_val;
      else if (key == "safe_anchor_bottom_pct") {
        int pct = std::atoi(val.c_str());
        if (pct < 5)
          pct = 5;
        if (pct > 40)
          pct = 40;
        cfg.game_anchor_bottom_pct = pct;
      } else if (key == "always_safe_anchor")
        cfg.game_always_safe_anchor = bool_val;
      else if (key == "extra_exes")
        cfg.extra_game_exes = detail::SplitCsvLower(val);
    } else if (section == "ui") {
      if (key == "popup_position") {
        if (val_low == "auto")
          cfg.ui_popup_position = PopupPosition::kAuto;
        else if (val_low == "above" || val_low == "top")
          cfg.ui_popup_position = PopupPosition::kAbove;
        else
          cfg.ui_popup_position = PopupPosition::kBelow;
      } else if (key == "classic_bar") {
        cfg.ui_classic_bar = bool_val;
      }
    }
  }
  return cfg;
}

inline AppKind ClassifyExeAndPath(const std::string& exe_lower,
                                  const std::string& full_path_lower,
                                  const AppRulesConfig& cfg) {
  if (exe_lower.empty())
    return AppKind::kNormal;
  if (detail::ContainsInVec(cfg.extra_cad_exes, exe_lower) ||
      detail::ContainsInArray(detail::kCadExes,
                              sizeof(detail::kCadExes) /
                                  sizeof(detail::kCadExes[0]),
                              exe_lower)) {
    return AppKind::kCad;
  }
  if (detail::ContainsInArray(detail::kDccExes,
                              sizeof(detail::kDccExes) /
                                  sizeof(detail::kDccExes[0]),
                              exe_lower)) {
    return AppKind::kDcc;
  }
  if (detail::ContainsInVec(cfg.extra_game_exes, exe_lower))
    return AppKind::kGame;
  if (detail::ContainsInArray(detail::kGameLauncherExes,
                              sizeof(detail::kGameLauncherExes) /
                                  sizeof(detail::kGameLauncherExes[0]),
                              exe_lower)) {
    return AppKind::kNormal;
  }
  if (detail::ContainsInArray(detail::kGameExes,
                              sizeof(detail::kGameExes) /
                                  sizeof(detail::kGameExes[0]),
                              exe_lower)) {
    return AppKind::kGame;
  }
  if (!full_path_lower.empty()) {
    std::string norm = full_path_lower;
    for (char& ch : norm) {
      if (ch == '/')
        ch = '\\';
    }
    const size_t n =
        sizeof(detail::kGamePathSubstrs) / sizeof(detail::kGamePathSubstrs[0]);
    for (size_t i = 0; i < n; ++i) {
      if (norm.find(detail::kGamePathSubstrs[i]) != std::string::npos)
        return AppKind::kGame;
    }
  }
  return AppKind::kNormal;
}

inline AppKind ClassifyAppName(const std::string& app_name,
                               const AppRulesConfig& cfg) {
  return ClassifyExeAndPath(detail::ToLowerAscii(app_name), std::string(), cfg);
}

inline AppKind ClassifyCurrentProcess(const AppRulesConfig& cfg) {
  wchar_t wpath[MAX_PATH] = {0};
  const DWORD len = ::GetModuleFileNameW(nullptr, wpath, MAX_PATH);
  if (len == 0 || len >= MAX_PATH)
    return AppKind::kNormal;
  int u8len = ::WideCharToMultiByte(CP_UTF8, 0, wpath, static_cast<int>(len),
                                    nullptr, 0, nullptr, nullptr);
  if (u8len <= 0)
    return AppKind::kNormal;
  std::string path(static_cast<size_t>(u8len), '\0');
  ::WideCharToMultiByte(CP_UTF8, 0, wpath, static_cast<int>(len), &path[0],
                        u8len, nullptr, nullptr);
  path = detail::ToLowerAscii(path);
  const size_t slash = path.find_last_of("\\/");
  const std::string exe =
      (slash != std::string::npos) ? path.substr(slash + 1) : path;
  return ClassifyExeAndPath(exe, path, cfg);
}

inline bool IsCadCommand(const std::string& raw, const AppRulesConfig& cfg) {
  const std::string low = detail::ToLowerAscii(detail::TrimAscii(raw));
  if (low.empty())
    return false;
  if (detail::ContainsInVec(cfg.extra_cad_commands, low))
    return true;
  return detail::ContainsInArray(detail::kCadCommands,
                                 sizeof(detail::kCadCommands) /
                                     sizeof(detail::kCadCommands[0]),
                                 low);
}

// Decides whether pressing Space while composing in CAD should commit raw ASCII
// and pass real Space to CAD (true), or commit Chinese via Nova (false).
inline bool ShouldCadSpaceSendRaw(const std::string& raw,
                                  CadMode mode,
                                  const AppRulesConfig& cfg) {
  const std::string s = detail::TrimAscii(raw);
  if (s.empty())
    return false;
  if (mode == CadMode::kTabOnly)
    return true;
  // 1-2 letter commands (l, e, m, c, o, s, x, tr, co, mi, ma, la, di, pl...)
  if (s.size() <= 2)
    return true;
  // Uppercase start, digits, underscores, slashes, or punctuation -> technical
  // CAD token (e.g. 3do, T20, L1, @100,200)
  for (char ch : s) {
    if (ch < 'a' || ch > 'z') {
      if (ch != '\'')  // allow pinyin syllable separator ' (xi'an)
        return true;
    }
  }
  if (IsCadCommand(s, cfg))
    return true;
  return false;
}

// Suppress candidate popup flash for 1-letter and consonant-only 2-letter CAD
// shortcuts while still letting >=3-letter pinyin and vowel pairs (e.g. mi) show
// candidates for Tab / 1-6 selection.
inline bool ShouldCadSuppressPopup(const std::string& raw,
                                   const AppRulesConfig& cfg) {
  if (!cfg.cad_enabled || !cfg.cad_hide_short_popup)
    return false;
  const std::string s = detail::ToLowerAscii(detail::TrimAscii(raw));
  if (s.empty())
    return false;
  if (s.size() == 1)
    return true;
  if (s.size() == 2) {
    return detail::ContainsInArray(detail::kCadShortSilentPairs,
                                   sizeof(detail::kCadShortSilentPairs) /
                                       sizeof(detail::kCadShortSilentPairs[0]),
                                   s);
  }
  return false;
}

inline bool IsGameChatOpenKey(WPARAM vk, GameChatGate gate) {
  switch (gate) {
    case GameChatGate::kEnterOnly:
      return vk == VK_RETURN;
    case GameChatGate::kEnterYU:
      return vk == VK_RETURN || vk == 'Y' || vk == 'U';
    case GameChatGate::kEnterYTU:
      return vk == VK_RETURN || vk == 'Y' || vk == 'T' || vk == 'U';
    case GameChatGate::kOff:
    default:
      return false;
  }
}

}  // namespace nova

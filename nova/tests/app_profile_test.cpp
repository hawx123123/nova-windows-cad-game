// Unit tests for include/NovaAppProfile.h (CAD Smart Mode & Game Chat Gate).
#include <NovaAppProfile.h>
#include <cassert>
#include <cstdio>
#include <iostream>

int main() {
  nova::AppRulesConfig cfg;

  // 1. App classification
  assert(nova::ClassifyAppName("acad.exe", cfg) == nova::AppKind::kCad);
  assert(nova::ClassifyAppName("ACAD.EXE", cfg) == nova::AppKind::kCad);
  assert(nova::ClassifyAppName("zwcad.exe", cfg) == nova::AppKind::kCad);
  assert(nova::ClassifyAppName("gcad.exe", cfg) == nova::AppKind::kCad);
  assert(nova::ClassifyAppName("photoshop.exe", cfg) == nova::AppKind::kDcc);
  assert(nova::ClassifyAppName("blender.exe", cfg) == nova::AppKind::kDcc);
  assert(nova::ClassifyAppName("cs2.exe", cfg) == nova::AppKind::kGame);
  assert(nova::ClassifyAppName("dota2.exe", cfg) == nova::AppKind::kGame);
  assert(nova::ClassifyAppName("League of Legends.exe", cfg) ==
         nova::AppKind::kGame);
  // Launchers must stay normal (not combat games!)
  assert(nova::ClassifyAppName("steam.exe", cfg) == nova::AppKind::kNormal);
  assert(nova::ClassifyAppName("wegame.exe", cfg) == nova::AppKind::kNormal);
  assert(nova::ClassifyAppName("notepad.exe", cfg) == nova::AppKind::kNormal);
  // Path auto-detection for unlisted Steam / UE / Unity games
  assert(nova::ClassifyExeAndPath(
             "unknown_rpg.exe",
             "d:\\steamlibrary\\steamapps\\common\\unknown_rpg\\unknown_rpg.exe",
             cfg) == nova::AppKind::kGame);
  assert(nova::ClassifyExeAndPath(
             "myshooter-win64-shipping.exe",
             "c:\\games\\myshooter-win64-shipping.exe",
             cfg) == nova::AppKind::kGame);
  // Steam launcher inside steamapps/steam should still NOT become kGame
  assert(nova::ClassifyExeAndPath(
             "steamwebhelper.exe",
             "c:\\program files (x86)\\steam\\bin\\steamwebhelper.exe",
             cfg) == nova::AppKind::kNormal);

  // 2. CAD Smart Space rules
  // 1-2 letter commands -> raw ASCII + real Space
  assert(nova::ShouldCadSpaceSendRaw("l", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("e", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("m", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("tr", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("co", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("mi", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("la", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("di", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("pl", nova::CadMode::kSmart, cfg));
  // >=3-letter CAD commands -> raw ASCII + real Space
  assert(nova::ShouldCadSpaceSendRaw("rec", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("dim", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("dli", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("dal", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("ext", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("layoff", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("offset", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("3do", nova::CadMode::kSmart, cfg));
  assert(nova::ShouldCadSpaceSendRaw("T20", nova::CadMode::kSmart, cfg));
  // >=3-letter Chinese pinyin & shuangpin -> Space commits Chinese directly!
  assert(!nova::ShouldCadSpaceSendRaw("men", nova::CadMode::kSmart, cfg));
  assert(!nova::ShouldCadSpaceSendRaw("ren", nova::CadMode::kSmart, cfg));
  assert(!nova::ShouldCadSpaceSendRaw("she", nova::CadMode::kSmart, cfg));
  assert(!nova::ShouldCadSpaceSendRaw("lin", nova::CadMode::kSmart, cfg));
  assert(!nova::ShouldCadSpaceSendRaw("qiang", nova::CadMode::kSmart, cfg));
  assert(!nova::ShouldCadSpaceSendRaw("biaogao", nova::CadMode::kSmart, cfg));
  assert(!nova::ShouldCadSpaceSendRaw("zhongxinxian", nova::CadMode::kSmart,
                                      cfg));
  assert(!nova::ShouldCadSpaceSendRaw("pingmiantu", nova::CadMode::kSmart, cfg));
  assert(!nova::ShouldCadSpaceSendRaw("xi'an", nova::CadMode::kSmart, cfg));
  assert(!nova::ShouldCadSpaceSendRaw("nihk", nova::CadMode::kSmart, cfg));
  // Tab-only mode: Space ALWAYS sends raw ASCII
  assert(nova::ShouldCadSpaceSendRaw("zhongxinxian", nova::CadMode::kTabOnly,
                                     cfg));

  // 3. CAD popup suppression
  assert(nova::ShouldCadSuppressPopup("l", cfg));
  assert(nova::ShouldCadSuppressPopup("tr", cfg));
  assert(nova::ShouldCadSuppressPopup("pl", cfg));
  assert(!nova::ShouldCadSuppressPopup("mi", cfg));
  assert(!nova::ShouldCadSuppressPopup("qiang", cfg));
  assert(!nova::ShouldCadSuppressPopup("zhongxinxian", cfg));

  // 4. Game Chat Gate keys & auto-caret unlock default
  assert(cfg.game_auto_caret_unlock);
  assert(nova::IsGameChatOpenKey(VK_RETURN, nova::GameChatGate::kEnterYTU));
  assert(nova::IsGameChatOpenKey('Y', nova::GameChatGate::kEnterYTU));
  assert(nova::IsGameChatOpenKey('T', nova::GameChatGate::kEnterYTU));
  assert(nova::IsGameChatOpenKey('U', nova::GameChatGate::kEnterYTU));
  assert(!nova::IsGameChatOpenKey('W', nova::GameChatGate::kEnterYTU));
  assert(!nova::IsGameChatOpenKey(VK_SHIFT, nova::GameChatGate::kEnterYTU));
  assert(!nova::IsGameChatOpenKey('T', nova::GameChatGate::kEnterYU));
  assert(!nova::IsGameChatOpenKey('Y', nova::GameChatGate::kEnterOnly));
  assert(!nova::IsGameChatOpenKey(VK_RETURN, nova::GameChatGate::kOff));

  std::cout << "ALL APP PROFILE TESTS PASSED" << std::endl;
  return 0;
}

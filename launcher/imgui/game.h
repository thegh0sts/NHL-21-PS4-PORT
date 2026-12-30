// The game this launcher starts (launcher/imgui/nhl_launcher.cpp, shared with the NHL 19 and 20 ports, which keep
// their own copies of this file); nothing else in the launcher is game-specific.
#pragma once

#define GAME_NAME "NHL 21"               // shown in the window and the messages
#define GAME_PRODUCT "NHL21Native"       // the data folder: %LOCALAPPDATA%\<this>, ~/.local/share/<this>
#define GAME_TITLE_ID "CUSA18182"        // the PS4 dump the port supports
#define GAME_REGION "Europe"
#define GAME_UPDATE "01.10"              // its update (APP_VER in sce_sys/param.sfo)
#define GAME_UPDATE_SHORT "1.10"          // the same, as people write it
#define GAME_REPO_URL "https://github.com/thegh0sts/NHL-21-PS4-PORT"
#define GAME_RELEASES_URL "https://github.com/thegh0sts/NHL-21-PS4-PORT/releases/latest"
#define GAME_STARTER_WINDOWS "NHL21.exe" // started with --play (the Windows launcher's game start)
#define GAME_STARTER_LINUX "nhl21.sh"    // started with --play (the Linux package's game start)
#ifdef _WIN32                            // private games between two PCs (Host server, Join server)
#define GAME_HAS_ONLINE 1
#else
#define GAME_HAS_ONLINE 0
#endif
#define GAME_HAS_OVERTIME 0              // Overtime online is NHL 19's only
#define GAME_RENDERS 4                   // 900p, 1080p, 1440p, 4K (patches/NHL21-Resolution.xml)
#define GAME_RENDER_CREDIT "Based on Kravickas's patch."
// Its colours: the first theme, and the default (light "Paper" and dark, from the NHL 21 launcher design).
#define GAME_THEME \
    {"nhl21", "NHL 21", "Paper and black, red and magenta", \
     {0xECEAE5, 0xFAF9F7, 0xECEAE5, 0xCBC6BC, 0xFFFFFF, 0x0B2346, 0xFFFFFF, 0x141414, 0xECEAE5, 0xCBC6BC, 0xC8102E, \
      0xB620E0, 0xB620E0, 0xC8102E, 0x141414, 0x3A3836, 0x6E6A63, 0xA39E95, 0x1E7F3B, 0xC0262D, 0x111111, 0xFFFFFF, \
      {0x6F82A0, 0xB07A00, 0x7D8999, 0xA5602C}}, \
     {0x0E0E10, 0x18181C, 0x0E0E10, 0x2E2E36, 0x0A0A0C, 0x0B2346, 0xFFFFFF, 0x141418, 0xF2F1EE, 0xC9C6C0, 0xE0182F, \
      0xD4F01E, 0xC431F0, 0xE0182F, 0xF2F1EE, 0xC9C6C0, 0x8E8A84, 0x55525A, 0x6FD37F, 0xFF8A8A, 0xFFFFFF, 0xFFFFFF, \
      {0xD5E2F2, 0xE8C15A, 0xB3BECB, 0xCF8F5E}}}
// Its languages, and the PS4's number of each.
#define GAME_LANGUAGES "English (US)", "French", "German", "Swedish", "Finnish", "Czech", "Russian"
#define GAME_LANGUAGE_IDS "1", "2", "4", "13", "12", "23", "8"

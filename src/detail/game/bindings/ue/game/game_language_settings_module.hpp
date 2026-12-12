#pragma once

#include <cstdint>

// DE ue::game language-settings binding: the GameLanguage row of the init
// table reads the folder tree and publishes the settings module.
namespace m2de::detail::game::bindings::ue::game
{
    struct functions
    {
        static constexpr std::uintptr_t get_game_language_settings_module = 0x11EA70; // M2DE_ue_game_GetGameLanguageSettingsModule
    };

    struct game_language_settings_module
    {
        struct functions
        {
            static constexpr std::uintptr_t scan_language_folders = 0x14A9E0; // M2DE_ue_game_C_GameLanguageSettingsModule_ScanLanguageFolders
            static constexpr std::uintptr_t scan_language_folder  = 0x14A6D0; // M2DE_ue_game_C_GameLanguageSettingsModule_ScanLanguageFolder
        };

        struct globals
        {
            static constexpr std::uintptr_t instance = 0x1CA4A30; // M2DE_ue_game_gameLanguageSettingsModule
        };
    };
}

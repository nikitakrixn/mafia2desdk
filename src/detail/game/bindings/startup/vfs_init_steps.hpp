#pragma once

#include <cstdint>

// Free helpers invoked from C_InitDone::Init_VFS (row "VFS" of
// M2DE_g_InitModuleTable). Neither one is a member of any engine class:
// both are file-scope functions that Init_VFS calls directly.
namespace m2de::detail::game::bindings::startup::vfs_init_steps
{
    struct functions
    {
        // Resolves FOLDERID_Documents and FOLDERID_LocalAppData, then builds
        // "<Documents>\My Games\Mafia II Definitive Edition\Saves" and
        // "<LocalAppData>\2K Games\Mafia II\Saves". When the Documents folder
        // is missing while the legacy LocalAppData one exists, it copies the
        // legacy tree across with SHFileOperationW(FO_COPY). Safe to call when
        // both locations are absent: nothing is created or copied then.
        static constexpr std::uintptr_t migrate_legacy_saves = 0x130C80; // M2DE_MigrateLegacySavesToDocuments

        // Appends "/ca-bundle.crt" to the base path carried by the incoming
        // string and publishes the result through the two string globals that
        // the TLS/HTTPS code reads back. The second global is cleared before
        // the copy so a stale path cannot survive a re-run.
        static constexpr std::uintptr_t set_ca_bundle_path = 0x409190; // M2DE_SetCaBundlePath
    };
}

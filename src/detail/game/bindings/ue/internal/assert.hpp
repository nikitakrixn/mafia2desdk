#pragma once

#include <cstdint>

// DE ue::internal assert handling: a single-byte enable flag and the
// application-provided handler slot.
namespace m2de::detail::game::bindings::ue::internal
{
    struct functions
    {
        static constexpr std::uintptr_t set_assert_skipping_enabled = 0x18B570; // M2DE_ue_internal_SetAssertSkippingEnabled
    };

    struct globals
    {
        // byte, non-zero suppresses assert dialogs
        static constexpr std::uintptr_t assert_skipping         = 0x1CA52D2; // M2DE_ue_internal_assertSkipping
        static constexpr std::uintptr_t external_assert_handler = 0x1CA52D8; // M2DE_ue_internal_externalAssertHandler
    };
}

#include <m2de/game/object_ref.hpp>

#include "detail/memory/call.hpp"

namespace m2de
{
    std::uintptr_t ObjectRef::vtable() const noexcept
    {
        return detail::memory::vtable_of(address_);
    }

    std::uintptr_t ObjectRef::vtable_rva() const noexcept
    {
        return detail::memory::vtable_rva_of(address_);
    }
}

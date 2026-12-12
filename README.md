# mafia2desdk

A modern C++ SDK for **Mafia II: Definitive Edition** focused on native modding, runtime access, and engine research.

## Overview

`mafia2desdk` is a clean DE-only SDK intended to become a reusable foundation for:

- native mods
- runtime tools
- gameplay experiments
- larger projects built on top of Mafia II: Definitive Edition

The public API is kept clean, while low-level bindings stay internal.

## Author note (RU)

Привет. Когда-то я уже делал свой мультиплеер для Mafia II: Definitive Edition, но в июне потерял IDA-базу и часть кода вместе с ней. Сейчас восстанавливаю всё заново и решил начать с SDK.

Публикую проект в открытый доступ — возможно, эти наработки пригодятся не только мне, но и другим моддерам.

## Current state

Early foundation stage.

Current focus:

- SDK architecture
- module/runtime initialization
- memory helpers
- local player access
- entity list (`C_EntityList`) enumeration
- factory type classification
- typed wrappers for game objects
- Lua class registry introspection

## Repository layout

```text
include/m2de/               public SDK headers
src/                        implementation
src/detail/game/bindings/   per-class offsets, vtable RVAs, slots, function RVAs and signatures
src/detail/memory/          guarded reads and typed RVA/vtable call resolvers
src/detail/runtime/         module attach and build verification
tools/                      maintenance scripts run inside IDA
examples/                   usage examples and in-process probes
```

## Public class hierarchy

Public wrappers mirror the confirmed engine inheritance tree and support checked downcasting via `entity.as<DerivedRef>()` and `seat.as_car_seat()`:

```text
ObjectRef
 ├── SeatRef            (S_BaseSeat, 0x44)
 │    └── CarSeatRef    (S_CarSeat, 0x88)
 └── EntityRef          (C_Entity, 0x78)
      └── EntityPosRef  (C_EntityPos, 0x80 — frame_node, position)
           └── ActorRef (C_Actor, 0xA8 — owner)
                ├── Human2Ref       (C_Human2, 0x318 — health, max_health, is_dead)
                │    └── PlayerRef  (C_Player2, 0x528)
                └── ActorVehicleRef (C_ActorVehicle, 0xE0 — seats)
                     └── CarRef     (C_Car)
```

## Current usage model

For now, the SDK is designed primarily for **in-process usage** inside Mafia II: Definitive Edition.

All public getters are `noexcept`: an invalid or empty `*Ref` yields `0`, an empty ref, or `std::nullopt` instead of throwing. Field reads are guarded (SEH on MSVC), so a stale or unmapped pointer does not fault the game. Only `Sdk::attach()` reports a failure message.

## Lua class registry

`m2de::LuaClassRegistry` is a read-only, guarded view of the engine's Lua class
registry (`ue::sys::lua`): the vector that `LuaRegisterCPPClass` appends a class
record to and `LuaReflectCPPClasses` rebuilds from the canonical name table.
Nothing but memory is read, so the view is safe to use from any thread while the
game is attached, and every returned string borrows game memory.

```cpp
m2de::Sdk sdk;
if (!sdk.attach())
    return;

const auto registry = sdk.lua_classes();

for (std::size_t index = 0; index < registry.size(); ++index)
{
    if (const auto info = registry.at(index))
        log(info->name, info->flags, info->id);   // name, record flags, counterpart index
}

if (const auto index = registry.find("C_Car"))
{
    const auto info = registry.at(*index);
    // ...
}

// The fixed canonical name table the registry is matched against.
for (std::size_t index = 0; index < registry.canonical_count(); ++index)
    log(*registry.canonical_name(index));
```

`lua_registry_probe.dll` dumps the whole registry to
`%TEMP%\mafia2desdk_lua_registry_probe.log`.

## Core subsystem

`m2de::CoreSystem` calls straight into `ue::sys::core`, resolving the engine
entry points from their RVAs:

```cpp
const auto core = sdk.core();
if (core.initialized())
    log(core.instance());   // C_Core singleton, 0 before Initialize ran
```

## Verifying in-game

The SDK is internal: examples must run inside `Mafia II Definitive Edition.exe`.

1. Build the DLL probes:
   `cmake --build build --config Debug`
2. Launch the game and load a save (e.g. FreeRide).
3. Inject `build/Debug/entity_probe.dll` (or `hierarchy_probe.dll`,
   `lua_registry_probe.dll`) into the game
   process (Cheat Engine: Memory View -> Tools -> Inject DLL, or any x64 DLL
   injector).
4. Each probe waits until the entity list is populated, then writes its log
   (`%TEMP%\mafia2desdk_entity_probe.log`,
   `%TEMP%\mafia2desdk_hierarchy_probe.log` or
   `%TEMP%\mafia2desdk_lua_registry_probe.log`) and emits the same text via
   `OutputDebugString`.
5. Expected in FreeRide: `estimated entities` around 2400, `valid entities` close
   to it; `lua_registry_probe` reports `registered classes: 178` against
   `canonical names: 180`.

## License

TBD

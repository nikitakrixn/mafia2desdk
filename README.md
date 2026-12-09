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

## Repository layout

```text
include/m2de/               public SDK headers
src/                        implementation
src/detail/game/bindings/   per-class offsets, vtable RVAs, slots, and function RVAs
src/detail/memory/          guarded reads and typed RVA/vtable call resolvers
src/detail/runtime/         module attach and build verification
examples/                   usage examples and in-process probe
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

## Verifying in-game

The SDK is internal: examples must run inside `Mafia II Definitive Edition.exe`.

1. Build the DLL probe:
   `cmake --build build --config Debug --target entity_probe`
2. Launch the game and load a save (e.g. FreeRide).
3. Inject `build/Debug/entity_probe.dll` into the game process
   (Cheat Engine: Memory View -> Tools -> Inject DLL, or any x64 DLL injector).
4. The probe waits until the entity list is populated, then writes
   `%TEMP%\mafia2desdk_entity_probe.log` and emits the same text via `OutputDebugString`.
5. Expected in FreeRide: `estimated entities` around 2400, `valid entities` close to it.

The console examples (`entity_list`, `local_player_info`, `entity_classes`,
`car_seats`) will always report `attach failed` when run outside the game;
they are meant to be embedded into an in-process tool or DLL.

## License

TBD

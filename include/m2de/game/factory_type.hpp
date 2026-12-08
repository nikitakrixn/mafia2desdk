#pragma once

#include <cstdint>
#include <optional>

namespace m2de
{
    // Native engine factory type, stored in the low byte of `entity + 0x24`
    // (`table_id & 0xFF`). The remaining bits are the entity instance id.
    //
    // Derived from IDA constructor / SetTypeID cross-references and a
    // runtime scan of the entity database (FreeRide, 2415 entities).
    //
    // The engine also uses a few unnamed intermediate types (0x13, 0x2D, 0x2E,
    // 0x31, 0x66, 0x6D). They are intentionally not listed here until their
    // class identity is known; factory_type_from_byte() returns std::nullopt
    // for them.
    enum class FactoryType : std::uint8_t
    {
        // Base / intermediate types (overwritten by derived constructors).
        Entity = 0x01,
        EntityPos = 0x03,
        EntityDummy = 0x04,
        Actor = 0x05,

        // Humans. Factory `0x0E` is the concrete `C_Human2`; its constructor
        // calls the `I_Human2` base constructor.
        Human2 = 0x0E,
        Player = 0x10,

        // Transport.
        Car = 0x12,
        CrashObject = 0x14,
        TrafficCar = 0x15,
        TrafficHuman = 0x16,
        TrafficTrain = 0x17,

        // Action points.
        ActionPoint = 0x19,
        ActionPointRoadBlock = 0x1A,
        ActionPointBase = 0x33,
        ActionPointCrossing = 0x34,
        ActionPointSideWalk = 0x35,
        ActionPointScript = 0x36,
        ActionPointSearch = 0x3F,

        // World.
        DamageZone = 0x1E,
        TelephoneReg = 0x20,
        Item = 0x24,
        Wardrobe = 0x25,
        Door = 0x26,
        Tree = 0x27,
        Lift = 0x28,
        Grenade = 0x2F,

        // Sound.
        Sound = 0x29,
        SoundMixer = 0x2B,

        // Weapons / combat.
        StaticWeapon = 0x30,
        StaticWeaponWrap = 0x41,
        FireTarget = 0x46,

        // Visual / effects.
        FrameWrapper = 0x37,
        ShopMenuScript = 0x38,
        StaticParticle = 0x42,
        LightEntity = 0x47,
        Pinup = 0x6A,

        // Special.
        Cutscene = 0x49,
        Jukebox = 0x5C,
        Telephone = 0x5F,
        ScriptEntity = 0x62,
        Blocker = 0x64,
        ActorDetector = 0x65,
        Boat = 0x67,
        CutsceneEnt = 0x68,
        DummyDoor = 0x6B,
        StaticEntity = 0x6C,
        FramesController = 0x6E,
        CleanEntity = 0x6F,
        CarVehicle = 0x70,
        TranslocatedCar = 0x71,
        CleanEntityAlt = 0x72,
        PhysicsScene = 0x73,
        Train = 0x76,
        Radio = 0x77,
        Garage = 0x78,
        SpikeStrip = 0x79,
    };

    // Maps a raw factory-type byte to a named type, or std::nullopt when the
    // byte is not one of the named types above.
    std::optional<FactoryType> factory_type_from_byte(std::uint8_t byte) noexcept;

    // Human-readable debug name of a factory type.
    const char* factory_type_name(FactoryType type) noexcept;
}

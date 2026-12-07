#include <m2de/game/factory_type.hpp>

namespace m2de
{
    std::optional<FactoryType> factory_type_from_byte(std::uint8_t byte) noexcept
    {
        switch (byte)
        {
        case 0x01: return FactoryType::Entity;
        case 0x03: return FactoryType::EntityPos;
        case 0x04: return FactoryType::EntityDummy;
        case 0x05: return FactoryType::Actor;
        case 0x0E: return FactoryType::HumanNpc;
        case 0x10: return FactoryType::Player;
        case 0x12: return FactoryType::Car;
        case 0x14: return FactoryType::CrashObject;
        case 0x15: return FactoryType::TrafficCar;
        case 0x16: return FactoryType::TrafficHuman;
        case 0x17: return FactoryType::TrafficTrain;
        case 0x19: return FactoryType::ActionPoint;
        case 0x1A: return FactoryType::ActionPointRoadBlock;
        case 0x1E: return FactoryType::DamageZone;
        case 0x20: return FactoryType::TelephoneReg;
        case 0x24: return FactoryType::Item;
        case 0x25: return FactoryType::Wardrobe;
        case 0x26: return FactoryType::Door;
        case 0x27: return FactoryType::Tree;
        case 0x28: return FactoryType::Lift;
        case 0x29: return FactoryType::Sound;
        case 0x2B: return FactoryType::SoundMixer;
        case 0x2F: return FactoryType::Grenade;
        case 0x30: return FactoryType::StaticWeapon;
        case 0x33: return FactoryType::ActionPointBase;
        case 0x34: return FactoryType::ActionPointCrossing;
        case 0x35: return FactoryType::ActionPointSideWalk;
        case 0x36: return FactoryType::ActionPointScript;
        case 0x37: return FactoryType::FrameWrapper;
        case 0x38: return FactoryType::ShopMenuScript;
        case 0x3F: return FactoryType::ActionPointSearch;
        case 0x41: return FactoryType::StaticWeaponWrap;
        case 0x42: return FactoryType::StaticParticle;
        case 0x46: return FactoryType::FireTarget;
        case 0x47: return FactoryType::LightEntity;
        case 0x49: return FactoryType::Cutscene;
        case 0x5C: return FactoryType::Jukebox;
        case 0x5F: return FactoryType::Telephone;
        case 0x62: return FactoryType::ScriptEntity;
        case 0x64: return FactoryType::Blocker;
        case 0x65: return FactoryType::ActorDetector;
        case 0x67: return FactoryType::Boat;
        case 0x68: return FactoryType::CutsceneEnt;
        case 0x6A: return FactoryType::Pinup;
        case 0x6B: return FactoryType::DummyDoor;
        case 0x6C: return FactoryType::StaticEntity;
        case 0x6E: return FactoryType::FramesController;
        case 0x6F: return FactoryType::CleanEntity;
        case 0x70: return FactoryType::CarVehicle;
        case 0x71: return FactoryType::TranslocatedCar;
        case 0x72: return FactoryType::CleanEntityAlt;
        case 0x73: return FactoryType::PhysicsScene;
        case 0x76: return FactoryType::Train;
        case 0x77: return FactoryType::Radio;
        case 0x78: return FactoryType::Garage;
        case 0x79: return FactoryType::SpikeStrip;
        default:   return std::nullopt;
        }
    }

    const char* factory_type_name(FactoryType type) noexcept
    {
        switch (type)
        {
        case FactoryType::Entity:              return "Entity";
        case FactoryType::EntityPos:           return "EntityPos";
        case FactoryType::EntityDummy:         return "EntityDummy";
        case FactoryType::Actor:               return "Actor";
        case FactoryType::HumanNpc:            return "HumanNPC";
        case FactoryType::Player:              return "Player";
        case FactoryType::Car:                 return "Car";
        case FactoryType::CrashObject:         return "CrashObject";
        case FactoryType::TrafficCar:          return "TrafficCar";
        case FactoryType::TrafficHuman:        return "TrafficHuman";
        case FactoryType::TrafficTrain:        return "TrafficTrain";
        case FactoryType::ActionPoint:         return "ActionPoint";
        case FactoryType::ActionPointRoadBlock: return "ActionPointRoadBlock";
        case FactoryType::DamageZone:          return "DamageZone";
        case FactoryType::TelephoneReg:        return "TelephoneReg";
        case FactoryType::Item:                return "Item";
        case FactoryType::Wardrobe:            return "Wardrobe";
        case FactoryType::Door:                return "Door";
        case FactoryType::Tree:                return "Tree";
        case FactoryType::Lift:                return "Lift";
        case FactoryType::Sound:               return "Sound";
        case FactoryType::SoundMixer:          return "SoundMixer";
        case FactoryType::Grenade:             return "Grenade";
        case FactoryType::StaticWeapon:        return "StaticWeapon";
        case FactoryType::ActionPointBase:     return "ActionPointBase";
        case FactoryType::ActionPointCrossing: return "ActionPointCrossing";
        case FactoryType::ActionPointSideWalk: return "ActionPointSideWalk";
        case FactoryType::ActionPointScript:   return "ActionPointScript";
        case FactoryType::FrameWrapper:        return "FrameWrapper";
        case FactoryType::ShopMenuScript:      return "ShopMenuScript";
        case FactoryType::ActionPointSearch:   return "ActionPointSearch";
        case FactoryType::StaticWeaponWrap:    return "StaticWeaponWrap";
        case FactoryType::StaticParticle:      return "StaticParticle";
        case FactoryType::FireTarget:          return "FireTarget";
        case FactoryType::LightEntity:         return "LightEntity";
        case FactoryType::Cutscene:            return "Cutscene";
        case FactoryType::Jukebox:             return "Jukebox";
        case FactoryType::Telephone:           return "Telephone";
        case FactoryType::ScriptEntity:        return "ScriptEntity";
        case FactoryType::Blocker:             return "Blocker";
        case FactoryType::ActorDetector:       return "ActorDetector";
        case FactoryType::Boat:                return "Boat";
        case FactoryType::CutsceneEnt:         return "CutsceneEnt";
        case FactoryType::Pinup:               return "Pinup";
        case FactoryType::DummyDoor:           return "DummyDoor";
        case FactoryType::StaticEntity:        return "StaticEntity";
        case FactoryType::FramesController:    return "FramesController";
        case FactoryType::CleanEntity:         return "CleanEntity";
        case FactoryType::CarVehicle:          return "CarVehicle";
        case FactoryType::TranslocatedCar:     return "TranslocatedCar";
        case FactoryType::CleanEntityAlt:      return "CleanEntityAlt";
        case FactoryType::PhysicsScene:        return "PhysicsScene";
        case FactoryType::Train:               return "Train";
        case FactoryType::Radio:               return "Radio";
        case FactoryType::Garage:              return "Garage";
        case FactoryType::SpikeStrip:          return "SpikeStrip";
        }

        return "Unknown";
    }
}

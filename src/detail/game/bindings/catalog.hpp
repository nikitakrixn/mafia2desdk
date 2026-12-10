#pragma once

// Includes every binding header so the whole catalog is compiled under
// /W4 /permissive- from a single translation unit.

#include "detail/game/bindings/actor.hpp"
#include "detail/game/bindings/actor_vehicle.hpp"
#include "detail/game/bindings/ai/hear/car_ear.hpp"
#include "detail/game/bindings/car/car.hpp"
#include "detail/game/bindings/car/contact_evaluator.hpp"
#include "detail/game/bindings/car/hear_sound_message.hpp"
#include "detail/game/bindings/entity.hpp"
#include "detail/game/bindings/entity_list.hpp"
#include "detail/game/bindings/entity_pos.hpp"
#include "detail/game/bindings/game/ai/car_command_hunt.hpp"
#include "detail/game/bindings/game_manager.hpp"
#include "detail/game/bindings/human.hpp"
#include "detail/game/bindings/player.hpp"
#include "detail/game/bindings/seat/base_seat.hpp"
#include "detail/game/bindings/seat/car_seat.hpp"
#include "detail/game/bindings/traffic_car.hpp"
#include "detail/game/bindings/ue/game/crashobject/deformation.hpp"
#include "detail/game/bindings/ue/game/crashobject/save_load_manager.hpp"
#include "detail/game/bindings/ue/game/vehicle/vehicle.hpp"
#include "detail/game/bindings/ue/sys/core/scene.hpp"
#include "detail/game/bindings/ue/sys/physics/rigid_body.hpp"
#include "detail/game/bindings/ue/sys/utils/bit_stream.hpp"
#include "detail/game/bindings/ue/sys/utils/random.hpp"

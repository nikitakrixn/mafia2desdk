cmake_minimum_required(VERSION 3.21)

project(mafia2desdk VERSION 0.1.0 LANGUAGES CXX)

if (NOT WIN32)
    message(FATAL_ERROR "mafia2desdk currently supports Windows only.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(mafia2desdk STATIC
    src/sdk.cpp
    src/game/factory_type.cpp
    src/game/object_ref.cpp
    src/game/entity_ref.cpp
    src/game/entity_pos_ref.cpp
    src/game/actor_ref.cpp
    src/game/human_ref.cpp
    src/game/player_ref.cpp
    src/game/actor_vehicle_ref.cpp
    src/game/car_ref.cpp
    src/game/seat_ref.cpp
    src/systems/player_system.cpp
    src/systems/entity_system.cpp
    src/detail/game/image.cpp
    src/detail/runtime/context.cpp
    src/detail/runtime/module.cpp
)

add_library(m2de::sdk ALIAS mafia2desdk)

target_include_directories(mafia2desdk
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_compile_features(mafia2desdk PUBLIC cxx_std_20)
target_compile_definitions(mafia2desdk PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)

if (MSVC)
    target_compile_options(mafia2desdk PRIVATE /W4 /permissive-)
else()
    target_compile_options(mafia2desdk PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(local_player_info
    examples/local_player_info/main.cpp
)

target_link_libraries(local_player_info PRIVATE m2de::sdk)

if (MSVC)
    target_compile_options(local_player_info PRIVATE /W4 /permissive-)
else()
    target_compile_options(local_player_info PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(entity_list
    examples/entity_list/main.cpp
)

target_link_libraries(entity_list PRIVATE m2de::sdk)

if (MSVC)
    target_compile_options(entity_list PRIVATE /W4 /permissive-)
else()
    target_compile_options(entity_list PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(entity_classes
    examples/entity_classes/main.cpp
)

target_link_libraries(entity_classes PRIVATE m2de::sdk)

if (MSVC)
    target_compile_options(entity_classes PRIVATE /W4 /permissive-)
else()
    target_compile_options(entity_classes PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(car_seats
    examples/car_seats/main.cpp
)

target_link_libraries(car_seats PRIVATE m2de::sdk)

if (MSVC)
    target_compile_options(car_seats PRIVATE /W4 /permissive-)
else()
    target_compile_options(car_seats PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_library(entity_probe SHARED
    examples/entity_probe/dllmain.cpp
)

target_link_libraries(entity_probe PRIVATE m2de::sdk)
target_compile_definitions(entity_probe PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)

if (MSVC)
    target_compile_options(entity_probe PRIVATE /W4 /permissive-)
else()
    target_compile_options(entity_probe PRIVATE -Wall -Wextra -Wpedantic)
endif()

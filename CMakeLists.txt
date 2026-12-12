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
    src/systems/core_system.cpp
    src/systems/entity_system.cpp
    src/systems/ticked_module_system.cpp
    src/filesystem/virtual_file_system.cpp
    src/script/lua_class_registry.cpp
    src/startup/command_line.cpp
    src/startup/module_table.cpp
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

# In-process DLL examples: inject into Mafia II Definitive Edition.exe.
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

add_library(hierarchy_probe SHARED
    examples/hierarchy_probe/dllmain.cpp
)

target_link_libraries(hierarchy_probe PRIVATE m2de::sdk)
target_compile_definitions(hierarchy_probe PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)

if (MSVC)
    target_compile_options(hierarchy_probe PRIVATE /W4 /permissive-)
else()
    target_compile_options(hierarchy_probe PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_library(lua_registry_probe SHARED
    examples/lua_registry_probe/dllmain.cpp
)

target_link_libraries(lua_registry_probe PRIVATE m2de::sdk)
target_compile_definitions(lua_registry_probe PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)

if (MSVC)
    target_compile_options(lua_registry_probe PRIVATE /W4 /permissive-)
else()
    target_compile_options(lua_registry_probe PRIVATE -Wall -Wextra -Wpedantic)
endif()

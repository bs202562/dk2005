cmake_minimum_required(VERSION 3.24)
project(WorldRegression LANGUAGES CXX)
get_filename_component(root "../.." ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
add_executable(world-test main.cpp "${root}/src/Tools/ISpriteEditor/RaylibSpriteSource.cpp")
target_compile_features(world-test PRIVATE cxx_std_17)
if(MSVC)
    target_compile_options(world-test PRIVATE /utf-8)
endif()
target_include_directories(world-test PRIVATE "${root}/src" "${root}/src/Utils"
    "${root}/src/SpriteLib" "${root}/src/VFS" "${root}/src/ClientPlatform"
    "${root}/src/Tools/ISpriteEditor" "${root}/build/raylib/_deps/raylib-src/src")
foreach(lib ClientPlatform SpriteLib Utils VFS MZLib MiniLZO)
    target_link_libraries(world-test PRIVATE "${root}/build/raylib-client/lib/$<CONFIG>/${lib}.lib")
endforeach()
target_link_libraries(world-test PRIVATE "${root}/build/raylib/lib/$<CONFIG>/raylib.lib"
    winmm gdi32 shell32 user32 opengl32 ole32)
enable_testing()
add_test(NAME wardrobe-selections COMMAND world-test --wardrobe-check)
add_test(NAME world-motion COMMAND world-test --motion WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-corridor COMMAND world-test --corridor WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-court COMMAND world-test --court WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-bestiary COMMAND world-test --bestiary WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-fitting COMMAND world-test --fitting WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-realms COMMAND world-test --realms WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-occlusion COMMAND world-test --occlusion WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-display COMMAND world-test --display WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-regression COMMAND world-test WORKING_DIRECTORY "${root}/bin")

# Headless. Uses real client enums without linking any of the game libraries.
add_executable(world-wear-snapshot WearSnapshot.cpp)
target_compile_features(world-wear-snapshot PRIVATE cxx_std_17)
target_compile_definitions(world-wear-snapshot PRIVATE __DESIGNED_CHINA)
target_include_directories(world-wear-snapshot PRIVATE
    "${root}/src/Utils" "${root}/src/ClientPlatform" "${root}/src/ClientLib/Defs"
    "${root}/src/ClientLib/Games" "${root}/src/ClientLib/Objects" "${root}/src/ClientLib/Packet/Types")
add_test(NAME world-wear-snapshot COMMAND world-wear-snapshot)
set_tests_properties(world-wear-snapshot PROPERTIES ENVIRONMENT "DK_WEAR_PROFILE=0")

cmake_minimum_required(VERSION 3.24)
project(WorldRegression LANGUAGES CXX)
get_filename_component(root "../.." ABSOLUTE BASE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
add_executable(world-test main.cpp "${root}/src/Tools/ISpriteEditor/RaylibSpriteSource.cpp")
target_compile_features(world-test PRIVATE cxx_std_17)
target_include_directories(world-test PRIVATE "${root}/src" "${root}/src/Utils"
    "${root}/src/SpriteLib" "${root}/src/VFS" "${root}/src/ClientPlatform"
    "${root}/src/Tools/ISpriteEditor" "${root}/build/raylib/_deps/raylib-src/src")
foreach(lib ClientPlatform SpriteLib Utils VFS MZLib MiniLZO)
    target_link_libraries(world-test PRIVATE "${root}/build/raylib-client/lib/$<CONFIG>/${lib}.lib")
endforeach()
target_link_libraries(world-test PRIVATE "${root}/build/raylib/lib/$<CONFIG>/raylib.lib"
    winmm gdi32 shell32 user32 opengl32 ole32)
enable_testing()
add_test(NAME world-realms COMMAND world-test --realms WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-occlusion COMMAND world-test --occlusion WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-display COMMAND world-test --display WORKING_DIRECTORY "${root}/bin")
add_test(NAME world-regression COMMAND world-test WORKING_DIRECTORY "${root}/bin")

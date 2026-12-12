cmake_minimum_required(VERSION 3.24)
project(DarkEdenRaylibDependencies LANGUAGES C)

include(FetchContent)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(PLATFORM Desktop CACHE STRING "" FORCE)
set(GRAPHICS GRAPHICS_API_OPENGL_33 CACHE STRING "" FORCE)

# The client owns the Win32 message pump. EndDrawing must leave WM_QUIT,
# networking notifications and IME messages to that pump.
set(CUSTOMIZE_BUILD ON CACHE BOOL "" FORCE)
set(SUPPORT_CUSTOM_FRAME_CONTROL ON CACHE BOOL "" FORCE)
set(SUPPORT_SCREEN_CAPTURE OFF CACHE BOOL "" FORCE)

FetchContent_Declare(raylib
    URL https://codeload.github.com/raysan5/raylib/tar.gz/dbc56a87da87d973a9c5baa4e7438a9d20121d28
    URL_HASH SHA256=81b06ce7c19cf3b634b0271c23c361ba6ad8bf45fb8b036abbfeb4260ec1e126
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE
    PATCH_COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_CURRENT_SOURCE_DIR}/PatchRaylib.cmake"
)
FetchContent_MakeAvailable(raylib)

target_compile_definitions(raylib PRIVATE MA_NO_DSOUND MA_NO_WINMM)

set_target_properties(raylib PROPERTIES
    ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib"
)

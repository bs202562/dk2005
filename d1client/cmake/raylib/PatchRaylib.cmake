# The client uses keyboard and mouse. GLFW loads the Windows gamepad DLLs
# during window creation even when the application never uses a joystick.
set(source "src/external/glfw/src/win32_init.c")
file(READ "${source}" contents)
set(disabled "/* DarkEden: Windows gamepad DLLs are disabled. */")
string(FIND "${contents}" "${disabled}" patched)
if(patched EQUAL -1)
    string(FIND "${contents}" "    _glfw.win32.dinput8.instance = _glfwPlatformLoadModule" start)
    string(FIND "${contents}" "    _glfw.win32.dwmapi.instance = _glfwPlatformLoadModule" end)
    if(start LESS 0 OR end LESS_EQUAL start)
        message(FATAL_ERROR "GLFW Win32 gamepad loader changed. Review this patch for the pinned raylib version.")
    endif()

    string(SUBSTRING "${contents}" 0 ${start} before)
    string(SUBSTRING "${contents}" ${end} -1 after)
    file(WRITE "${source}" "${before}    ${disabled}\n\n${after}")
endif()

# The original ambient effects use sample-exact looping on independent voices.
# raylib 6.0 exposes loop control for Music, but omits it for static Sounds.
set(audio_source "src/raudio.c")
file(READ "${audio_source}" audio)
if(NOT audio MATCHES "SetGameSoundLooping")
    file(APPEND "${audio_source}" [=[

/* DarkEden: loop control for static sound aliases. */
void SetGameSoundLooping(Sound sound, bool loop)
{
    if (sound.stream.buffer == NULL || !AUDIO.System.isReady) return;
    ma_mutex_lock(&AUDIO.System.lock);
    sound.stream.buffer->looping = loop;
    ma_mutex_unlock(&AUDIO.System.lock);
}
]=])
endif()

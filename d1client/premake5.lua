-- premake5.lua
newoption {
   trigger = "legacy-title",
   description = "Build the client with the bundled legacy title assets (default)"
}

newoption {
   trigger = "modern-title",
   description = "Build the client for the newer title assets"
}

workspace "D1Solution"
   configurations { "Debug", "Release" }
   location "build"
   architecture "x86"
   characterset ("MBCS")
   multiprocessorcompile "On"

   if _OPTIONS["legacy-title"] or not _OPTIONS["modern-title"] then
      defines { "DK2005_LEGACY_TITLE" }
   end
   cdialect "c11"
   defines {"__WINDOWS__", "__WIN_CONSOLE__", "__DESIGNED_CHINA", "DIRECTINPUT_VERSION=0x0800" }

   includedirs { "./src" }
   includedirs { "./thirdlibs/JpegLib/Include", "./thirdlibs/ogg/Include", "./thirdlibs/vorbis/Include" }

   filter "configurations:Debug"
      defines { "DEBUG" }
      symbols "On"
      libdirs { "./thirdlibs/JpegLib/Lib/Win32/Debug", "./thirdlibs/ogg/Lib/Win32/Debug", "./thirdlibs/vorbis/Lib/Win32/Debug" }

   filter "configurations:Release"
      defines { "NDEBUG" }
      optimize "On"
      libdirs { "./thirdlibs/JpegLib/Lib/Win32/Release", "./thirdlibs/ogg/Lib/Win32/Release", "./thirdlibs/vorbis/Lib/Win32/Release" }

group "Client"
   -- Utils
   project "Utils"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      includedirs { "./src/VFS/", "./src/ClientLib/", "./src/ClientLib/Defs" }

      files { "./src/Utils/**.h", "./src/Utils/**.cpp" }

   -- VFS
   project "VFS"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      includedirs { "./src/Utils/", "./src/MiniLZO/" }
      defines { "WIN32", }

      files { "./src/VFS/**.h", "./src/VFS/**.cpp" }

   -- MZLib
   project "MZLib"
      kind "StaticLib"
      language "C++"
      defines {"STDC99"}
      targetdir "lib/%{cfg.buildcfg}"
      includedirs { "./src/Utils/", "./src/VFS/" }

      files { "./src/MZLib/**.h", "./src/MZLib/**.cpp", "./src/MZLib/**.c" }

   -- VolumeLib
   project "VolumeLib"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      includedirs { "./src/Utils/", "./src/VFS/" }

      files { "./src/VolumeLib/**.h", "./src/VolumeLib/**.cpp" }

   -- MiniLZO
   project "MiniLZO"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      includedirs { "./src/Utils/", "./src/VFS/" }

      files { "./src/MiniLZO/**.h", "./src/MiniLZO/**.cpp", "./src/MiniLZO/**.c" }

   -- DXLib
   project "DXLib"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      includedirs { "./src/Utils/", "./src/VFS/" }
      includedirs { "./thirdlibs/D3D9SDK/Include" }

      files { "./src/DXLib/**.h", "./src/DXLib/**.cpp" }

   -- OggLib
   project "OggLib"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      includedirs { "./src/OggLib/", "./src/Utils/", "./src/VFS/" }

      files { "./src/OggLib/**.h", "./src/OggLib/**.cpp" }

   -- D3DLib
   project "D3DLib"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      includedirs { "./src/Utils/", "./src/VFS/", "./src/DXLib/", "./src/SpriteLib/" }

      files { "./src/D3DLib/**.h", "./src/D3DLib/**.cpp" }

   -- SpriteLib
   project "SpriteLib"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      dependson { "DXLib" }
      includedirs { "./src/DXLib/", "./src/VFS/", "./src/Utils/" }

      files { "./src/SpriteLib/**.h", "./src/SpriteLib/**.cpp" }

   -- FrameLib
   project "FrameLib"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      dependson { "SpriteLib" }
      includedirs { "./src/VFS/", "./src/SpriteLib/" }

      files { "./src/FrameLib/**.h", "./src/FrameLib/**.cpp" }

   -- Vsui
   project "Vsui"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      defines { "_LIB" }
      dependson { "Utils", "SpriteLib", "FrameLib" }
      includedirs { "./src/Vsui/common/", "./src/Vsui/header/", "./src/Vsui/widget/", "./src/Vsui/hangul/" }
      includedirs { "./src/Utils/", "./src/DXLib/", "./src/D3DLib/", "./src/SpriteLib/", "./src/FrameLib/", "./src/VFS/" }
      includedirs { "./src/Client", "./src/ClientLib", "./src/ClientLib/Defs", "./src/ClientLib/Infos", "./src/ClientLib/Objects"}
      includedirs { "./src/ClientLib/Managers", "./src/ClientLib/Effects", "./src/ClientLib/Games" }
      includedirs { "./thirdlibs/D3D9SDK/Include" }
      libdirs { "./thirdlibs/D3D9SDK/Lib/x86" }

      files { "./src/Vsui/**.h", "./src/Vsui/**.cpp" }

   -- ClientLib
   project "ClientLib"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"

      defines { "__GAME_CLIENT__", "WIN32", }
      dependson("DXLib", "SpriteLib", "FrameLib", "Vsui", "Utils", "MiniLZO", "VolumeLib")
      includedirs { "./src/Utils/", "./src/DXLib/", "./src/SpriteLib/", "./src/FrameLib/", "./src/MZLib/", "./src/VFS/", "./src/D3DLib/", "./src/OggLib/", "./src/VolumeLib/"}
      includedirs { "./src/Vsui/", "./src/Vsui/common", "./src/Vsui/header", "./src/Vsui/widget", "./src/Vsui/hangul" }
      includedirs { "./src/Client", "./src/ClientLib", "./src/ClientLib/Effects", "./src/ClientLib/Infos", "./src/ClientLib/Managers", "./src/ClientLib/Packet" }
      includedirs { "./src/ClientLib/WinLib", "./src/ClientLib/Objects", "./src/ClientLib/Defs", "./src/ClientLib/Games"}
      includedirs { "./thirdlibs/D3D9SDK/Include" }
      libdirs { "./thirdlibs/D3D9SDK/Lib/x86" }

      files { "./src/ClientLib/**.h", "./src/ClientLib/**.cpp" }

   -- Client
   project "Client"
      kind "WindowedApp"
      filter "configurations:Debug"
         targetname "ClientD"
      filter {}
      language "C++"
      targetdir "bin"
      debugdir "bin"
      debugargs {"NEWSTART 0|0|local|manual"}

      defines { "__GAME_CLIENT__", "WIN32", }
      dependson("DXLib", "SpriteLib", "FrameLib", "Vsui", "Utils", "MiniLZO", "VolumeLib")
      includedirs { "./src/Utils/", "./src/DXLib/", "./src/SpriteLib/", "./src/FrameLib/", "./src/MZLib/", "./src/VFS/", "./src/D3DLib/", "./src/OggLib/", "./src/VolumeLib/"}
      includedirs { "./src/Vsui/", "./src/Vsui/common", "./src/Vsui/header", "./src/Vsui/widget", "./src/Vsui/hangul" }
      includedirs { "./src/Client", "./src/ClientLib", "./src/ClientLib/Effects", "./src/ClientLib/Infos", "./src/ClientLib/Managers" }
      includedirs { "./src/ClientLib/WinLib", "./src/ClientLib/Objects", "./src/ClientLib/Defs", "./src/ClientLib/Packet", "./src/ClientLib/Games"}
      includedirs { "./thirdlibs/D3D9SDK/Include" }
      libdirs { "./thirdlibs/D3D9SDK/Lib/x86" }

      links { "DXLib", "D3DLib", "Utils", "SpriteLib", "FrameLib", "Vsui", "VFS", "MZLib", "OggLib", "MiniLZO", "VolumeLib", "ClientLib"}
      links { "d3d9", "dinput", "dinput8", "ddraw", "dxguid", "dsound", "Imm32", "Winmm", "Ws2_32", "Netapi32"}
      links { "libjpeg", "libogg_static", "libvorbis_static", "libvorbisfile_static" }

      files { "./src/Client/**.h", "./src/Client/**.cpp" }

-- Tools
group "Tools"
   project "DpkUnpacker"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin"
      debugdir "bin/Data"
      debugargs {"dklegend", "*"}

      includedirs { "./src/VFS"}
      links {"VFS", "MZLib"}

      files { "./src/Tools/DpkUnpacker/**.h", "./src/Tools/DpkUnpacker/**.cpp" }

   project "ClientInfo"
      kind "WindowedApp"
      language "C++"
      targetdir "bin"
      debugdir "bin"
      defines { "__INIT_INFO__" }

      includedirs { "./src/VFS/", "./src/Utils/", "./src/DXLib/", "./src/D3DLib/", "./src/Client", "./src/ClientInfo", }
      includedirs { "./src/SpriteLib/", "./src/FrameLib/", "./src/MZLib/", "./src/VFS/", "./src/OggLib/", "./src/VolumeLib/"}
      includedirs { "./src/Vsui/", "./src/Vsui/common", "./src/Vsui/header", "./src/Vsui/widget", "./src/Vsui/hangul" }
      includedirs { "./src/ClientLib", "./src/ClientLib/Effects", "./src/ClientLib/Infos", "./src/ClientLib/Managers" }
      includedirs { "./src/ClientLib/WinLib", "./src/ClientLib/Objects", "./src/ClientLib/Defs", "./src/ClientLib/Packet", "./src/ClientLib/Games"}
      includedirs { "./thirdlibs/D3D9SDK/Include" }
      libdirs { "./thirdlibs/D3D9SDK/Lib/x86" }
      
      links { "DXLib", "D3DLib", "Utils", "SpriteLib", "FrameLib", "Vsui", "VFS", "MZLib", "OggLib", "MiniLZO", "VolumeLib", "ClientLib"}
      links { "d3d9", "dinput", "dinput8", "ddraw", "dxguid", "dsound", "Imm32", "Winmm", "Ws2_32", "Netapi32"}
      links { "libjpeg", "libogg_static", "libvorbis_static", "libvorbisfile_static" }

      files { "./src/ClientLib/Infos/MItemTable.h", "./src/ClientLib/Infos/MItemTable.cpp" }
      files { "./src/ClientInfo/**.h", "./src/ClientInfo/**.cpp" }

   project "ISpriteEditor"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin"
      debugdir "bin"
      includedirs { "./thirdlibs", "./thirdlibs/D3D11SDK/Include"}
      includedirs { "./src/SpriteLib", "./src/FrameLib", "./src/Utils/", "./src/DXLib/", "./src/VFS/", "./src/ClientLib/Defs"}
      includedirs { "./src/Tools/ISpriteEditor", "./src/Tools/ISpriteEditor/imgui", "./src/Tools/ISpriteEditor/ImWindow", "./src/Tools/ISpriteEditor/ImWindowDX11"}
      includedirs { "./src/Tools/ISpriteEditor/EasyWindow", "./src/Tools/ISpriteEditor/ImWindowEasyWindow", "./src/Tools/ISpriteEditor/SpriteEditor"}
      libdirs { "./thirdlibs/D3D11SDK/Lib/x86" }
      links {"d3d11", "dxgi", "dxguid", "ddraw", "D3DCompiler", "winmm"}
      links { "DXLib", "D3DLib", "Utils", "SpriteLib", "FrameLib", "VFS", "MZLib"}

      files { "./src/Tools/ISpriteEditor/**.h", "./src/Tools/ISpriteEditor/**.cpp" }

-- Tests
group "Tests"
   project "D3d11Test"
      kind "WindowedApp"
      language "C++"
      targetdir "bin"
      debugdir "bin"
      characterset ("Unicode")

      links {"d3d11", "dxgi", "dxguid", "D3DCompiler", "winmm"}

      files {"./src/Tools/D3d11Test/**.h", "./src/Tools/D3d11Test/**.cpp"}
      postbuildcommands {
        "{COPY} ../src/Tools/D3d11Test/HLSL/ ../bin/HLSL/",
      }

   project "sokolTest"
      kind "WindowedApp"
      language "C++"
      targetdir "bin"
      debugdir "bin"
      characterset ("Unicode")
      includedirs { "./thirdlibs/sokol" }
      links {"d3d11", "dxgi", "dxguid", "D3DCompiler", "winmm"}

      files { "./src/Tools/sokolTest/**.h", "./src/Tools/sokolTest/**.c" }

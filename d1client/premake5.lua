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
   location "build/raylib-client"
   local libraryDir = "build/raylib-client/lib/%{cfg.buildcfg}"
   architecture "x86"
   characterset ("MBCS")
   multiprocessorcompile "On"

   if _OPTIONS["legacy-title"] or not _OPTIONS["modern-title"] then
      defines { "DK2005_LEGACY_TITLE" }
   end
   cdialect "c11"
   defines {"__WINDOWS__", "__WIN_CONSOLE__", "__DESIGNED_CHINA" }

   includedirs { "./src" }
   includedirs { "./thirdlibs/JpegLib/Include" }

   filter "configurations:Debug"
      defines { "DEBUG" }
      symbols "On"
      libdirs { "./thirdlibs/JpegLib/Lib/Win32/Debug" }

   filter "configurations:Release"
      defines { "NDEBUG" }
      optimize "On"
      libdirs { "./thirdlibs/JpegLib/Lib/Win32/Release" }

group "Client"
   -- Utils
   project "Utils"
      kind "StaticLib"
      language "C++"
      targetdir (libraryDir)
      includedirs { "./src/VFS/", "./src/ClientLib/", "./src/ClientLib/Defs" }

      files { "./src/Utils/**.h", "./src/Utils/**.cpp" }

   -- VFS
   project "VFS"
      kind "StaticLib"
      language "C++"
      targetdir (libraryDir)
      includedirs { "./src/Utils/", "./src/MiniLZO/" }
      defines { "WIN32", }

      files { "./src/VFS/**.h", "./src/VFS/**.cpp" }

   -- MZLib
   project "MZLib"
      kind "StaticLib"
      language "C++"
      defines {"STDC99"}
      targetdir (libraryDir)
      includedirs { "./src/Utils/", "./src/VFS/" }

      files { "./src/MZLib/**.h", "./src/MZLib/**.cpp", "./src/MZLib/**.c" }

   -- VolumeLib
   project "VolumeLib"
      kind "StaticLib"
      language "C++"
      targetdir (libraryDir)
      includedirs { "./src/Utils/", "./src/VFS/" }

      files { "./src/VolumeLib/**.h", "./src/VolumeLib/**.cpp" }

   -- MiniLZO
   project "MiniLZO"
      kind "StaticLib"
      language "C++"
      targetdir (libraryDir)
      includedirs { "./src/Utils/", "./src/VFS/" }

      files { "./src/MiniLZO/**.h", "./src/MiniLZO/**.cpp", "./src/MiniLZO/**.c" }

   project "ClientPlatform"
      kind "StaticLib"
      language "C++"
      targetdir (libraryDir)
      includedirs { "./src/Utils", "build/raylib/_deps/raylib-src/src" }
      files { "./src/ClientPlatform/**.h", "./src/ClientPlatform/**.cpp" }

   -- SpriteLib
   project "SpriteLib"
      kind "StaticLib"
      language "C++"
      targetdir (libraryDir)
      dependson { "ClientPlatform" }
      includedirs { "./src/ClientPlatform/", "./src/VFS/", "./src/Utils/" }

      files { "./src/SpriteLib/**.h", "./src/SpriteLib/**.cpp" }

   -- FrameLib
   project "FrameLib"
      kind "StaticLib"
      language "C++"
      targetdir (libraryDir)
      dependson { "SpriteLib" }
      includedirs { "./src/VFS/", "./src/SpriteLib/" }

      files { "./src/FrameLib/**.h", "./src/FrameLib/**.cpp" }

   -- Vsui
   project "Vsui"
      kind "StaticLib"
      language "C++"
      targetdir (libraryDir)
      defines { "_LIB" }
      dependson { "Utils", "SpriteLib", "FrameLib" }
      includedirs { "./src/Vsui/common/", "./src/Vsui/header/", "./src/Vsui/widget/", "./src/Vsui/hangul/" }
      includedirs { "./src/Utils/", "./src/ClientPlatform/", "./src/SpriteLib/", "./src/FrameLib/", "./src/VFS/" }
      includedirs { "./src/Client", "./src/ClientLib", "./src/ClientLib/Defs", "./src/ClientLib/Infos", "./src/ClientLib/Objects"}
      includedirs { "./src/ClientLib/Managers", "./src/ClientLib/Effects", "./src/ClientLib/Games" }

      files { "./src/Vsui/**.h", "./src/Vsui/**.cpp" }

   -- ClientLib
   project "ClientLib"
      kind "StaticLib"
      language "C++"
      targetdir (libraryDir)

      defines { "__GAME_CLIENT__", "WIN32", }
      dependson("ClientPlatform", "SpriteLib", "FrameLib", "Vsui", "Utils", "MiniLZO", "VolumeLib")
      includedirs { "./src/Utils/", "./src/ClientPlatform/", "./src/SpriteLib/", "./src/FrameLib/", "./src/MZLib/", "./src/VFS/", "./src/VolumeLib/"}
      includedirs { "./src/Vsui/", "./src/Vsui/common", "./src/Vsui/header", "./src/Vsui/widget", "./src/Vsui/hangul" }
      includedirs { "./src/Client", "./src/ClientLib", "./src/ClientLib/Effects", "./src/ClientLib/Infos", "./src/ClientLib/Managers", "./src/ClientLib/Packet" }
      includedirs { "./src/ClientLib/WinLib", "./src/ClientLib/Objects", "./src/ClientLib/Defs", "./src/ClientLib/Games"}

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
      dependson("ClientPlatform", "SpriteLib", "FrameLib", "Vsui", "Utils", "MiniLZO", "VolumeLib")
      includedirs { "./src/Utils/", "./src/ClientPlatform/", "./src/SpriteLib/", "./src/FrameLib/", "./src/MZLib/", "./src/VFS/", "./src/VolumeLib/"}
      includedirs { "./src/Vsui/", "./src/Vsui/common", "./src/Vsui/header", "./src/Vsui/widget", "./src/Vsui/hangul" }
      includedirs { "./src/Client", "./src/ClientLib", "./src/ClientLib/Effects", "./src/ClientLib/Infos", "./src/ClientLib/Managers" }
      includedirs { "./src/ClientLib/WinLib", "./src/ClientLib/Objects", "./src/ClientLib/Defs", "./src/ClientLib/Packet", "./src/ClientLib/Games"}

      links { "ClientPlatform", "Utils", "SpriteLib", "FrameLib", "Vsui", "VFS", "MZLib", "MiniLZO", "VolumeLib", "ClientLib"}


      links { "libjpeg", "raylib", "opengl32", "gdi32", "shell32", "ole32", "Imm32", "Winmm", "Ws2_32", "Netapi32" }
      libdirs { "build/raylib/lib/%{cfg.buildcfg}" }

      files { "./src/Client/**.h", "./src/Client/**.cpp" }
-- Tools
group "Tools"
   project "Sprite32Tests"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin"
      debugdir "bin"
      includedirs { "./src/Utils", "./src/VFS", "./src/SpriteLib", "./src/ClientLib/Defs",
                    "./src/ClientPlatform", "build/raylib/_deps/raylib-src/src" }
      libdirs { "build/raylib/lib/%{cfg.buildcfg}" }
      links { "ClientPlatform", "FrameLib", "SpriteLib", "Utils", "VFS", "MZLib", "MiniLZO",
              "raylib", "opengl32", "gdi32", "shell32", "winmm" }
      files { "./src/Tools/Sprite32Tests/**.cpp", "./src/Tools/ISpriteEditor/RaylibSpriteSource.cpp" }

   project "UpgradeSprites"
      kind "ConsoleApp"
      language "C++"
      cppdialect "C++17"
      targetdir "bin"
      links { "SpriteLib", "MZLib" }
      files { "./src/Tools/UpgradeSprites/**.cpp" }

   project "DpkUnpacker"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin"
      debugdir "bin/Data"
      debugargs {"dklegend", "*"}

      includedirs { "./src/VFS"}
      links {"VFS", "MZLib"}

      files { "./src/Tools/DpkUnpacker/**.h", "./src/Tools/DpkUnpacker/**.cpp" }

   project "ISpriteEditor"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin"
      debugdir "bin"
      includedirs { "./src/Utils", "./src/VFS", "./src/SpriteLib", "./src/ClientLib/Defs",
                    "./src/ClientPlatform", "build/raylib/_deps/raylib-src/src" }
      libdirs { "build/raylib/lib/%{cfg.buildcfg}" }
      links { "ClientPlatform", "SpriteLib", "Utils", "VFS", "MZLib", "MiniLZO",
              "raylib", "opengl32", "gdi32", "shell32", "winmm" }
      files { "./src/Tools/ISpriteEditor/RaylibSprite*" }

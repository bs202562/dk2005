-- premake5.lua
workspace "D1Server"
   configurations { "Debug", "Release" }
   location "build"
   architecture "x86_64"
   characterset ("MBCS")
   flags {"MultiProcessorCompile"}
   cdialect "c11"
   defines {"__WINDOWS__", "__WIN32__", "_CRT_SECURE_NO_WARNINGS", "_SCL_SECURE_NO_WARNINGS"}
   
   includedirs { "./src/Core/", "./src/Server/", "./thirdlibs/mysql57/include/", "./thirdlibs/xerces-c/include/", "./thirdlibs/lua-5.1.5/src" }
   libdirs { "./thirdlibs/mysql57/lib/x64", "./thirdlibs/xerces-c/lib/x64" }

   filter "configurations:Debug"
      defines { "DEBUG" }
      symbols "On"

   filter "configurations:Release"
      defines { "NDEBUG" }
      optimize "On"


group "Libs"
   -- lualib
   project "lua51"
      kind "StaticLib"
      language "C"
      targetdir "lib/%{cfg.buildcfg}"
      
      files { "./thirdlibs/lua-5.1.5/src/**.h", "./thirdlibs/lua-5.1.5/src/**.c" }

   -- Utils
   project "Utils"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      includedirs {"./src/Utils", "./src/Server/gameserver"}
      
      files { "./src/Utils/**.h", "./src/Utils/**.cpp" }

   -- Core
   --[[
   project "Core"
      kind "StaticLib"
      language "C++"
      targetdir "lib/%{cfg.buildcfg}"
      includedirs {"./src/Utils", "./src/Server/database", "./src/Server/loginserver", "./src/Server/gameserver"}
      
      files { "./src/Core/**.h", "./src/Core/**.cpp" }  ]]

group "Server"
   project "loginserver"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin/loginserver"
      debugdir "bin/loginserver"
      debugargs {"-f", "../../conf/loginserver.conf"}
      defines {"__LOGIN_SERVER__"}

      includedirs {"./src/Utils", "./src/Server/database", "./src/Server/loginserver", "./src/Server/gameserver"}
      links {"Utils", "libmysql", "xerces-c_3", "Ws2_32"}
      postbuildcommands {
        "{COPY} ../thirdlibs/mysql57/lib/x64/libmysql.dll ../bin/loginserver",
        "{COPY} ../thirdlibs/xerces-c/lib/x64/xerces-c_3_2.dll ../bin/loginserver"
      }
      files { "./src/Core/**.h", "./src/Core/**.cpp" }
      files { "./src/Server/billing/**.h", "./src/Server/billing/**.cpp" }
      files { "./src/Server/database/**.h", "./src/Server/database/**.cpp" }
      files { "./src/Server/loginserver/**.h", "./src/Server/loginserver/**.cpp" }

   project "sharedserver"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin/sharedserver"
      debugdir "bin/sharedserver"
      debugargs {"-f", "../../conf/sharedserver.conf"}
      defines {"__SHARED_SERVER__"}

      includedirs {"./src/Utils", "./src/Server/database", "./src/Server/sharedserver", "./src/Server/loginserver", "./src/Server/gameserver"}
      links {"Utils", "libmysql", "xerces-c_3", "Ws2_32"}
      postbuildcommands {
        "{COPY} ../thirdlibs/mysql57/lib/x64/libmysql.dll ../bin/sharedserver",
        "{COPY} ../thirdlibs/xerces-c/lib/x64/xerces-c_3_2.dll ../bin/sharedserver"
      }
      files { "./src/Core/**.h", "./src/Core/**.cpp" }
      files { "./src/Server/database/**.h", "./src/Server/database/**.cpp" }
      files { "./src/Server/sharedserver/**.h", "./src/Server/sharedserver/**.cpp" }

   project "gameserver"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin/gameserver"
      debugdir "bin/gameserver"
      debugargs {"-f", "../../conf/gameserver.conf"}
      defines {"__GAME_SERVER__"}

      includedirs {"./src/Utils", "./src/Server/database", "./src/Server/gameserver"}
      includedirs {"./src/Server/billing", "./src/Server/gameserver/skill", "./src/Server/gameserver/item", "./src/Server/gameserver/war"}
      includedirs {"./src/Server/gameserver/mission", "./src/Server/gameserver/quest", "./src/Server/gameserver/couple", "./src/Server/gameserver/sms"}
      links {"Utils", "libmysql", "xerces-c_3", "Ws2_32", "lua51"}
      postbuildcommands {
        "{COPY} ../thirdlibs/mysql57/lib/x64/libmysql.dll ../bin/gameserver",
        "{COPY} ../thirdlibs/xerces-c/lib/x64/xerces-c_3_2.dll ../bin/gameserver"
      }
      files { "./src/Core/**.h", "./src/Core/**.cpp" }
      files { "./src/Server/database/**.h", "./src/Server/database/**.cpp" }
      files { "./src/Server/billing/**.h", "./src/Server/billing/**.cpp" }
      files { "./src/Server/gameserver/**.h", "./src/Server/gameserver/**.cpp" }

-- Tools
group "Tools"
   project "dbTest"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin/dbTest"
      debugdir "bin/dbTest"

      includedirs {"./src/Utils", "./src/Server/database"}
      links {"Utils", "libmysql"}
      postbuildcommands {
        "{COPY} ../thirdlibs/mysql57/lib/x64/libmysql.dll ../bin/dbTest",
        "{COPY} ../thirdlibs/xerces-c/lib/x64/xerces-c_3_2.dll ../bin/dbTest"
      }
      files { "./src/Server/database/**.h", "./src/Server/database/**.cpp" }
      files { "./src/Tools/dbTest/**.h", "./src/Tools/dbTest/**.cpp" }

   project "skill_filemaker"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin/skill_filemaker"
      debugdir "bin/skill_filemaker"

      includedirs {"./src/Utils", "./src/Server/database"}
      links {"Utils", "libmysql"}
      postbuildcommands {
        "{COPY} ../thirdlibs/mysql57/lib/x64/libmysql.dll ../bin/skill_filemaker",
        "{COPY} ../thirdlibs/xerces-c/lib/x64/xerces-c_3_2.dll ../bin/skill_filemaker"
      }
      files { "./src/Server/database/**.h", "./src/Server/database/**.cpp" }
      files { "./src/Tools/skill_filemaker/**.h", "./src/Tools/skill_filemaker/**.cpp" }

   project "server_filemaker"
      kind "ConsoleApp"
      language "C++"
      targetdir "bin/server_filemaker"
      debugdir "bin/server_filemaker"

      includedirs {"./src/Utils", "./src/Server/database"}
      links {"Utils", "libmysql"}
      postbuildcommands {
        "{COPY} ../thirdlibs/mysql57/lib/x64/libmysql.dll ../bin/server_filemaker",
        "{COPY} ../thirdlibs/xerces-c/lib/x64/xerces-c_3_2.dll ../bin/server_filemaker"
      }
      files { "./src/Server/database/**.h", "./src/Server/database/**.cpp" }
      files { "./src/Tools/server_filemaker/**.h", "./src/Tools/server_filemaker/**.cpp" }

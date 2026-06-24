-- modify load path
package.path = package.path .. ";script/?.lua"

-- main
local function main()
    -- 开启自动垃圾回收
    collectgarbage("setpause", 100)
    collectgarbage("setstepmul", 5000)

	require("game"):run()
end

-- 重新加载代码相关
-- reload begin
local _require = require
local loadedFiles = {}

-- 记录require的文件
require = function(name)
    if not loadedFiles[name] then
        loadedFiles[name] = true
    end

    return _require(name)
end

-- 清除require列表
clearLuaCache = function()
    for name, _ in pairs(loadedFiles) do
        package.loaded[name] = nil
    end

    loadedFiles = {}
end

-- 重新运行程序
rebootLua = function()
    clearLuaCache()
    main()
end
-- reload end


-- debug begin, 临时调试代码， 正式发布前删掉
local breakSocketHandle, debugXpCall = require("LuaDebugjit")("localhost",7003)

Log = function(...)
	
end

function __G__TRACKBACK__(msg)
    local tracebackStr = debug.traceback(msg, 3)

    Log("MQE:\n----------------------------------------\n" .. 
        tracebackStr .. "\n" .. 
        "----------------------------------------\n")
    
    debugXpCall()

    return msg
end

local status, msg = xpcall(main, __G__TRACKBACK__)
if not status then
    print(msg)
end
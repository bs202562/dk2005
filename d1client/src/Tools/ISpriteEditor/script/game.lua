local game = {}

function game.run()
	require "imgui"

	local MenuManager = require("MenuManager")
	local WidgetManager = require("WidgetManager")

	local SystemInfo = require("widgets.SystemInfo")
	local IspkList = require("widgets.IspkList")
	local IspkViewer = require("widgets.IspkViewer")

	-- menu
	MenuManager:addMenuItem("System", "Reload", function()
		print("test")
		rebootLua()
	end)

	local sysInfo = SystemInfo(0, 20, 136, 148)
	sysInfo:setName("SystemInfo")
	WidgetManager:addWidget(sysInfo)

	local ispkList = IspkList(0, 168, 136, 600)
	ispkList:setName("IspkList")
	WidgetManager:addWidget(ispkList)

	local ispkWidget = IspkViewer(136, 20, 1000, 748)
	ispkWidget:setName("IspkViewer")
	WidgetManager:addWidget(ispkWidget)

	ispkWidget:openFile()
end

return game


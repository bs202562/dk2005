local WidgetManager = {}

local instId = 0
local widgetList = {}

function WidgetManager:init()
	imgui.add("widgetDraw", function()
		WidgetManager:draw()
	end)
end

function WidgetManager:addWidget(widgetObj)
	widgetObj.uid = instId
	widgetObj.zorder = instId

	instId = instId + 1

	table.insert(widgetList, widgetObj)
end

function WidgetManager:removeWidget(widgetObj)
	for i, v in ipairs(widgetList) do
		if widgetObj == v then
			table.remove(widgetList, i)
			break
		end
	end
end

-- sort widget
function WidgetManager:sortWidget()
	table.sort(widgetList, function(a, b)
		if a.zorder ~= b.zorder then
			return a.zorder > b.zorder
		else
			return a.uid > b.uid
		end
	end)
end

function WidgetManager:draw()
	for i, v in ipairs(widgetList) do
		v:draw()
	end
end

function WidgetManager:clear()

end

-- init
WidgetManager:init()

return WidgetManager
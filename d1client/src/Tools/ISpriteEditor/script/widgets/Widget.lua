local Object = require "Object"

local Widget = Object:extend()

function Widget:new(x, y, width, height)
	self.name = "Widget"
	self.drawPos = ImVec2(x, y)
	self.drawSize = ImVec2(width, height)
	self.drawPivot = ImVec2(0, 0)

	-- 实例id
	self.uid = 0
	-- 显示层级
	self.zorder = 0
end

function Widget:setName(newName)
	self.name = newName
end

function Widget:setPos(x, y)
	self.drawPos = ImVec2(x, y)
end

function Widget:setSize(w, h)
	self.drawSize = ImVec2(w, h)
end

function Widget:draw()
    SetNextWindowPos(self.drawPos, ImGuiCond_.ImGuiCond_Always, self.drawPivot)
    SetNextWindowSize(self.drawSize, ImGuiCond_.ImGuiCond_Always)
    Begin(self.name, nil, ImGuiWindowFlags_.ImGuiWindowFlags_NoResize)


    End()
end

return Widget
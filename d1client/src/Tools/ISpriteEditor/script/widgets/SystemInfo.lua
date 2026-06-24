local Widget = require "widgets.Widget"

local SystemInfo = Widget:extend()

function SystemInfo:draw()
	local imguiIO = GetIO()
	local frameRate = math.ceil(imguiIO.Framerate)

    SetNextWindowPos(self.drawPos, ImGuiCond_.ImGuiCond_Always, self.drawPivot)
    SetNextWindowSize(self.drawSize, ImGuiCond_.ImGuiCond_Always)
    Begin(self.name, nil, ImGuiWindowFlags_.ImGuiWindowFlags_NoResize)
	    Text("Ver:" .. GetVersion())
	    Text("FPS:" .. frameRate)
    End()
end

return SystemInfo
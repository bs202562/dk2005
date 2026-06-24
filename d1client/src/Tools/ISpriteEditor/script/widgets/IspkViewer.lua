local Widget = require "widgets.Widget"

local IspkViewer = Widget:extend()

function IspkViewer:openFile(ispkPath)
	
end

function IspkViewer:draw()
    SetNextWindowPos(self.drawPos, ImGuiCond_.ImGuiCond_Always, self.drawPivot)
    SetNextWindowSize(self.drawSize, ImGuiCond_.ImGuiCond_Always)
    Begin(self.name, nil, ImGuiWindowFlags_.ImGuiWindowFlags_NoResize)


    End()
end

return IspkViewer
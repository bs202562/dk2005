imgui = imgui or {}

local drawList = {}
local drawOrder = 0

imgui.add = function(name, cb, zorder)
	if zorder == nil then
		zorder = drawOrder + 1
	end

	imgui.remove(name)

	local drawCmd = {
		name = name,
		cb = cb,
		zorder = zorder
	}
	table.insert(drawList, drawCmd)

	table.sort(drawList, function(a, b)
		return a.zorder < b.zorder
	end)
end

imgui.remove = function(name)
	for i, v in ipairs(drawList) do
		if v.name == name then
			table.remove(drawList, i)
			break
		end
	end
end

imgui.draw = function()
	for k, v in ipairs(drawList) do
		v.cb()
	end
end
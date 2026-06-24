local MenuManager = {}

-- 保存菜单
local menuList = {}

-- 初始化
function MenuManager:init()
    imgui.add("MenuManager", function()
        MenuManager:draw()
    end)
end

-- 添加菜单
function MenuManager:addMenuItem(menuName, itemName, callback, withSeparator)
    local menuArray = self:findMenu(menuName)
    if menuArray == nil then
        menuArray = {
            name = menuName,
            items = {}
        }
        table.insert(menuList, menuArray)
    end

    withSeparator = withSeparator or false

    local item = {name = itemName, cb = callback, separator = withSeparator}
    table.insert(menuArray.items, item)
end

function MenuManager:findMenu(menuName)
    for _, v in ipairs(menuList) do
        if v.name == menuName then
            return v
        end
    end

    return nil
end

function MenuManager:delMenu(menuName)
    for i, v in ipairs(menuList) do
        if v.name == menuName then
            table.remove(menuList, i)
            return
        end
    end
end

-- 删除菜单
function MenuManager:delMenuItem(menuName, itemName)
    local menuArray = self:findMenu(menuName)
    if menuArray == nil then
        return false
    end

    for i, v in ipairs(menuArray.items) do
        if v.name == itemName then
            table.remove(menuArray.items, i)
            break
        end
    end

    if #menuArray == 0 then
        self:delMenu(menuName)
    end
end

-- 获取菜单列表
function MenuManager:draw()
    if BeginMainMenuBar() then

        for i, v in ipairs(menuList) do
            if BeginMenu(v.name, true) then

                for _, item in ipairs(v.items) do
                    if MenuItem(item.name, "", false, true) then
                        item.cb()
                    end

                    -- 如果有分隔栏
                    if item.separator == true then
                        Separator()
                    end
                end

                EndMenu()
            end
        end

        EndMainMenuBar()
    end
end

-- remove所有的菜单
function MenuManager:removeAllMenu()
    MenuManager:init()
end

-- 
MenuManager:init()

return MenuManager
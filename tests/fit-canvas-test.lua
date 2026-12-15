-- SPDX-License-Identifier: GPL-2.0-or-later
-- Run from the repository root with Lua 5.1. No OBS process required.
local canvas, item, tick, writes = {}, {}, nil, 0
local function empty() return {} end
local function read(t,k) return t[k] end
obslua = {
    OBS_BOUNDS_SCALE_INNER = 2, vec2 = empty, obs_video_info = function() return canvas end,
    obs_data_get_string = read, obs_data_get_int = read,
    obs_get_video_info = function() return true end,
    obs_get_source_by_name = function(n) assert(n == "demo") return {} end,
    obs_scene_from_source = empty, obs_source_release = empty,
    obs_scene_find_sceneitem_by_id = function(_,id) assert(id == 8) return item end,
    obs_scene_find_source = function(_,name) assert(name == "input") return item end,
    obs_sceneitem_get_source = empty, obs_source_get_name = function() return "input" end,
    obs_source_get_width = function() return 1920 end, obs_source_get_height = function() return 1080 end,
    obs_sceneitem_get_scale = function(_,s) s.x,s.y = -1.33,1.33 end,
    obs_sceneitem_set_scale = function(_,s) assert(s.x == -1 and s.y == 1) end,
    obs_sceneitem_set_alignment = function(_,a) assert(a == 0) end,
    obs_sceneitem_set_bounds_alignment = function(_,a) assert(a == 0) end,
    obs_sceneitem_set_bounds_type = function(_,a) assert(a == 2) end,
    obs_sceneitem_set_pos = function(i,v) i.pos=v end,
    obs_sceneitem_set_bounds = function(i,v) i.size=v writes=writes+1 end,
    timer_add = function(f) tick=f end, timer_remove = function(f) assert(f==tick) end
}
dofile("fit-canvas.lua")
script_load({scene="demo",source="input",item=8})
for _,size in ipairs({{2560,1440},{3840,2160},{1080,1920},{1920,1080}}) do
    local w,h=size[1],size[2]
    canvas.base_width,canvas.base_height=w,h
    local old=writes
    tick()
    tick()
    assert(writes==old+1 and item.size.x==w and item.size.y==h)
    assert(item.pos.x==w/2 and item.pos.y==h/2)
end
script_update({scene="demo",source="input",item=0})
tick()
assert(writes==5)
script_unload()
print("PASS")

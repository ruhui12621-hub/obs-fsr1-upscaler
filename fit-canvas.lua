-- SPDX-License-Identifier: GPL-2.0-or-later
-- OBS handles source resolution changes. Rebuild the box only on canvas changes.
local obs = obslua
local scene_name, source_name, item_id = "", "", 0
local last_w, last_h = 0, 0

local function refresh()
    if scene_name == "" or source_name == "" then return end
    local video = obs.obs_video_info()
    if not obs.obs_get_video_info(video) then return end
    local w, h = video.base_width, video.base_height
    if w <= 0 or h <= 0 or (w == last_w and h == last_h) then return end

    local source = obs.obs_get_source_by_name(scene_name)
    if not source then return end
    local scene = obs.obs_scene_from_source(source)
    local item
    if scene then
        if item_id > 0 then
            item = obs.obs_scene_find_sceneitem_by_id(scene, item_id)
        else
            item = obs.obs_scene_find_source(scene, source_name)
        end
    end
    if item and obs.obs_source_get_name(obs.obs_sceneitem_get_source(item)) == source_name then
        local bounds, center, scale = obs.vec2(), obs.vec2(), obs.vec2()
        bounds.x, bounds.y = w, h
        center.x, center.y = w / 2, h / 2
        obs.obs_sceneitem_get_scale(item, scale)
        scale.x = scale.x < 0 and -1 or 1
        scale.y = scale.y < 0 and -1 or 1
        obs.obs_sceneitem_set_alignment(item, 0)
        obs.obs_sceneitem_set_pos(item, center)
        obs.obs_sceneitem_set_scale(item, scale)
        obs.obs_sceneitem_set_bounds_alignment(item, 0)
        obs.obs_sceneitem_set_bounds_type(item, obs.OBS_BOUNDS_SCALE_INNER)
        obs.obs_sceneitem_set_bounds(item, bounds)
        last_w, last_h = w, h
        local input = obs.obs_sceneitem_get_source(item)
        print(string.format("Fit %dx%d, filtered input %dx%d", w, h,
            obs.obs_source_get_width(input), obs.obs_source_get_height(input)))
    end
    obs.obs_source_release(source)
end

function script_description()
    return "主画布等比例适配。仅用于场景顶层、未旋转的全屏来源。填写场景和来源名称。"
end

function script_properties()
    local p = obs.obs_properties_create()
    obs.obs_properties_add_text(p, "scene", "场景名", obs.OBS_TEXT_DEFAULT)
    obs.obs_properties_add_text(p, "source", "来源名", obs.OBS_TEXT_DEFAULT)
    obs.obs_properties_add_int(p, "item", "场景项 ID（0 按名称匹配）", 0, 2147483647, 1)
    return p
end

function script_update(settings)
    scene_name = obs.obs_data_get_string(settings, "scene")
    source_name = obs.obs_data_get_string(settings, "source")
    item_id = obs.obs_data_get_int(settings, "item")
    last_w, last_h = 0, 0
end

function script_load(settings)
    script_update(settings)
    obs.timer_add(refresh, 1000)
end

function script_unload()
    obs.timer_remove(refresh)
end

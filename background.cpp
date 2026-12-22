#include <string.h>

#include "background.hpp"

static bool background_paint_modified(obs_properties_t *props,
                     obs_property_t *p, obs_data_t *settings)
{
    if (strcmp(obs_property_name(p), "paint_background") != 0)
        return false;

    const bool on = obs_data_get_bool(settings, "paint_background");
    obs_property_t *color =
        obs_properties_get(props, "background_color");
    if (color)
        obs_property_set_visible(color, on);
    obs_property_t *bop =
        obs_properties_get(props, "bg_opacity");
    if (bop)
        obs_property_set_visible(bop, on);
    return true;
}

void background_properties(obs_properties_t *props)
{
    obs_properties_t *group = obs_properties_create();
    obs_property_t *paint = obs_properties_add_bool(
        group, "paint_background",
                obs_module_text("PaintBackground"));

    obs_property_t *color = obs_properties_add_color(
        group, "background_color",
                 obs_module_text("BackgroundColor"));
    obs_property_set_visible(color, false);

    obs_property_t *bop = obs_properties_add_int_slider(
        group, "bg_opacity", obs_module_text("BackgroundOpacity"),
        0, 100, 1);
    obs_property_int_set_suffix(bop, "%");
    obs_property_set_visible(bop, false);
    obs_property_set_modified_callback(paint,
                       background_paint_modified);

    obs_properties_add_group(props, "group_background",
                 obs_module_text("GroupBackground"),
                 OBS_GROUP_NORMAL, group);
}

void background_defaults(obs_data_t *data)
{
    obs_data_set_default_bool(data, "paint_background", false);
    obs_data_set_default_int(data, "background_color", 0xFF202020);
    obs_data_set_default_int(data, "bg_opacity", 100);
}

void background_update(obs_data_t *data, Background &out)
{
    out.paint = obs_data_get_bool(data, "paint_background");
    out.color = (uint32_t)obs_data_get_int(data, "background_color");

    int bop = (int)obs_data_get_int(data, "bg_opacity");
    if (bop < 0)
        bop = 0;
    else if (bop > 100)
        bop = 100;
    out.opacity = bop;
}

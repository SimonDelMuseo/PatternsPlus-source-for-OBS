#include <stdio.h>

#include "geometry.hpp"

static const char *const size_keys[8] = {
    "size", "size2", "size3", "size4",
    "size5", "size6", "size7", "size8",
};

static const char *const rotation_keys[8] = {
    "rotation", "rotation2", "rotation3", "rotation4",
    "rotation5", "rotation6", "rotation7", "rotation8",
};

static const char *const sides_keys[8] = {
    "polygon_sides", "polygon_sides2", "polygon_sides3",
    "polygon_sides4", "polygon_sides5", "polygon_sides6",
    "polygon_sides7", "polygon_sides8",
};

void shape_geometry_properties(obs_properties_t *props, int slot)
{
    if (slot < 0 || slot > 7)
        return;

    obs_properties_t *group = obs_properties_create();
    obs_property_t *size = obs_properties_add_int_slider(
        group, size_keys[slot], obs_module_text("Size"), 0, 100, 1);
    obs_property_int_set_suffix(size, "%");

    obs_property_t *rot = obs_properties_add_int_slider(
        group, rotation_keys[slot], obs_module_text("Rotation"), 0, 360,
        1);
    obs_property_int_set_suffix(rot, "°");

    obs_property_t *sides = obs_properties_add_int_slider(
        group, sides_keys[slot], obs_module_text("PolygonSides"), 3, 12,
        1);
    obs_property_set_visible(sides, false);

    char gid[48];
    snprintf(gid, sizeof gid, "group_shape%d_geometry", slot + 1);
    obs_properties_add_group(props, gid, obs_module_text("GroupGeometry"),
                 OBS_GROUP_NORMAL, group);
}

void shape_geometry_defaults(obs_data_t *data, int slot)
{
    if (slot < 0 || slot > 7)
        return;
    obs_data_set_default_int(data, size_keys[slot], 50);
    obs_data_set_default_int(data, rotation_keys[slot], 0);
    obs_data_set_default_int(data, sides_keys[slot], 6);
}

void shape_geometry_update(obs_data_t *data, int slot, Shapes &out)
{
    if (slot < 0 || slot > 7)
        return;
    out.size[slot] = (int)obs_data_get_int(data, size_keys[slot]);
    out.rotation[slot] = (int)obs_data_get_int(data, rotation_keys[slot]);

    int sides = (int)obs_data_get_int(data, sides_keys[slot]);
    if (sides < 3)
        sides = 3;
    else if (sides > 12)
        sides = 12;
    out.polygon_sides[slot] = sides;
}

void shape_geometry_set_visible(obs_properties_t *props, int slot,
                    bool visible)
{
    if (slot < 0 || slot > 7)
        return;
    obs_property_t *p = obs_properties_get(props, sides_keys[slot]);
    if (p)
        obs_property_set_visible(p, visible);
}

#include <string.h>

#include "general.hpp"

static bool mirror_axis_modified(obs_properties_t *props,
                    obs_property_t *p, obs_data_t *settings)
{
    if (strcmp(obs_property_name(p), "mirror_axis") != 0)
        return false;
    const bool on =
        obs_data_get_int(settings, "mirror_axis") != MIRROR_NONE;
    obs_property_t *mc = obs_properties_get(props, "mirror_count");
    if (mc)
        obs_property_set_visible(mc, on);
    return true;
}

void general_properties(obs_properties_t *props)
{
    obs_properties_t *group = obs_properties_create();

    obs_property_t *grid = obs_properties_add_list(
        group, "grid_type", obs_module_text("GridType"),
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_INT);
    obs_property_list_add_int(grid, obs_module_text("GridSquare"),
                  GRID_SQUARE);
    obs_property_list_add_int(grid, obs_module_text("GridStaggered"),
                  GRID_STAGGERED);
    obs_property_list_add_int(grid, obs_module_text("GridHex"),
                  GRID_HEX);
    obs_property_list_add_int(grid, obs_module_text("GridDiamond"),
                  GRID_DIAMOND);
    obs_property_list_add_int(grid, obs_module_text("GridPolar"),
                  GRID_POLAR);
    obs_property_list_add_int(grid, obs_module_text("GridRandom"),
                  GRID_RANDOM);
    obs_properties_add_int_slider(group, "density",
                     obs_module_text("Density"), 1, 100, 1);

    obs_property_t *ax = obs_properties_add_list(
        group, "mirror_axis", obs_module_text("MirrorAxis"),
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_INT);
    obs_property_list_add_int(ax, obs_module_text("MirrorNone"),
                  MIRROR_NONE);
    obs_property_list_add_int(ax, obs_module_text("MirrorHorizontal"),
                  MIRROR_H);
    obs_property_list_add_int(ax, obs_module_text("MirrorVertical"),
                  MIRROR_V);
    obs_property_list_add_int(ax, obs_module_text("MirrorBoth"),
                  MIRROR_BOTH);

    obs_property_t *mc = obs_properties_add_int_slider(
        group, "mirror_count", obs_module_text("MirrorCount"),
        1, 16, 1);
    obs_property_int_set_suffix(mc, "×");
    obs_property_set_visible(mc, false);
    obs_property_set_modified_callback(ax, mirror_axis_modified);

    obs_properties_add_group(props, "group_general",
                 obs_module_text("GroupGeneral"),
                 OBS_GROUP_NORMAL, group);
}

void general_defaults(obs_data_t *data)
{
    obs_data_set_default_int(data, "grid_type", GRID_SQUARE);
    obs_data_set_default_int(data, "density", 16);
    obs_data_set_default_int(data, "mirror_axis", MIRROR_NONE);
    obs_data_set_default_int(data, "mirror_count", 6);
    obs_data_set_default_int(data, "mix", 50);
    obs_data_set_default_int(data, "global_opacity", 100);
    obs_data_set_default_int(data, "vignette", 0);
}

void general_update(obs_data_t *data, General &out)
{
    int gt = (int)obs_data_get_int(data, "grid_type");
    if (gt < GRID_SQUARE || gt > GRID_RANDOM)
        gt = GRID_SQUARE;
    out.grid_type = gt;
    out.density = (int)obs_data_get_int(data, "density");

    int ma = (int)obs_data_get_int(data, "mirror_axis");
    if (ma < MIRROR_NONE || ma > MIRROR_BOTH)
        ma = MIRROR_NONE;
    out.mirror_axis = ma;

    int mcnt = (int)obs_data_get_int(data, "mirror_count");
    if (mcnt < 1)
        mcnt = 1;
    else if (mcnt > 16)
        mcnt = 16;
    out.mirror_count = mcnt;

    int mix = (int)obs_data_get_int(data, "mix");
    if (mix < 0)
        mix = 0;
    else if (mix > 100)
        mix = 100;
    out.mix = mix;

    int op = (int)obs_data_get_int(data, "global_opacity");
    if (op < 0)
        op = 0;
    else if (op > 100)
        op = 100;
    out.opacity = op;

    int vig = (int)obs_data_get_int(data, "vignette");
    if (vig < 0)
        vig = 0;
    else if (vig > 100)
        vig = 100;
    out.vignette = vig;
}

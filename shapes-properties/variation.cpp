#include <stdio.h>
#include <string.h>

#include "variation.hpp"

static const char *const vis_mode_keys[8] = {
    "var_vis_mode", "var_vis_mode2", "var_vis_mode3", "var_vis_mode4",
    "var_vis_mode5", "var_vis_mode6", "var_vis_mode7", "var_vis_mode8",
};

static const char *const vis_amount_keys[8] = {
    "var_vis_amount", "var_vis_amount2", "var_vis_amount3",
    "var_vis_amount4", "var_vis_amount5", "var_vis_amount6",
    "var_vis_amount7", "var_vis_amount8",
};

static const char *const vis_speed_keys[8] = {
    "var_vis_speed", "var_vis_speed2", "var_vis_speed3",
    "var_vis_speed4", "var_vis_speed5", "var_vis_speed6",
    "var_vis_speed7", "var_vis_speed8",
};

static const char *const twinkle_keys[8] = {
    "var_twinkle", "var_twinkle2", "var_twinkle3", "var_twinkle4",
    "var_twinkle5", "var_twinkle6", "var_twinkle7", "var_twinkle8",
};

static const char *const twinkle_on_keys[8] = {
    "var_twinkle_on", "var_twinkle_on2", "var_twinkle_on3",
    "var_twinkle_on4", "var_twinkle_on5", "var_twinkle_on6",
    "var_twinkle_on7", "var_twinkle_on8",
};

static const char *const twinkle_speed_keys[8] = {
    "var_twinkle_speed", "var_twinkle_speed2", "var_twinkle_speed3",
    "var_twinkle_speed4", "var_twinkle_speed5", "var_twinkle_speed6",
    "var_twinkle_speed7", "var_twinkle_speed8",
};

static const char *const size_var_keys[8] = {
    "var_size", "var_size2", "var_size3", "var_size4",
    "var_size5", "var_size6", "var_size7", "var_size8",
};

static const char *const rot_var_keys[8] = {
    "var_rotation", "var_rotation2", "var_rotation3", "var_rotation4",
    "var_rotation5", "var_rotation6", "var_rotation7", "var_rotation8",
};

static const char *const hue_var_keys[8] = {
    "var_hue", "var_hue2", "var_hue3", "var_hue4",
    "var_hue5", "var_hue6", "var_hue7", "var_hue8",
};

static int vis_slot_of(const char *name)
{
    for (int s = 0; s < 8; s++) {
        if (strcmp(name, vis_mode_keys[s]) == 0)
            return s;
    }
    return -1;
}

static bool shape_vis_modified(obs_properties_t *props, obs_property_t *p,
                    obs_data_t *settings)
{
    const int slot = vis_slot_of(obs_property_name(p));
    if (slot < 0)
        return false;

    const char *mode =
        obs_data_get_string(settings, vis_mode_keys[slot]);
    const bool on = mode && strcmp(mode, "none") != 0;
    const bool animated = mode && strcmp(mode, "animated") == 0;

    obs_property_t *amount =
        obs_properties_get(props, vis_amount_keys[slot]);
    obs_property_t *speed =
        obs_properties_get(props, vis_speed_keys[slot]);
    if (amount)
        obs_property_set_visible(amount, on);
    if (speed)
        obs_property_set_visible(speed, animated);
    return true;
}

static bool twinkle_on_modified(obs_properties_t *props,
                    obs_property_t *p, obs_data_t *settings)
{
    const char *name = obs_property_name(p);
    int slot = -1;
    for (int s = 0; s < 8; s++) {
        if (strcmp(name, twinkle_on_keys[s]) == 0) {
            slot = s;
            break;
        }
    }
    if (slot < 0)
        return false;
    const bool on = obs_data_get_bool(settings, name);
    obs_property_t *tw =
        obs_properties_get(props, twinkle_keys[slot]);
    if (tw)
        obs_property_set_visible(tw, on);
    obs_property_t *tws =
        obs_properties_get(props, twinkle_speed_keys[slot]);
    if (tws)
        obs_property_set_visible(tws, on);
    return true;
}

void shape_variation_properties(obs_properties_t *props, int slot)
{
    if (slot < 0 || slot > 7)
        return;
    obs_properties_t *group = obs_properties_create();

    obs_property_t *mode = obs_properties_add_list(
        group, vis_mode_keys[slot], obs_module_text("VisibilityMode"),
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
    obs_property_list_add_string(mode, obs_module_text("VisibilityNone"),
                     "none");
    obs_property_list_add_string(mode, obs_module_text("VisibilityStatic"),
                     "static");
    obs_property_list_add_string(mode, obs_module_text("VisibilityAnimated"),
                     "animated");

    obs_property_t *amount = obs_properties_add_int_slider(
        group, vis_amount_keys[slot], obs_module_text("HiddenShapes"),
        0, 100, 1);
    obs_property_int_set_suffix(amount, "%");
    obs_property_set_visible(amount, false);

    obs_property_t *vspeed = obs_properties_add_float_slider(
        group, vis_speed_keys[slot], obs_module_text("VisibilitySpeed"),
        0.0, 20.0, 0.1);
    obs_property_float_set_suffix(vspeed, "Hz");
    obs_property_set_visible(vspeed, false);
    obs_property_set_modified_callback(mode, shape_vis_modified);

    obs_property_t *sz = obs_properties_add_int_slider(
        group, size_var_keys[slot], obs_module_text("SizeVariation"),
        0, 100, 1);
    obs_property_int_set_suffix(sz, "%");

    obs_property_t *rt = obs_properties_add_int_slider(
        group, rot_var_keys[slot], obs_module_text("RotationVariation"),
        0, 360, 1);
    obs_property_int_set_suffix(rt, "°");

    obs_property_t *hu = obs_properties_add_int_slider(
        group, hue_var_keys[slot], obs_module_text("HueVariation"), 0,
        360, 1);
    obs_property_int_set_suffix(hu, "°");
    obs_property_t *tw_on = obs_properties_add_bool(
        group, twinkle_on_keys[slot], obs_module_text("TwinkleOn"));

    obs_property_t *tw = obs_properties_add_int_slider(
        group, twinkle_keys[slot], obs_module_text("Twinkle"), 0, 100,
        1);
    obs_property_int_set_suffix(tw, "%");
    obs_property_set_visible(tw, false);

    obs_property_t *tws = obs_properties_add_float_slider(
        group, twinkle_speed_keys[slot], obs_module_text("TwinkleSpeed"),
        0.0, 20.0, 0.1);
    obs_property_float_set_suffix(tws, "Hz");
    obs_property_set_visible(tws, false);
    obs_property_set_modified_callback(tw_on, twinkle_on_modified);

    char gid[48];
    snprintf(gid, sizeof gid, "group_shape%d_variation", slot + 1);
    obs_properties_add_group(props, gid, obs_module_text("GroupVariation"),
                 OBS_GROUP_NORMAL, group);
}

void shape_variation_defaults(obs_data_t *data, int slot)
{
    if (slot < 0 || slot > 7)
        return;
    obs_data_set_default_string(data, vis_mode_keys[slot], "none");
    obs_data_set_default_int(data, vis_amount_keys[slot], 30);
    obs_data_set_default_double(data, vis_speed_keys[slot], 1.0);
    obs_data_set_default_bool(data, twinkle_on_keys[slot], false);
    obs_data_set_default_int(data, twinkle_keys[slot], 60);
    obs_data_set_default_double(data, twinkle_speed_keys[slot], 1.0);
    obs_data_set_default_int(data, size_var_keys[slot], 0);
    obs_data_set_default_int(data, rot_var_keys[slot], 0);
    obs_data_set_default_int(data, hue_var_keys[slot], 0);
}

void shape_variation_update(obs_data_t *data, int slot, Shapes &out)
{
    if (slot < 0 || slot > 7)
        return;

    const char *mode = obs_data_get_string(data, vis_mode_keys[slot]);
    int vis = 0;
    if (mode) {
        if (strcmp(mode, "static") == 0)
            vis = 1;
        else if (strcmp(mode, "animated") == 0)
            vis = 2;
    }
    out.vis_mode[slot] = vis;

    int amount = (int)obs_data_get_int(data, vis_amount_keys[slot]);
    if (amount < 0)
        amount = 0;
    else if (amount > 100)
        amount = 100;
    out.vis_amount[slot] = amount;

    out.vis_speed[slot] =
        obs_data_get_double(data, vis_speed_keys[slot]);
    out.twinkle[slot] =
        obs_data_get_bool(data, twinkle_on_keys[slot])
            ? (int)obs_data_get_int(data, twinkle_keys[slot])
            : 0;
    out.twinkle_speed[slot] =
        obs_data_get_double(data, twinkle_speed_keys[slot]);
    out.size_var[slot] = (int)obs_data_get_int(data, size_var_keys[slot]);
    out.rotation_var[slot] =
        (int)obs_data_get_int(data, rot_var_keys[slot]);
    out.hue_var[slot] = (int)obs_data_get_int(data, hue_var_keys[slot]);
}

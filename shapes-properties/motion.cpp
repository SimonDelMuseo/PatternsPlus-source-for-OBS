#include <stdio.h>
#include <string.h>

#include "motion.hpp"

static const char *const auto_keys[8] = {
    "auto_rotation", "auto_rotation2", "auto_rotation3",
    "auto_rotation4", "auto_rotation5", "auto_rotation6",
    "auto_rotation7", "auto_rotation8",
};

static const char *const pulse_on_keys[8] = {
    "pulse_on", "pulse_on2", "pulse_on3", "pulse_on4",
    "pulse_on5", "pulse_on6", "pulse_on7", "pulse_on8",
};

static const char *const pulse_keys[8] = {
    "pulse", "pulse2", "pulse3", "pulse4",
    "pulse5", "pulse6", "pulse7", "pulse8",
};

static const char *const pulse_speed_keys[8] = {
    "pulse_speed", "pulse_speed2", "pulse_speed3", "pulse_speed4",
    "pulse_speed5", "pulse_speed6", "pulse_speed7", "pulse_speed8",
};

static const char *const disp_mode_keys[8] = {
    "disp_mode", "disp_mode2", "disp_mode3", "disp_mode4",
    "disp_mode5", "disp_mode6", "disp_mode7", "disp_mode8",
};

static const char *const disp_amt_keys[8] = {
    "disp_amt", "disp_amt2", "disp_amt3", "disp_amt4",
    "disp_amt5", "disp_amt6", "disp_amt7", "disp_amt8",
};

static const char *const disp_freq_keys[8] = {
    "disp_freq", "disp_freq2", "disp_freq3", "disp_freq4",
    "disp_freq5", "disp_freq6", "disp_freq7", "disp_freq8",
};

static int slot_of(const char *name, const char *const *keys)
{
    for (int s = 0; s < 8; s++) {
        if (strcmp(name, keys[s]) == 0)
            return s;
    }
    return -1;
}

static bool pulse_on_modified(obs_properties_t *props,
                   obs_property_t *p, obs_data_t *settings)
{
    const int slot =
        slot_of(obs_property_name(p), pulse_on_keys);
    if (slot < 0)
        return false;
    const bool on = obs_data_get_bool(settings, obs_property_name(p));
    obs_property_t *intensity =
        obs_properties_get(props, pulse_keys[slot]);
    if (intensity)
        obs_property_set_visible(intensity, on);
    obs_property_t *spd =
        obs_properties_get(props, pulse_speed_keys[slot]);
    if (spd)
        obs_property_set_visible(spd, on);
    return true;
}

static bool disp_mode_modified(obs_properties_t *props,
                   obs_property_t *p, obs_data_t *settings)
{
    const int slot =
        slot_of(obs_property_name(p), disp_mode_keys);
    if (slot < 0)
        return false;
    const bool show =
        obs_data_get_int(settings, disp_mode_keys[slot]) !=
        DISP_NONE;
    obs_property_t *amt =
        obs_properties_get(props, disp_amt_keys[slot]);
    if (amt)
        obs_property_set_visible(amt, show);
    obs_property_t *freq =
        obs_properties_get(props, disp_freq_keys[slot]);
    if (freq)
        obs_property_set_visible(freq, show);
    return true;
}

void shape_motion_properties(obs_properties_t *props, int slot)
{
    if (slot < 0 || slot > 7)
        return;
    obs_properties_t *group = obs_properties_create();

    obs_property_t *auto_rot = obs_properties_add_float_slider(
        group, auto_keys[slot], obs_module_text("AutoRotation"),
        -360.0, 360.0, 0.1);
    obs_property_float_set_suffix(auto_rot, "°/s");

    obs_property_t *dmode = obs_properties_add_list(
        group, disp_mode_keys[slot], obs_module_text("DispMode"),
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_INT);
    obs_property_list_add_int(dmode, obs_module_text("DispModeNone"),
                  DISP_NONE);
    obs_property_list_add_int(dmode, obs_module_text("DispModeOrbit"),
                  DISP_ORBIT);
    obs_property_list_add_int(dmode, obs_module_text("DispModeWave"),
                  DISP_WAVE);
    obs_property_list_add_int(dmode, obs_module_text("DispModeRandom"),
                  DISP_RANDOM);
    obs_property_list_add_int(dmode, obs_module_text("DispModeFall"),
                  DISP_FALL);

    obs_property_t *damt = obs_properties_add_int_slider(
        group, disp_amt_keys[slot], obs_module_text("DispAmount"), 0,
        100, 1);
    obs_property_int_set_suffix(damt, "%");
    obs_property_set_visible(damt, false);

    obs_property_t *dfreq = obs_properties_add_float_slider(
        group, disp_freq_keys[slot], obs_module_text("DispFreq"), 0.01,
        10.0, 0.01);
    obs_property_float_set_suffix(dfreq, "Hz");
    obs_property_set_visible(dfreq, false);
    obs_property_t *pulse_on = obs_properties_add_bool(
        group, pulse_on_keys[slot], obs_module_text("PulseOn"));

    obs_property_t *pulse = obs_properties_add_int_slider(
        group, pulse_keys[slot], obs_module_text("Pulse"), 0, 100, 1);
    obs_property_int_set_suffix(pulse, "%");
    obs_property_set_visible(pulse, false);

    obs_property_t *pspeed = obs_properties_add_float_slider(
        group, pulse_speed_keys[slot], obs_module_text("PulseSpeed"),
        0.0, 20.0, 0.1);
    obs_property_float_set_suffix(pspeed, "Hz");
    obs_property_set_visible(pspeed, false);
    obs_property_set_modified_callback(dmode, disp_mode_modified);
    obs_property_set_modified_callback(pulse_on, pulse_on_modified);

    char gid[48];
    snprintf(gid, sizeof gid, "group_shape%d_motion", slot + 1);
    obs_properties_add_group(props, gid, obs_module_text("GroupMovement"),
                 OBS_GROUP_NORMAL, group);
}

void shape_motion_defaults(obs_data_t *data, int slot)
{
    if (slot < 0 || slot > 7)
        return;
    obs_data_set_default_double(data, auto_keys[slot], 0.0);
    obs_data_set_default_bool(data, pulse_on_keys[slot], false);
    obs_data_set_default_int(data, pulse_keys[slot], 50);
    obs_data_set_default_double(data, pulse_speed_keys[slot], 1.0);
    obs_data_set_default_int(data, disp_mode_keys[slot], DISP_NONE);
    obs_data_set_default_int(data, disp_amt_keys[slot], 25);
    obs_data_set_default_double(data, disp_freq_keys[slot], 0.5);
}

void shape_motion_update(obs_data_t *data, int slot, Shapes &out)
{
    if (slot < 0 || slot > 7)
        return;
    out.auto_speed[slot] = obs_data_get_double(data, auto_keys[slot]);
    out.pulse[slot] =
        obs_data_get_bool(data, pulse_on_keys[slot])
            ? (int)obs_data_get_int(data, pulse_keys[slot])
            : 0;
    out.pulse_speed[slot] =
        obs_data_get_double(data, pulse_speed_keys[slot]);
    out.disp_mode[slot] = (int)obs_data_get_int(data, disp_mode_keys[slot]);
    out.disp_amt[slot] = (int)obs_data_get_int(data, disp_amt_keys[slot]);
    out.disp_freq[slot] =
        obs_data_get_double(data, disp_freq_keys[slot]);
}

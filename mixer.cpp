#include "mixer.hpp"
#include "group-reset.hpp"

void mixer_properties(obs_properties_t *props)
{
    obs_properties_t *group = obs_properties_create();
    obs_property_t *mix = obs_properties_add_int_slider(
        group, "mix", obs_module_text("MixProportion"), 0, 100, 1);
    obs_property_int_set_suffix(mix, "%");

    obs_property_t *gop = obs_properties_add_int_slider(
        group, "global_opacity", obs_module_text("GlobalOpacity"),
        0, 100, 1);
    obs_property_int_set_suffix(gop, "%");

    obs_property_t *vig = obs_properties_add_int_slider(
        group, "vignette", obs_module_text("Vignette"), 0, 100, 1);
    obs_property_int_set_suffix(vig, "%");
    general_properties(group);
    motion_properties(group);

    const std::string reset_label = group_reset_label("GroupMixer");
    obs_properties_add_button2(group, "reset_mixer",
                   reset_label.c_str(),
                   reset_group_cb, (void *)"group_mixer");
    obs_properties_add_group(props, "group_mixer",
                 obs_module_text("GroupMixer"),
                 OBS_GROUP_NORMAL, group);
}

void mixer_defaults(obs_data_t *data)
{
    general_defaults(data);
    motion_defaults(data);
}

void mixer_update(obs_data_t *data, General &general,
              Motion &motion)
{
    general_update(data, general);
    motion_update(data, motion);
}

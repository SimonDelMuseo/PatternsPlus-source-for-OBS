#include <string.h>

#include "audio-reactive.hpp"
#include "motion.hpp"

static bool mixer_audio_modified(obs_properties_t *props,
                     obs_property_t *p, obs_data_t *settings)
{
    if (strcmp(obs_property_name(p), "mixer_audio_move") != 0)
        return false;

    const bool on = obs_data_get_bool(settings, "mixer_audio_move");
    obs_property_t *src =
        obs_properties_get(props, "mixer_audio_source");
    if (src)
        obs_property_set_visible(src, on);
    obs_property_t *inten =
        obs_properties_get(props, "mixer_audio_intensity");
    if (inten)
        obs_property_set_visible(inten, on);
    return true;
}

static bool move_on_modified(obs_properties_t *props,
                   obs_property_t *p, obs_data_t *settings)
{
    if (strcmp(obs_property_name(p), "move_on") != 0)
        return false;
    const bool on = obs_data_get_bool(settings, "move_on");
    obs_property_t *tp = obs_properties_get(props, "move_type");
    if (tp)
        obs_property_set_visible(tp, on);
    obs_property_t *sp = obs_properties_get(props, "move_speed");
    if (sp)
        obs_property_set_visible(sp, on);
    obs_property_t *an = obs_properties_get(props, "move_angle");
    if (an)
        obs_property_set_visible(an, on);
    const bool show_freq = on &&
               obs_data_get_int(settings, "move_type") !=
                   MOVE_LINEAR;
    obs_property_t *fr = obs_properties_get(props, "move_freq");
    if (fr)
        obs_property_set_visible(fr, show_freq);
    return true;
}

static bool move_type_modified(obs_properties_t *props,
                   obs_property_t *p, obs_data_t *settings)
{
    if (strcmp(obs_property_name(p), "move_type") != 0)
        return false;
    const bool show_freq =
        obs_data_get_bool(settings, "move_on") &&
        obs_data_get_int(settings, "move_type") != MOVE_LINEAR;
    obs_property_t *fr = obs_properties_get(props, "move_freq");
    if (fr)
        obs_property_set_visible(fr, show_freq);
    return true;
}

static bool drift_on_modified(obs_properties_t *props,
                   obs_property_t *p, obs_data_t *settings)
{
    if (strcmp(obs_property_name(p), "drift_on") != 0)
        return false;
    const bool on = obs_data_get_bool(settings, "drift_on");
    obs_property_t *d = obs_properties_get(props, "drift");
    if (d)
        obs_property_set_visible(d, on);
    obs_property_t *ds = obs_properties_get(props, "drift_speed");
    if (ds)
        obs_property_set_visible(ds, on);
    return true;
}

static bool parallax_modified(obs_properties_t *props,
                  obs_property_t *p, obs_data_t *settings)
{
    if (strcmp(obs_property_name(p), "parallax") != 0)
        return false;
    const bool on = obs_data_get_bool(settings, "parallax");
    obs_property_t *sp = obs_properties_get(props, "parallax_speed");
    if (sp)
        obs_property_set_visible(sp, on);
    obs_property_t *sc = obs_properties_get(props, "parallax_scale");
    if (sc)
        obs_property_set_visible(sc, on);
    obs_property_t *op = obs_properties_get(props, "parallax_opacity");
    if (op)
        obs_property_set_visible(op, on);
    return true;
}

void motion_properties(obs_properties_t *props)
{
    obs_properties_t *group = obs_properties_create();
    obs_property_t *move_on = obs_properties_add_bool(
        group, "move_on", obs_module_text("MoveOn"));

    obs_property_t *type = obs_properties_add_list(
        group, "move_type", obs_module_text("MoveType"),
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_INT);
    obs_property_list_add_int(type, obs_module_text("MoveTypeLinear"),
                  MOVE_LINEAR);
    obs_property_list_add_int(type, obs_module_text("MoveTypeTriangle"),
                  MOVE_TRIANGLE);
    obs_property_list_add_int(type, obs_module_text("MoveTypeBounce"),
                  MOVE_BOUNCE);
    obs_property_list_add_int(type, obs_module_text("MoveTypeEase"),
                  MOVE_EASE);
    obs_property_list_add_int(type, obs_module_text("MoveTypeOrbit"),
                  MOVE_ORBIT);
    obs_property_list_add_int(type, obs_module_text("MoveTypeRandom"),
                  MOVE_RANDOM);
    obs_property_set_visible(type, false);

    obs_property_t *speed = obs_properties_add_float_slider(
        group, "move_speed", obs_module_text("MoveSpeed"), 0.0, 500.0,
        0.1);
    obs_property_float_set_suffix(speed, "px/s");
    obs_property_set_visible(speed, false);

    obs_property_t *angle = obs_properties_add_int_slider(
        group, "move_angle", obs_module_text("MoveAngle"), 0, 360, 1);
    obs_property_int_set_suffix(angle, "°");
    obs_property_set_visible(angle, false);

    obs_property_t *freq = obs_properties_add_float_slider(
        group, "move_freq", obs_module_text("MoveFreq"), 0.01, 10.0,
        0.01);
    obs_property_float_set_suffix(freq, "Hz");
    obs_property_set_visible(freq, false);

    obs_property_set_modified_callback(move_on, move_on_modified);
    obs_property_set_modified_callback(type, move_type_modified);
    obs_property_t *drift_on = obs_properties_add_bool(
        group, "drift_on", obs_module_text("DriftOn"));

    obs_property_t *drift = obs_properties_add_float_slider(
        group, "drift", obs_module_text("Drift"), 0.0, 200.0, 0.1);
    obs_property_float_set_suffix(drift, "px");
    obs_property_set_visible(drift, false);

    obs_property_t *drift_speed = obs_properties_add_float_slider(
        group, "drift_speed", obs_module_text("DriftSpeed"), 0.0, 10.0,
        0.1);
    obs_property_float_set_suffix(drift_speed, "Hz");
    obs_property_set_visible(drift_speed, false);
    obs_property_set_modified_callback(drift_on, drift_on_modified);

    obs_property_t *amove = obs_properties_add_bool(
        group, "mixer_audio_move", obs_module_text("AudioMove"));
    obs_property_t *asrc = obs_properties_add_list(
        group, "mixer_audio_source", obs_module_text("AudioSource"),
        OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
    audio_fill_list(asrc);
    obs_property_set_visible(asrc, false);

    obs_property_t *aint = obs_properties_add_int_slider(
        group, "mixer_audio_intensity", obs_module_text("AudioIntensity"),
        0, 100, 1);
    obs_property_int_set_suffix(aint, "%");
    obs_property_set_visible(aint, false);
    obs_property_set_modified_callback(amove, mixer_audio_modified);
    obs_property_t *px_on = obs_properties_add_bool(
        group, "parallax", obs_module_text("Parallax"));

    obs_property_t *px_speed = obs_properties_add_int_slider(
        group, "parallax_speed", obs_module_text("ParallaxSpeed"), 0, 300,
        1);
    obs_property_int_set_suffix(px_speed, "%");
    obs_property_set_visible(px_speed, false);

    obs_property_t *px_scale = obs_properties_add_int_slider(
        group, "parallax_scale", obs_module_text("ParallaxScale"), 25, 400,
        1);
    obs_property_int_set_suffix(px_scale, "%");
    obs_property_set_visible(px_scale, false);

    obs_property_t *px_opacity = obs_properties_add_int_slider(
        group, "parallax_opacity", obs_module_text("ParallaxOpacity"), 0,
        100, 1);
    obs_property_int_set_suffix(px_opacity, "%");
    obs_property_set_visible(px_opacity, false);
    obs_property_set_modified_callback(px_on, parallax_modified);

    obs_properties_add_group(props, "group_motion",
                 obs_module_text("GroupMovement"),
                 OBS_GROUP_NORMAL, group);
}

void motion_defaults(obs_data_t *data)
{
    obs_data_set_default_bool(data, "move_on", false);
    obs_data_set_default_double(data, "move_speed", 200.0);
    obs_data_set_default_int(data, "move_angle", 0);
    obs_data_set_default_int(data, "move_type", MOVE_LINEAR);
    obs_data_set_default_double(data, "move_freq", 0.2);
    obs_data_set_default_bool(data, "drift_on", false);
    obs_data_set_default_double(data, "drift", 15.0);
    obs_data_set_default_double(data, "drift_speed", 1.0);
    obs_data_set_default_bool(data, "parallax", false);
    obs_data_set_default_int(data, "parallax_speed", 50);
    obs_data_set_default_int(data, "parallax_scale", 60);
    obs_data_set_default_int(data, "parallax_opacity", 50);
    obs_data_set_default_bool(data, "mixer_audio_move", false);
    obs_data_set_default_string(data, "mixer_audio_source", "");
    obs_data_set_default_int(data, "mixer_audio_intensity", 100);
}

void motion_update(obs_data_t *data, Motion &out)
{
    out.speed = obs_data_get_bool(data, "move_on")
            ? obs_data_get_double(data, "move_speed")
            : 0.0;
    out.angle = (int)obs_data_get_int(data, "move_angle");
    out.type = (int)obs_data_get_int(data, "move_type");
    out.freq = obs_data_get_double(data, "move_freq");
    out.drift = obs_data_get_bool(data, "drift_on")
            ? obs_data_get_double(data, "drift")
            : 0.0;
    out.drift_speed = obs_data_get_double(data, "drift_speed");
    out.parallax = obs_data_get_bool(data, "parallax");
    out.px_speed = (int)obs_data_get_int(data, "parallax_speed");
    out.px_scale = (int)obs_data_get_int(data, "parallax_scale");
    out.px_opacity = (int)obs_data_get_int(data, "parallax_opacity");
    out.audio_move = obs_data_get_bool(data, "mixer_audio_move");
    const char *asrc = obs_data_get_string(data, "mixer_audio_source");
    out.audio_source = asrc ? asrc : "";
    out.audio_intensity =
        (int)obs_data_get_int(data, "mixer_audio_intensity");
}

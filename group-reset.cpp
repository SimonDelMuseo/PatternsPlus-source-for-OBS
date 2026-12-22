#include "group-reset.hpp"
#include "background.hpp"
#include "shapes.hpp"
#include "mixer.hpp"

static void reset_walk(obs_properties_t *props, obs_data_t *settings,
               obs_data_t *def)
{
    obs_property_t *p = obs_properties_first(props);
    while (p) {
        const obs_property_type type = obs_property_get_type(p);
        const char *name = obs_property_name(p);

        if (type == OBS_PROPERTY_GROUP) {
            reset_walk(obs_property_group_content(p), settings, def);
        } else if (type == OBS_PROPERTY_BOOL) {
            obs_data_set_bool(settings, name,
                      obs_data_get_default_bool(def, name));
        } else if (type == OBS_PROPERTY_INT ||
               type == OBS_PROPERTY_COLOR ||
               type == OBS_PROPERTY_COLOR_ALPHA) {
            obs_data_set_int(settings, name,
                     obs_data_get_default_int(def, name));
        } else if (type == OBS_PROPERTY_FLOAT) {
            obs_data_set_double(settings, name,
                        obs_data_get_default_double(def, name));
        } else if (type == OBS_PROPERTY_LIST) {
            switch (obs_property_list_format(p)) {
            case OBS_COMBO_FORMAT_INT:
                obs_data_set_int(settings, name,
                         obs_data_get_default_int(def, name));
                break;
            case OBS_COMBO_FORMAT_FLOAT:
                obs_data_set_double(settings, name,
                            obs_data_get_default_double(def, name));
                break;
            default:
                obs_data_set_string(settings, name,
                            obs_data_get_default_string(def, name));
                break;
            }
        } else if (type == OBS_PROPERTY_PATH ||
               type == OBS_PROPERTY_TEXT ||
               type == OBS_PROPERTY_EDITABLE_LIST) {
            const char *t = obs_data_get_default_string(def, name);
            obs_data_set_string(settings, name, t ? t : "");
        }
        obs_property_next(&p);
    }
}

bool reset_group_cb(obs_properties_t *props, obs_property_t *, void *data)
{
    const char *group_name = static_cast<const char *>(data);
    if (!group_name)
        return false;
    obs_source_t *source = props_source(props);
    if (!source)
        return false;

    obs_property_t *group = obs_properties_get(props, group_name);
    if (!group)
        return false;
    obs_data_t *settings = obs_source_get_settings(source);
    if (!settings)
        return false;

    obs_data_t *def = obs_data_create();
    background_defaults(def);
    shapes_defaults(def);
    mixer_defaults(def);
    reset_walk(obs_property_group_content(group), settings, def);

    obs_data_release(def);
    obs_source_update(source, settings);
    obs_data_release(settings);
    obs_source_update_properties(source);
    return false;
}

std::string group_reset_label(const char *group_label_key)
{
    return std::string(obs_module_text(group_label_key)) + " " +
           obs_module_text("ResetDefault");
}

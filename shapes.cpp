#include <string.h>

#include <unordered_map>

#include "shapes.hpp"
#include "shapes-properties/geometry.hpp"
#include "shapes-properties/motion.hpp"
#include "shapes-properties/style.hpp"
#include "shapes-properties/variation.hpp"
#include "group-reset.hpp"

static const char *const shape_keys[Shapes::kMax] = {
    "shape", "shape2", "shape3", "shape4", "shape5", "shape6",
    "shape7", "shape8",
};

static const char *const shape_label_keys[Shapes::kMax] = {
    "Shape", "SecondShape", "Shape3", "Shape4", "Shape5", "Shape6",
    "Shape7", "Shape8",
};

static const char *const image_path_keys[Shapes::kMax] = {
    "image_path", "image_path2", "image_path3", "image_path4",
    "image_path5", "image_path6", "image_path7", "image_path8",
};

static const char *const source_name_keys[Shapes::kMax] = {
    "obs_source_name", "obs_source_name2", "obs_source_name3",
    "obs_source_name4", "obs_source_name5", "obs_source_name6",
    "obs_source_name7", "obs_source_name8",
};

static std::unordered_map<obs_properties_t *, obs_source_t *> g_props_source;

obs_source_t *props_source(obs_properties_t *props)
{
    auto it = g_props_source.find(props);
    return it != g_props_source.end() ? it->second : nullptr;
}

static bool shape_modified(obs_properties_t *props, obs_property_t *p,
                   obs_data_t *settings)
{
    const char *name = obs_property_name(p);
    int slot = -1;
    for (int i = 0; i < Shapes::kMax; i++) {
        if (strcmp(name, shape_keys[i]) == 0) {
            slot = i;
            break;
        }
    }
    if (slot < 0)
        return false;

    const char *shape =
        obs_data_get_string(settings, shape_keys[slot]);
    const bool is_poly = shape && (strcmp(shape, "polygon") == 0 ||
                       strcmp(shape, "polygon_outline") == 0);
    const bool is_img = shape && strcmp(shape, "custom_image") == 0;
    const bool is_sec = shape && strcmp(shape, "obs_source") == 0;
    shape_geometry_set_visible(props, slot, is_poly);

    obs_property_t *path =
        obs_properties_get(props, image_path_keys[slot]);
    if (path)
        obs_property_set_visible(path, is_img);

    obs_property_t *sec =
        obs_properties_get(props, source_name_keys[slot]);
    if (sec)
        obs_property_set_visible(sec, is_sec);
    return true;
}

static bool shape_count_change(obs_properties_t *props, int delta)
{
    obs_source_t *source = props_source(props);
    if (!source)
        return false;

    obs_data_t *settings = obs_source_get_settings(source);
    if (settings) {
        int count =
            (int)obs_data_get_int(settings, "shape_count") + delta;
        if (count < 1)
            count = 1;
        else if (count > Shapes::kMax)
            count = Shapes::kMax;
        obs_data_set_int(settings, "shape_count", count);
        obs_source_update(source, settings);
        obs_data_release(settings);
        obs_source_update_properties(source);
    }
    return false;
}

static bool shape_add_cb(obs_properties_t *props, obs_property_t *,
                 void *)
{
    return shape_count_change(props, +1);
}

static bool shape_remove_cb(obs_properties_t *props, obs_property_t *,
                void *)
{
    return shape_count_change(props, -1);
}

static void add_shape_list(obs_properties_t *group, const char *setting,
                   const char *label)
{
    obs_property_t *list = obs_properties_add_list(group, setting, label,
                                OBS_COMBO_TYPE_LIST,
                                OBS_COMBO_FORMAT_STRING);
    obs_property_list_add_string(list, obs_module_text("ShapeDot"), "dot");
    obs_property_list_add_string(list, obs_module_text("ShapeSquare"),
                     "square");
    obs_property_list_add_string(list, obs_module_text("ShapeDiamond"),
                     "diamond");
    obs_property_list_add_string(list, obs_module_text("ShapePlus"),
                     "plus");
    obs_property_list_add_string(list, obs_module_text("ShapePolygon"),
                     "polygon");
    obs_property_list_add_string(list, obs_module_text("ShapeStar"),
                     "star");
    obs_property_list_add_string(list, obs_module_text("ShapeLinesH"),
                     "lines_h");
    obs_property_list_add_string(list, obs_module_text("ShapeLinesV"),
                     "lines_v");
    obs_property_list_add_string(list,
                     obs_module_text("ShapeCustomImage"),
                     "custom_image");
    obs_property_list_add_string(list,
                     obs_module_text("ShapeObsSource"),
                     "obs_source");
}

static int shape_type_from(const char *shape)
{
    int type = SHAPE_DOT;
    char base[48];

    if (shape) {
        size_t n = strlen(shape);
        if (n > 8 && strcmp(shape + n - 8, "_outline") == 0 &&
            n - 8 < sizeof base) {
            memcpy(base, shape, n - 8);
            base[n - 8] = '\0';
            shape = base;
        }

        if (strcmp(shape, "square") == 0)
            type = SHAPE_SQUARE;
        else if (strcmp(shape, "diamond") == 0)
            type = SHAPE_DIAMOND;
        else if (strcmp(shape, "plus") == 0)
            type = SHAPE_PLUS;
        else if (strcmp(shape, "polygon") == 0)
            type = SHAPE_POLYGON;
        else if (strcmp(shape, "star") == 0)
            type = SHAPE_STAR;
        else if (strcmp(shape, "lines_h") == 0)
            type = SHAPE_LINES_H;
        else if (strcmp(shape, "lines_v") == 0)
            type = SHAPE_LINES_V;
        else if (strcmp(shape, "custom_image") == 0)
            type = SHAPE_CUSTOM_IMAGE;
        else if (strcmp(shape, "obs_source") == 0)
            type = SHAPE_OBS_SOURCE;
    }
    return type;
}

struct src_enum_ctx {
    obs_property_t *list;
    obs_source_t *self;
};

static bool add_source_item(void *param, obs_source_t *sec)
{
    auto *ctx = static_cast<src_enum_ctx *>(param);

    if (sec == ctx->self)
        return true;
    const char *id = obs_source_get_unversioned_id(sec);
    if (id && strcmp(id, "patterns_source") == 0)
        return true;
    if (!(obs_source_get_output_flags(sec) & OBS_SOURCE_VIDEO))
        return true;

    const char *name = obs_source_get_name(sec);
    if (name && *name)
        obs_property_list_add_string(ctx->list, name, name);
    return true;
}

void shapes_properties(obs_properties_t *props, obs_source_t *self)
{
    g_props_source[props] = self;

    int count = 1;
    if (self) {
        obs_data_t *settings = obs_source_get_settings(self);
        if (settings) {
            count = (int)obs_data_get_int(settings, "shape_count");
            obs_data_release(settings);
        }
    }
    if (count < 1)
        count = 1;
    else if (count > Shapes::kMax)
        count = Shapes::kMax;
    obs_properties_t *group = obs_properties_create();

    static const char *const group_ids[Shapes::kMax] = {
        "group_shape1", "group_shape2", "group_shape3", "group_shape4",
        "group_shape5", "group_shape6", "group_shape7", "group_shape8",
    };
    static const char *const group_label_keys[Shapes::kMax] = {
        "GroupShape1", "GroupShape2", "GroupShape3", "GroupShape4",
        "GroupShape5", "GroupShape6", "GroupShape7", "GroupShape8",
    };
    static const char *const reset_btn_ids[Shapes::kMax] = {
        "reset_shape1", "reset_shape2", "reset_shape3", "reset_shape4",
        "reset_shape5", "reset_shape6", "reset_shape7", "reset_shape8",
    };
    for (int i = 0; i < count; i++) {
        obs_properties_t *sr = obs_properties_create();
        add_shape_list(sr, shape_keys[i],
                   obs_module_text(shape_label_keys[i]));

        obs_property_t *path = obs_properties_add_path(
            sr, image_path_keys[i], obs_module_text("ImagePath"),
            OBS_PATH_FILE, obs_module_text("ImageFilter"), nullptr);
        obs_property_set_visible(path, false);

        obs_property_t *sec_list = obs_properties_add_list(
            sr, source_name_keys[i], obs_module_text("ObsSourceName"),
            OBS_COMBO_TYPE_LIST, OBS_COMBO_FORMAT_STRING);
        obs_property_set_visible(sec_list, false);
        if (self) {
            src_enum_ctx ctx{sec_list, self};
            obs_enum_sources(add_source_item, &ctx);
        }

        shape_geometry_properties(sr, i);
        shape_style_properties(sr, i, self);
        shape_motion_properties(sr, i);
        shape_variation_properties(sr, i);

        const std::string reset_label =
            group_reset_label(group_label_keys[i]);
        obs_properties_add_button2(sr, reset_btn_ids[i],
                       reset_label.c_str(),
                       reset_group_cb, (void *)group_ids[i]);

        obs_properties_add_group(group, group_ids[i],
                     obs_module_text(group_label_keys[i]),
                     OBS_GROUP_NORMAL, sr);
    }

    obs_properties_add_button(group, "add_shape",
                  obs_module_text("AddShape"),
                  shape_add_cb);
    if (count > 1)
        obs_properties_add_button(group, "remove_shape",
                      obs_module_text("RemoveShape"),
                      shape_remove_cb);

    for (int i = 0; i < count; i++) {
        obs_property_t *shape =
            obs_properties_get(group, shape_keys[i]);
        if (shape)
            obs_property_set_modified_callback(shape,
                               shape_modified);
    }

    obs_properties_add_group(props, "group_shapes",
                 obs_module_text("GroupShapes"),
                 OBS_GROUP_NORMAL, group);
}

void shapes_defaults(obs_data_t *data)
{
    obs_data_set_default_int(data, "shape_count", 1);
    for (int i = 0; i < Shapes::kMax; i++) {
        obs_data_set_default_string(data, shape_keys[i], "dot");
        shape_style_defaults(data, i);
        shape_geometry_defaults(data, i);
        shape_motion_defaults(data, i);
        shape_variation_defaults(data, i);
        obs_data_set_default_string(data, image_path_keys[i], "");
        obs_data_set_default_string(data, source_name_keys[i], "");
    }
}

void shapes_update(obs_data_t *data, Shapes &out)
{
    int count = (int)obs_data_get_int(data, "shape_count");
    if (count < 1)
        count = 1;
    else if (count > Shapes::kMax)
        count = Shapes::kMax;
    out.count = count;

    for (int i = 0; i < Shapes::kMax; i++) {
        out.types[i] = shape_type_from(
            obs_data_get_string(data, shape_keys[i]));
        shape_style_update(data, i, out);
        shape_geometry_update(data, i, out);
        shape_motion_update(data, i, out);
        shape_variation_update(data, i, out);

        const char *path =
            obs_data_get_string(data, image_path_keys[i]);
        out.image_path[i] = path ? path : "";
        const char *sname =
            obs_data_get_string(data, source_name_keys[i]);
        out.source_name[i] = sname ? sname : "";
    }
}

void shapes_migrate(obs_data_t *data)
{
    for (int i = 0; i < Shapes::kMax; i++) {
        const int type = shape_type_from(
            obs_data_get_string(data, shape_keys[i]));
        shape_style_migrate(data, i, type);
    }
}

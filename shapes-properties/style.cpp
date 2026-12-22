#include <stdio.h>
#include <string.h>

#include "style.hpp"

static const char *const color_keys[8] = {
    "color", "color2", "color3", "color4",
    "color5", "color6", "color7", "color8",
};

static const char *const stroke_keys[8] = {
    "stroke", "stroke2", "stroke3", "stroke4",
    "stroke5", "stroke6", "stroke7", "stroke8",
};

static const char *const edge_keys[8] = {
    "edge_smooth", "edge_smooth2", "edge_smooth3", "edge_smooth4",
    "edge_smooth5", "edge_smooth6", "edge_smooth7", "edge_smooth8",
};

static const char *const opacity_keys[8] = {
    "opacity", "opacity2", "opacity3", "opacity4",
    "opacity5", "opacity6", "opacity7", "opacity8",
};

static const char *const stroke_color_keys[8] = {
    "stroke_color", "stroke_color2", "stroke_color3",
    "stroke_color4", "stroke_color5", "stroke_color6",
    "stroke_color7", "stroke_color8",
};

static const char *const stroke_opacity_keys[8] = {
    "stroke_opacity", "stroke_opacity2", "stroke_opacity3",
    "stroke_opacity4", "stroke_opacity5", "stroke_opacity6",
    "stroke_opacity7", "stroke_opacity8",
};

static const char *const fill_grad_keys[8] = {
    "fill_grad", "fill_grad2", "fill_grad3", "fill_grad4",
    "fill_grad5", "fill_grad6", "fill_grad7", "fill_grad8",
};

static const char *const fill_grad_color_keys[8] = {
    "fill_grad_color", "fill_grad_color2", "fill_grad_color3",
    "fill_grad_color4", "fill_grad_color5", "fill_grad_color6",
    "fill_grad_color7", "fill_grad_color8",
};

static const char *const stroke_grad_keys[8] = {
    "stroke_grad", "stroke_grad2", "stroke_grad3", "stroke_grad4",
    "stroke_grad5", "stroke_grad6", "stroke_grad7", "stroke_grad8",
};

static const char *const stroke_grad_color_keys[8] = {
    "stroke_grad_color", "stroke_grad_color2", "stroke_grad_color3",
    "stroke_grad_color4", "stroke_grad_color5", "stroke_grad_color6",
    "stroke_grad_color7", "stroke_grad_color8",
};

static const char *const fill_grad_type_keys[8] = {
    "fill_grad_type", "fill_grad_type2", "fill_grad_type3",
    "fill_grad_type4", "fill_grad_type5", "fill_grad_type6",
    "fill_grad_type7", "fill_grad_type8",
};

static const char *const fill_grad_invert_keys[8] = {
    "fill_grad_invert", "fill_grad_invert2", "fill_grad_invert3",
    "fill_grad_invert4", "fill_grad_invert5", "fill_grad_invert6",
    "fill_grad_invert7", "fill_grad_invert8",
};

static const char *const fill_grad_dir_keys[8] = {
    "fill_grad_dir", "fill_grad_dir2", "fill_grad_dir3",
    "fill_grad_dir4", "fill_grad_dir5", "fill_grad_dir6",
    "fill_grad_dir7", "fill_grad_dir8",
};

static const char *const stroke_grad_type_keys[8] = {
    "stroke_grad_type", "stroke_grad_type2", "stroke_grad_type3",
    "stroke_grad_type4", "stroke_grad_type5", "stroke_grad_type6",
    "stroke_grad_type7", "stroke_grad_type8",
};

static const char *const stroke_grad_invert_keys[8] = {
    "stroke_grad_invert", "stroke_grad_invert2",
    "stroke_grad_invert3", "stroke_grad_invert4",
    "stroke_grad_invert5", "stroke_grad_invert6",
    "stroke_grad_invert7", "stroke_grad_invert8",
};

static const char *const stroke_grad_dir_keys[8] = {
    "stroke_grad_dir", "stroke_grad_dir2", "stroke_grad_dir3",
    "stroke_grad_dir4", "stroke_grad_dir5", "stroke_grad_dir6",
    "stroke_grad_dir7", "stroke_grad_dir8",
};

static const char *const grain_on_keys[8] = {
    "grain_on", "grain_on2", "grain_on3", "grain_on4",
    "grain_on5", "grain_on6", "grain_on7", "grain_on8",
};

static const char *const grain_keys[8] = {
    "grain", "grain2", "grain3", "grain4",
    "grain5", "grain6", "grain7", "grain8",
};

static const char *const grain_scale_keys[8] = {
    "grain_scale", "grain_scale2", "grain_scale3", "grain_scale4",
    "grain_scale5", "grain_scale6", "grain_scale7", "grain_scale8",
};

static const char *const glow_on_keys[8] = {
    "glow_on", "glow_on2", "glow_on3", "glow_on4",
    "glow_on5", "glow_on6", "glow_on7", "glow_on8",
};

static const char *const glow_color_keys[8] = {
    "glow_color", "glow_color2", "glow_color3", "glow_color4",
    "glow_color5", "glow_color6", "glow_color7", "glow_color8",
};

static const char *const shadow_on_keys[8] = {
    "shadow_on", "shadow_on2", "shadow_on3", "shadow_on4",
    "shadow_on5", "shadow_on6", "shadow_on7", "shadow_on8",
};

static const char *const shadow_angle_keys[8] = {
    "shadow_angle", "shadow_angle2", "shadow_angle3",
    "shadow_angle4", "shadow_angle5", "shadow_angle6",
    "shadow_angle7", "shadow_angle8",
};

static const char *const shadow_dist_keys[8] = {
    "shadow_dist", "shadow_dist2", "shadow_dist3", "shadow_dist4",
    "shadow_dist5", "shadow_dist6", "shadow_dist7", "shadow_dist8",
};

static const char *const shadow_blur_type_keys[8] = {
    "shadow_blur_type", "shadow_blur_type2", "shadow_blur_type3",
    "shadow_blur_type4", "shadow_blur_type5", "shadow_blur_type6",
    "shadow_blur_type7", "shadow_blur_type8",
};

static const char *const shadow_blur_keys[8] = {
    "shadow_blur", "shadow_blur2", "shadow_blur3", "shadow_blur4",
    "shadow_blur5", "shadow_blur6", "shadow_blur7", "shadow_blur8",
};

static const char *const fill_tex_on_keys[8] = {
    "fill_tex_on", "fill_tex_on2", "fill_tex_on3", "fill_tex_on4",
    "fill_tex_on5", "fill_tex_on6", "fill_tex_on7", "fill_tex_on8",
};

static const char *const fill_tex_mode_keys[8] = {
    "fill_tex_mode", "fill_tex_mode2", "fill_tex_mode3",
    "fill_tex_mode4", "fill_tex_mode5", "fill_tex_mode6",
    "fill_tex_mode7", "fill_tex_mode8",
};

static const char *const fill_tex_source_keys[8] = {
    "fill_tex_source", "fill_tex_source2", "fill_tex_source3",
    "fill_tex_source4", "fill_tex_source5", "fill_tex_source6",
    "fill_tex_source7", "fill_tex_source8",
};

static const char *const glow_keys[8] = {
    "glow", "glow2", "glow3", "glow4",
    "glow5", "glow6", "glow7", "glow8",
};

static const char *const shadow_keys[8] = {
    "shadow", "shadow2", "shadow3", "shadow4",
    "shadow5", "shadow6", "shadow7", "shadow8",
};

static const char *const shadow_color_keys[8] = {
    "shadow_color", "shadow_color2", "shadow_color3",
    "shadow_color4", "shadow_color5", "shadow_color6",
    "shadow_color7", "shadow_color8",
};

static const char *const fill_tex_keys[8] = {
    "fill_tex", "fill_tex2", "fill_tex3", "fill_tex4",
    "fill_tex5", "fill_tex6", "fill_tex7", "fill_tex8",
};

static int key_slot(const char *name, const char *base)
{
    size_t n = strlen(base);
    if (strcmp(name, base) == 0)
        return 0;
    if (strncmp(name, base, n) == 0 && name[n] >= '2' &&
        name[n] <= '8' && name[n + 1] == '\0')
        return name[n] - '1';
    return -1;
}

static bool fill_grad_modified(obs_properties_t *props,
                   obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p), "fill_grad");
    if (slot < 0)
        return false;
    const bool on = obs_data_get_bool(settings, obs_property_name(p));
    obs_property_t *color =
        obs_properties_get(props, fill_grad_color_keys[slot]);
    if (color)
        obs_property_set_visible(color, on);
    obs_property_t *typ =
        obs_properties_get(props, fill_grad_type_keys[slot]);
    if (typ)
        obs_property_set_visible(typ, on);
    obs_property_t *inv =
        obs_properties_get(props, fill_grad_invert_keys[slot]);
    if (inv)
        obs_property_set_visible(inv, on);
    obs_property_t *dir =
        obs_properties_get(props, fill_grad_dir_keys[slot]);
    if (dir)
        obs_property_set_visible(
            dir, on && obs_data_get_int(
                 settings, fill_grad_type_keys[slot]) != 1);
    return true;
}

static bool stroke_grad_modified(obs_properties_t *props,
                     obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p), "stroke_grad");
    if (slot < 0)
        return false;
    const bool on = obs_data_get_bool(settings, obs_property_name(p));
    obs_property_t *color =
        obs_properties_get(props, stroke_grad_color_keys[slot]);
    if (color)
        obs_property_set_visible(color, on);
    obs_property_t *typ =
        obs_properties_get(props, stroke_grad_type_keys[slot]);
    if (typ)
        obs_property_set_visible(typ, on);
    obs_property_t *inv =
        obs_properties_get(props, stroke_grad_invert_keys[slot]);
    if (inv)
        obs_property_set_visible(inv, on);
    obs_property_t *dir =
        obs_properties_get(props, stroke_grad_dir_keys[slot]);
    if (dir)
        obs_property_set_visible(
            dir, on && obs_data_get_int(
                 settings, stroke_grad_type_keys[slot]) != 1);
    return true;
}

static bool fill_grad_type_modified(obs_properties_t *props,
                    obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p), "fill_grad_type");
    if (slot < 0)
        return false;
    const bool on =
        obs_data_get_bool(settings, fill_grad_keys[slot]);
    obs_property_t *dir =
        obs_properties_get(props, fill_grad_dir_keys[slot]);
    if (dir)
        obs_property_set_visible(
            dir, on && obs_data_get_int(
                 settings, obs_property_name(p)) != 1);
    return true;
}

static bool stroke_grad_type_modified(obs_properties_t *props,
                      obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p), "stroke_grad_type");
    if (slot < 0)
        return false;
    const bool on =
        obs_data_get_bool(settings, stroke_grad_keys[slot]);
    obs_property_t *dir =
        obs_properties_get(props, stroke_grad_dir_keys[slot]);
    if (dir)
        obs_property_set_visible(
            dir, on && obs_data_get_int(
                 settings, obs_property_name(p)) != 1);
    return true;
}

static bool grain_on_modified(obs_properties_t *props,
                   obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p), "grain_on");
    if (slot < 0)
        return false;
    const bool on = obs_data_get_bool(settings, obs_property_name(p));
    obs_property_t *gr =
        obs_properties_get(props, grain_keys[slot]);
    if (gr)
        obs_property_set_visible(gr, on);
    obs_property_t *gs =
        obs_properties_get(props, grain_scale_keys[slot]);
    if (gs)
        obs_property_set_visible(gs, on);
    return true;
}

static bool glow_on_modified(obs_properties_t *props,
                  obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p), "glow_on");
    if (slot < 0)
        return false;
    const bool on = obs_data_get_bool(settings, obs_property_name(p));
    obs_property_t *it =
        obs_properties_get(props, glow_keys[slot]);
    if (it)
        obs_property_set_visible(it, on);
    obs_property_t *col =
        obs_properties_get(props, glow_color_keys[slot]);
    if (col)
        obs_property_set_visible(col, on);
    return true;
}

static bool shadow_on_modified(obs_properties_t *props,
                   obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p), "shadow_on");
    if (slot < 0)
        return false;
    const bool on = obs_data_get_bool(settings, obs_property_name(p));
    obs_property_t *op =
        obs_properties_get(props, shadow_keys[slot]);
    if (op)
        obs_property_set_visible(op, on);
    obs_property_t *ang =
        obs_properties_get(props, shadow_angle_keys[slot]);
    if (ang)
        obs_property_set_visible(ang, on);
    obs_property_t *dist =
        obs_properties_get(props, shadow_dist_keys[slot]);
    if (dist)
        obs_property_set_visible(dist, on);
    obs_property_t *bt =
        obs_properties_get(props, shadow_blur_type_keys[slot]);
    if (bt)
        obs_property_set_visible(bt, on);
    obs_property_t *col =
        obs_properties_get(props, shadow_color_keys[slot]);
    if (col)
        obs_property_set_visible(col, on);
    obs_property_t *bl =
        obs_properties_get(props, shadow_blur_keys[slot]);
    if (bl)
        obs_property_set_visible(
            bl, on && obs_data_get_int(
                 settings, shadow_blur_type_keys[slot]) != 0);
    return true;
}

static bool shadow_blur_modified(obs_properties_t *props,
                     obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p),
                "shadow_blur_type");
    if (slot < 0)
        return false;
    obs_property_t *bl =
        obs_properties_get(props, shadow_blur_keys[slot]);
    if (bl)
        obs_property_set_visible(
            bl, obs_data_get_int(settings, obs_property_name(p)) != 0);
    return true;
}

static bool fill_tex_on_modified(obs_properties_t *props,
                     obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p), "fill_tex_on");
    if (slot < 0)
        return false;
    const bool on = obs_data_get_bool(settings, obs_property_name(p));
    obs_property_t *mode =
        obs_properties_get(props, fill_tex_mode_keys[slot]);
    if (mode)
        obs_property_set_visible(mode, on);
    const bool img = on &&
        obs_data_get_int(settings, fill_tex_mode_keys[slot]) == 0;
    obs_property_t *path =
        obs_properties_get(props, fill_tex_keys[slot]);
    if (path)
        obs_property_set_visible(path, img);
    obs_property_t *src =
        obs_properties_get(props, fill_tex_source_keys[slot]);
    if (src)
        obs_property_set_visible(src, on && !img);
    return true;
}

static bool fill_tex_mode_modified(obs_properties_t *props,
                       obs_property_t *p, obs_data_t *settings)
{
    int slot = key_slot(obs_property_name(p), "fill_tex_mode");
    if (slot < 0)
        return false;
    const bool on =
        obs_data_get_bool(settings, fill_tex_on_keys[slot]);
    const bool img =
        obs_data_get_int(settings, obs_property_name(p)) == 0;
    obs_property_t *path =
        obs_properties_get(props, fill_tex_keys[slot]);
    if (path)
        obs_property_set_visible(path, on && img);
    obs_property_t *src =
        obs_properties_get(props, fill_tex_source_keys[slot]);
    if (src)
        obs_property_set_visible(src, on && !img);
    return true;
}

struct src_enum_ctx {
    obs_property_t *list;
    obs_source_t *self;
};

static bool add_source_item(void *param, obs_source_t *src)
{
    auto *ctx = static_cast<src_enum_ctx *>(param);

    if (src == ctx->self)
        return true;
    const char *id = obs_source_get_unversioned_id(src);
    if (id && strcmp(id, "patterns_source") == 0)
        return true;
    if (!(obs_source_get_output_flags(src) & OBS_SOURCE_VIDEO))
        return true;

    const char *name = obs_source_get_name(src);
    if (name && *name)
        obs_property_list_add_string(ctx->list, name, name);
    return true;
}

void shape_style_properties(obs_properties_t *props, int slot,
                obs_source_t *self)
{
    if (slot < 0 || slot > 7)
        return;
    obs_properties_t *group = obs_properties_create();
    obs_properties_add_color(group, color_keys[slot],
                 obs_module_text("ShapeColor"));

    obs_property_t *fgrad = obs_properties_add_bool(
        group, fill_grad_keys[slot], obs_module_text("FillGradient"));
    obs_property_t *fgc = obs_properties_add_color(
        group, fill_grad_color_keys[slot],
        obs_module_text("GradientColor"));
    obs_property_set_visible(fgc, false);
    obs_property_t *ftype = obs_properties_add_list(
        group, fill_grad_type_keys[slot],
        obs_module_text("GradientType"), OBS_COMBO_TYPE_LIST,
        OBS_COMBO_FORMAT_INT);
    obs_property_list_add_int(ftype, obs_module_text("GradientLinear"),
                  0);
    obs_property_list_add_int(ftype, obs_module_text("GradientRadial"),
                  1);
    obs_property_list_add_int(ftype, obs_module_text("GradientDiamond"),
                  2);
    obs_property_t *finv = obs_properties_add_bool(
        group, fill_grad_invert_keys[slot],
        obs_module_text("GradientInvert"));
    obs_property_t *fdir = obs_properties_add_int_slider(
        group, fill_grad_dir_keys[slot],
        obs_module_text("GradientDirection"), 0, 360, 1);
    obs_property_int_set_suffix(fdir, "°");
    obs_property_set_visible(ftype, false);
    obs_property_set_visible(finv, false);
    obs_property_set_visible(fdir, false);

    obs_property_t *fop = obs_properties_add_int_slider(
        group, opacity_keys[slot], obs_module_text("ShapeOpacity"),
        0, 100, 1);
    obs_property_int_set_suffix(fop, "%");

    obs_property_t *gr_on = obs_properties_add_bool(
        group, grain_on_keys[slot], obs_module_text("GrainOn"));
    obs_property_t *grn = obs_properties_add_int_slider(
        group, grain_keys[slot], obs_module_text("FillGrain"),
        0, 100, 1);
    obs_property_int_set_suffix(grn, "%");
    obs_property_set_visible(grn, false);
    obs_property_t *grs = obs_properties_add_int_slider(
        group, grain_scale_keys[slot],
        obs_module_text("FillGrainSize"), 1, 10, 1);
    obs_property_int_set_suffix(grs, " px");
    obs_property_set_visible(grs, false);
    obs_property_set_modified_callback(gr_on, grain_on_modified);

    obs_property_t *t_on = obs_properties_add_bool(
        group, fill_tex_on_keys[slot],
        obs_module_text("FillTexOn"));
    obs_property_t *tmode = obs_properties_add_list(
        group, fill_tex_mode_keys[slot],
        obs_module_text("FillTexMode"), OBS_COMBO_TYPE_LIST,
        OBS_COMBO_FORMAT_INT);
    obs_property_list_add_int(tmode, obs_module_text("FillTexModeImage"),
                  0);
    obs_property_list_add_int(tmode, obs_module_text("FillTexModeSource"),
                  1);
    obs_property_t *tpath = obs_properties_add_path(
        group, fill_tex_keys[slot], obs_module_text("FillTex"),
        OBS_PATH_FILE, obs_module_text("ImageFilter"), nullptr);
    obs_property_t *tsrc = obs_properties_add_list(
        group, fill_tex_source_keys[slot],
        obs_module_text("FillTexSource"), OBS_COMBO_TYPE_LIST,
        OBS_COMBO_FORMAT_STRING);
    src_enum_ctx enum_ctx{tsrc, self};
    obs_enum_sources(add_source_item, &enum_ctx);
    obs_property_set_visible(tmode, false);
    obs_property_set_visible(tpath, false);
    obs_property_set_visible(tsrc, false);
    obs_properties_add_color(group, stroke_color_keys[slot],
                 obs_module_text("StrokeColor"));

    obs_property_t *sgrad = obs_properties_add_bool(
        group, stroke_grad_keys[slot],
        obs_module_text("StrokeGradient"));
    obs_property_t *sgc = obs_properties_add_color(
        group, stroke_grad_color_keys[slot],
        obs_module_text("GradientColor"));
    obs_property_set_visible(sgc, false);
    obs_property_t *stype = obs_properties_add_list(
        group, stroke_grad_type_keys[slot],
        obs_module_text("GradientType"), OBS_COMBO_TYPE_LIST,
        OBS_COMBO_FORMAT_INT);
    obs_property_list_add_int(stype, obs_module_text("GradientLinear"),
                  0);
    obs_property_list_add_int(stype, obs_module_text("GradientRadial"),
                  1);
    obs_property_list_add_int(stype, obs_module_text("GradientDiamond"),
                  2);
    obs_property_t *sinv = obs_properties_add_bool(
        group, stroke_grad_invert_keys[slot],
        obs_module_text("GradientInvert"));
    obs_property_t *sdir = obs_properties_add_int_slider(
        group, stroke_grad_dir_keys[slot],
        obs_module_text("GradientDirection"), 0, 360, 1);
    obs_property_int_set_suffix(sdir, "°");
    obs_property_set_visible(stype, false);
    obs_property_set_visible(sinv, false);
    obs_property_set_visible(sdir, false);

    obs_property_t *sop = obs_properties_add_int_slider(
        group, stroke_opacity_keys[slot],
        obs_module_text("StrokeOpacity"), 0, 100, 1);
    obs_property_int_set_suffix(sop, "%");

    obs_property_t *stroke = obs_properties_add_int_slider(
        group, stroke_keys[slot],
        obs_module_text("StrokeThickness"), 0, 100, 1);
    obs_property_int_set_suffix(stroke, "%");

    obs_property_t *g_on = obs_properties_add_bool(
        group, glow_on_keys[slot], obs_module_text("GlowOn"));
    obs_property_t *glw = obs_properties_add_int_slider(
        group, glow_keys[slot], obs_module_text("Glow"), 0, 100, 1);
    obs_property_int_set_suffix(glw, "%");
    obs_property_t *glc = obs_properties_add_color(
        group, glow_color_keys[slot],
        obs_module_text("GlowColor"));
    obs_property_set_visible(glw, false);
    obs_property_set_visible(glc, false);

    obs_property_t *s_on = obs_properties_add_bool(
        group, shadow_on_keys[slot], obs_module_text("ShadowOn"));
    obs_property_t *shd = obs_properties_add_int_slider(
        group, shadow_keys[slot], obs_module_text("ShadowOpacity"),
        0, 100, 1);
    obs_property_int_set_suffix(shd, "%");
    obs_property_t *shang = obs_properties_add_int_slider(
        group, shadow_angle_keys[slot],
        obs_module_text("ShadowAngle"), 0, 360, 1);
    obs_property_int_set_suffix(shang, "°");
    obs_property_t *shdist = obs_properties_add_int_slider(
        group, shadow_dist_keys[slot], obs_module_text("ShadowDist"),
        0, 100, 1);
    obs_property_int_set_suffix(shdist, " px");
    obs_property_t *shblt = obs_properties_add_list(
        group, shadow_blur_type_keys[slot],
        obs_module_text("ShadowBlurType"), OBS_COMBO_TYPE_LIST,
        OBS_COMBO_FORMAT_INT);
    obs_property_list_add_int(shblt, obs_module_text("BlurNone"), 0);
    obs_property_list_add_int(shblt, obs_module_text("BlurLineal"), 1);
    obs_property_list_add_int(shblt, obs_module_text("BlurDual"), 2);
    obs_property_list_add_int(shblt, obs_module_text("BlurRadial"), 3);
    obs_property_list_add_int(shblt, obs_module_text("BlurGauss"), 4);
    obs_property_t *shbl = obs_properties_add_int_slider(
        group, shadow_blur_keys[slot],
        obs_module_text("ShadowBlurAmount"), 0, 100, 1);
    obs_property_int_set_suffix(shbl, "%");
    obs_property_t *shcol = obs_properties_add_color(
        group, shadow_color_keys[slot],
        obs_module_text("ShadowColor"));
    obs_property_set_visible(shd, false);
    obs_property_set_visible(shang, false);
    obs_property_set_visible(shdist, false);
    obs_property_set_visible(shblt, false);
    obs_property_set_visible(shcol, false);
    obs_property_set_visible(shbl, false);

    obs_property_t *smooth = obs_properties_add_int_slider(
        group, edge_keys[slot], obs_module_text("EdgeSmoothness"), 0,
        100, 1);
    obs_property_int_set_suffix(smooth, "%");

    obs_property_set_modified_callback(fgrad, fill_grad_modified);
    obs_property_set_modified_callback(sgrad, stroke_grad_modified);
    obs_property_set_modified_callback(ftype,
                       fill_grad_type_modified);
    obs_property_set_modified_callback(stype,
                       stroke_grad_type_modified);
    obs_property_set_modified_callback(g_on, glow_on_modified);
    obs_property_set_modified_callback(s_on, shadow_on_modified);
    obs_property_set_modified_callback(shblt, shadow_blur_modified);
    obs_property_set_modified_callback(t_on, fill_tex_on_modified);
    obs_property_set_modified_callback(tmode, fill_tex_mode_modified);

    char gid[48];
    snprintf(gid, sizeof gid, "group_shape%d_style", slot + 1);
    obs_properties_add_group(props, gid, obs_module_text("GroupStyle"),
                 OBS_GROUP_NORMAL, group);
}

void shape_style_defaults(obs_data_t *data, int slot)
{
    if (slot < 0 || slot > 7)
        return;
    obs_data_set_default_int(data, color_keys[slot], 0xFFFFFFFF);
    obs_data_set_default_bool(data, fill_grad_keys[slot], false);
    obs_data_set_default_int(data, fill_grad_color_keys[slot],
                 0xFF000000);
    obs_data_set_default_int(data, fill_grad_type_keys[slot], 0);
    obs_data_set_default_bool(data, fill_grad_invert_keys[slot],
                  false);
    obs_data_set_default_int(data, fill_grad_dir_keys[slot], 0);
    obs_data_set_default_int(data, opacity_keys[slot], 100);
    obs_data_set_default_bool(data, grain_on_keys[slot], false);
    obs_data_set_default_int(data, grain_keys[slot], 100);
    obs_data_set_default_int(data, grain_scale_keys[slot], 1);
    obs_data_set_default_bool(data, glow_on_keys[slot], false);
    obs_data_set_default_int(data, glow_keys[slot], 50);
    obs_data_set_default_int(data, glow_color_keys[slot],
                 0xFFFFFFFF);
    obs_data_set_default_bool(data, shadow_on_keys[slot], false);
    obs_data_set_default_int(data, shadow_keys[slot], 100);
    obs_data_set_default_int(data, shadow_angle_keys[slot], 45);
    obs_data_set_default_int(data, shadow_dist_keys[slot], 15);
    obs_data_set_default_int(data, shadow_blur_type_keys[slot], 0);
    obs_data_set_default_int(data, shadow_blur_keys[slot], 50);
    obs_data_set_default_int(data, shadow_color_keys[slot],
                 0xFF000000);
    obs_data_set_default_bool(data, fill_tex_on_keys[slot], false);
    obs_data_set_default_int(data, fill_tex_mode_keys[slot], 0);
    obs_data_set_default_string(data, fill_tex_keys[slot], "");
    obs_data_set_default_string(data, fill_tex_source_keys[slot],
                    "");
    obs_data_set_default_int(data, stroke_color_keys[slot], 0xFFFFFFFF);
    obs_data_set_default_bool(data, stroke_grad_keys[slot], false);
    obs_data_set_default_int(data, stroke_grad_color_keys[slot],
                 0xFF000000);
    obs_data_set_default_int(data, stroke_grad_type_keys[slot], 0);
    obs_data_set_default_bool(data, stroke_grad_invert_keys[slot],
                  false);
    obs_data_set_default_int(data, stroke_grad_dir_keys[slot], 0);
    obs_data_set_default_int(data, stroke_opacity_keys[slot], 100);
    obs_data_set_default_int(data, stroke_keys[slot], 0);
    obs_data_set_default_int(data, edge_keys[slot], 0);
}

void shape_style_update(obs_data_t *data, int slot, Shapes &out)
{
    if (slot < 0 || slot > 7)
        return;
    out.color[slot] = (uint32_t)obs_data_get_int(data, color_keys[slot]);
    out.fill_grad[slot] =
        obs_data_get_bool(data, fill_grad_keys[slot]);
    out.fill_grad_color[slot] = (uint32_t)obs_data_get_int(
        data, fill_grad_color_keys[slot]);
    out.fill_grad_type[slot] =
        (int)obs_data_get_int(data, fill_grad_type_keys[slot]);
    out.fill_grad_invert[slot] =
        obs_data_get_bool(data, fill_grad_invert_keys[slot]);
    out.fill_grad_dir[slot] =
        (int)obs_data_get_int(data, fill_grad_dir_keys[slot]);
    out.opacity[slot] =
        (int)obs_data_get_int(data, opacity_keys[slot]);
    out.grain[slot] =
        obs_data_get_bool(data, grain_on_keys[slot])
            ? (int)obs_data_get_int(data, grain_keys[slot])
            : 0;
    out.grain_scale[slot] =
        (int)obs_data_get_int(data, grain_scale_keys[slot]);
    out.glow_on[slot] =
        obs_data_get_bool(data, glow_on_keys[slot]);
    out.glow[slot] =
        (int)obs_data_get_int(data, glow_keys[slot]);
    out.glow_color[slot] = (uint32_t)obs_data_get_int(
        data, glow_color_keys[slot]);
    out.shadow_on[slot] =
        obs_data_get_bool(data, shadow_on_keys[slot]);
    out.shadow[slot] =
        (int)obs_data_get_int(data, shadow_keys[slot]);
    out.shadow_angle[slot] =
        (int)obs_data_get_int(data, shadow_angle_keys[slot]);
    out.shadow_dist[slot] =
        (int)obs_data_get_int(data, shadow_dist_keys[slot]);
    out.shadow_blur_type[slot] =
        (int)obs_data_get_int(data, shadow_blur_type_keys[slot]);
    out.shadow_blur[slot] =
        (int)obs_data_get_int(data, shadow_blur_keys[slot]);
    out.shadow_color[slot] = (uint32_t)obs_data_get_int(
        data, shadow_color_keys[slot]);
    out.fill_tex_on[slot] =
        obs_data_get_bool(data, fill_tex_on_keys[slot]);
    out.fill_tex_mode[slot] =
        (int)obs_data_get_int(data, fill_tex_mode_keys[slot]);
    const char *ftex_path =
        obs_data_get_string(data, fill_tex_keys[slot]);
    out.fill_tex_path[slot] = ftex_path ? ftex_path : "";
    const char *ftex_src =
        obs_data_get_string(data, fill_tex_source_keys[slot]);
    out.fill_tex_source[slot] = ftex_src ? ftex_src : "";
    out.stroke_color[slot] = (uint32_t)obs_data_get_int(
        data, stroke_color_keys[slot]);
    out.stroke_grad[slot] =
        obs_data_get_bool(data, stroke_grad_keys[slot]);
    out.stroke_grad_color[slot] = (uint32_t)obs_data_get_int(
        data, stroke_grad_color_keys[slot]);
    out.stroke_grad_type[slot] =
        (int)obs_data_get_int(data, stroke_grad_type_keys[slot]);
    out.stroke_grad_invert[slot] =
        obs_data_get_bool(data, stroke_grad_invert_keys[slot]);
    out.stroke_grad_dir[slot] =
        (int)obs_data_get_int(data, stroke_grad_dir_keys[slot]);
    out.stroke_opacity[slot] = (int)obs_data_get_int(
        data, stroke_opacity_keys[slot]);
    out.stroke[slot] = (int)obs_data_get_int(data, stroke_keys[slot]);
    out.edge_smooth[slot] =
        (int)obs_data_get_int(data, edge_keys[slot]);
}

void shape_style_migrate(obs_data_t *data, int slot, int type)
{
    if (slot < 0 || slot > 7)
        return;
    if (!obs_data_has_user_value(data, stroke_keys[slot]))
        return;
    if (obs_data_has_user_value(data, stroke_color_keys[slot]))
        return;

    const int old_stroke =
        (int)obs_data_get_int(data, stroke_keys[slot]);
    const long long col = obs_data_get_int(data, color_keys[slot]);
    const int op = (int)obs_data_get_int(data, opacity_keys[slot]);
    obs_data_set_int(data, stroke_color_keys[slot], col);
    obs_data_set_int(data, stroke_opacity_keys[slot], op);

    if (old_stroke >= 100 || type >= SHAPE_LINES_H)
        obs_data_set_int(data, stroke_keys[slot], 0);
    else
        obs_data_set_int(data, opacity_keys[slot], 0);
}

#include <util/platform.h>

#include <graphics/vec4.h>

#include "textures.hpp"

void textures_update(const Shapes &shapes, TextureLayer &out,
             obs_source_t *self)
{
    for (int i = 0; i < Shapes::kMax; i++) {
        const bool active = i < shapes.count;
        const bool is_img =
            active && shapes.types[i] == SHAPE_CUSTOM_IMAGE;
        const bool is_src =
            active && shapes.types[i] == SHAPE_OBS_SOURCE;

        const std::string &new_path = shapes.image_path[i];
        const bool img_reload = new_path != out.path[i] ||
                    (is_img && !out.img_loaded[i] &&
                     !new_path.empty());

        if (out.img_loaded[i] && (img_reload || !is_img)) {
            obs_enter_graphics();
            gs_image_file_ex_free(&out.img[i]);
            obs_leave_graphics();
            out.img_loaded[i] = false;
        }
        out.path[i] = new_path;

        if (is_img && !out.img_loaded[i] && !out.path[i].empty()) {
            gs_image_file_ex_init(&out.img[i], out.path[i].c_str(),
                          GS_IMAGE_ALPHA_STRAIGHT);
            if (out.img[i].loaded) {
                obs_enter_graphics();
                gs_image_file_ex_init_texture(&out.img[i]);
                obs_leave_graphics();
                out.img_loaded[i] = out.img[i].texture != nullptr;
            }
            if (!out.img_loaded[i]) {
                gs_image_file_ex_free(&out.img[i]);
                out.img_tick[i] = 0;
            }
        }

        const bool ft_on = shapes.fill_tex_on[i];
        const bool ft_img =
            ft_on && active && shapes.fill_tex_mode[i] == 0;
        const bool ft_src =
            ft_on && active && shapes.fill_tex_mode[i] == 1;

        const std::string &new_fpath = shapes.fill_tex_path[i];
        const bool f_reload = new_fpath != out.fpath[i] ||
                    (ft_img && !out.fimg_loaded[i] &&
                     !new_fpath.empty());

        if (out.fimg_loaded[i] && (f_reload || !ft_img)) {
            obs_enter_graphics();
            gs_image_file_ex_free(&out.fimg[i]);
            obs_leave_graphics();
            out.fimg_loaded[i] = false;
        }
        out.fpath[i] = new_fpath;

        if (ft_img && !out.fimg_loaded[i] && !out.fpath[i].empty()) {
            gs_image_file_ex_init(&out.fimg[i], out.fpath[i].c_str(),
                          GS_IMAGE_ALPHA_STRAIGHT);
            if (out.fimg[i].loaded) {
                obs_enter_graphics();
                gs_image_file_ex_init_texture(&out.fimg[i]);
                obs_leave_graphics();
                out.fimg_loaded[i] = out.fimg[i].texture != nullptr;
            }
            if (!out.fimg_loaded[i]) {
                gs_image_file_ex_free(&out.fimg[i]);
                out.fimg_tick[i] = 0;
            }
        }

        const std::string &new_fsname = shapes.fill_tex_source[i];
        const bool fs_reload = new_fsname != out.fsource_name[i] ||
                    (ft_src && !out.fobs_src[i] &&
                     !new_fsname.empty());

        if (out.fobs_src[i] && (fs_reload || !ft_src)) {
            if (out.fsrc_active[i]) {
                obs_source_dec_active(out.fobs_src[i]);
                out.fsrc_active[i] = false;
            }
            obs_source_release(out.fobs_src[i]);
            out.fobs_src[i] = nullptr;
        }
        out.fsource_name[i] = new_fsname;

        if (ft_src && !out.fobs_src[i] &&
            !out.fsource_name[i].empty()) {
            obs_source_t *src =
                obs_get_source_by_name(out.fsource_name[i].c_str());
            if (src && src == self) {
                obs_source_release(src);
                src = nullptr;
            }
            if (src) {
                out.fobs_src[i] = src;
                obs_source_inc_active(src);
                out.fsrc_active[i] = true;
            }
        }

        const std::string &new_name = shapes.source_name[i];
        const bool src_reload = new_name != out.source_name[i] ||
                    (is_src && !out.obs_src[i] &&
                     !new_name.empty());

        if (out.obs_src[i] && (src_reload || !is_src)) {
            if (out.src_active[i]) {
                obs_source_dec_active(out.obs_src[i]);
                out.src_active[i] = false;
            }
            obs_source_release(out.obs_src[i]);
            out.obs_src[i] = nullptr;
        }
        out.source_name[i] = new_name;

        if (is_src && !out.obs_src[i] && !out.source_name[i].empty()) {
            obs_source_t *src =
                obs_get_source_by_name(out.source_name[i].c_str());
            if (src && src == self) {
                obs_source_release(src);
                src = nullptr;
            }
            if (src) {
                out.obs_src[i] = src;
                obs_source_inc_active(src);
                out.src_active[i] = true;
            }
        }
    }
}

void textures_render(TextureLayer &layer, SlotTextures &out)
{
    out = SlotTextures{};

    for (int i = 0; i < Shapes::kMax; i++) {
        if (layer.img_loaded[i] && layer.img[i].texture) {
            if (layer.img[i].is_animated_gif) {
                const uint64_t now = os_gettime_ns();
                uint64_t delta = 0;
                if (layer.img_tick[i] != 0)
                    delta = now - layer.img_tick[i];
                layer.img_tick[i] = now;
                gs_image_file_ex_tick(&layer.img[i], delta);
                obs_enter_graphics();
                gs_image_file_ex_update_texture(&layer.img[i]);
                obs_leave_graphics();
            }
            out.tex[i] = layer.img[i].texture;
            out.cx[i] = layer.img[i].cx;
            out.cy[i] = layer.img[i].cy;
        } else if (layer.obs_src[i]) {
            const uint32_t cx = obs_source_get_width(layer.obs_src[i]);
            const uint32_t cy = obs_source_get_height(layer.obs_src[i]);
            if (cx > 0 && cy > 0) {
                if (!layer.texrender[i])
                    layer.texrender[i] =
                        gs_texrender_create(GS_RGBA, GS_ZS_NONE);
                gs_texrender_reset(layer.texrender[i]);
                if (gs_texrender_begin(layer.texrender[i], cx, cy)) {
                    struct vec4 clear;
                    vec4_zero(&clear);
                    gs_clear(GS_CLEAR_COLOR, &clear, 1.0f, 0);
                    gs_ortho(0.0f, (float)cx, 0.0f, (float)cy,
                         -100.0f, 100.0f);
                    gs_blend_state_push();
                    gs_blend_function(GS_BLEND_ONE, GS_BLEND_ZERO);
                    obs_source_video_render(layer.obs_src[i]);
                    gs_blend_state_pop();
                    gs_texrender_end(layer.texrender[i]);
                    out.tex[i] =
                        gs_texrender_get_texture(layer.texrender[i]);
                    out.cx[i] = cx;
                    out.cy[i] = cy;
                }
            }
        }

        if (layer.fimg_loaded[i] && layer.fimg[i].texture) {
            if (layer.fimg[i].is_animated_gif) {
                const uint64_t now = os_gettime_ns();
                uint64_t delta = 0;
                if (layer.fimg_tick[i] != 0)
                    delta = now - layer.fimg_tick[i];
                layer.fimg_tick[i] = now;
                gs_image_file_ex_tick(&layer.fimg[i], delta);
                obs_enter_graphics();
                gs_image_file_ex_update_texture(&layer.fimg[i]);
                obs_leave_graphics();
            }
            out.ftex[i] = layer.fimg[i].texture;
            out.fcx[i] = layer.fimg[i].cx;
            out.fcy[i] = layer.fimg[i].cy;
        } else if (layer.fobs_src[i]) {
            const uint32_t cx = obs_source_get_width(layer.fobs_src[i]);
            const uint32_t cy = obs_source_get_height(layer.fobs_src[i]);
            if (cx > 0 && cy > 0) {
                if (!layer.ftexrender[i])
                    layer.ftexrender[i] =
                        gs_texrender_create(GS_RGBA, GS_ZS_NONE);
                gs_texrender_reset(layer.ftexrender[i]);
                if (gs_texrender_begin(layer.ftexrender[i], cx, cy)) {
                    struct vec4 clear;
                    vec4_zero(&clear);
                    gs_clear(GS_CLEAR_COLOR, &clear, 1.0f, 0);
                    gs_ortho(0.0f, (float)cx, 0.0f, (float)cy,
                         -100.0f, 100.0f);
                    gs_blend_state_push();
                    gs_blend_function(GS_BLEND_ONE, GS_BLEND_ZERO);
                    obs_source_video_render(layer.fobs_src[i]);
                    gs_blend_state_pop();
                    gs_texrender_end(layer.ftexrender[i]);
                    out.ftex[i] =
                        gs_texrender_get_texture(layer.ftexrender[i]);
                    out.fcx[i] = cx;
                    out.fcy[i] = cy;
                }
            }
        }
    }
}

void textures_free(TextureLayer &layer)
{
    obs_enter_graphics();
    for (int i = 0; i < Shapes::kMax; i++) {
        if (layer.img_loaded[i])
            gs_image_file_ex_free(&layer.img[i]);
        if (layer.texrender[i])
            gs_texrender_destroy(layer.texrender[i]);
        layer.img_loaded[i] = false;
        layer.texrender[i] = nullptr;
        layer.img_tick[i] = 0;

        if (layer.fimg_loaded[i])
            gs_image_file_ex_free(&layer.fimg[i]);
        layer.fimg_loaded[i] = false;
        layer.fimg_tick[i] = 0;
        if (layer.ftexrender[i])
            gs_texrender_destroy(layer.ftexrender[i]);
        layer.ftexrender[i] = nullptr;
        if (layer.fobs_src[i]) {
            if (layer.fsrc_active[i]) {
                obs_source_dec_active(layer.fobs_src[i]);
                layer.fsrc_active[i] = false;
            }
            obs_source_release(layer.fobs_src[i]);
            layer.fobs_src[i] = nullptr;
        }

        if (layer.obs_src[i]) {
            if (layer.src_active[i]) {
                obs_source_dec_active(layer.obs_src[i]);
                layer.src_active[i] = false;
            }
            obs_source_release(layer.obs_src[i]);
            layer.obs_src[i] = nullptr;
        }
    }
    obs_leave_graphics();
}

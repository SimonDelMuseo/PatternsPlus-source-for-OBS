#pragma once

#include <obs-module.h>
#include <graphics/graphics.h>
#include <graphics/image-file.h>

#include <string>

#include "shapes.hpp"

struct SlotTextures {
    gs_texture_t *tex[Shapes::kMax] = {};
    uint32_t cx[Shapes::kMax] = {};
    uint32_t cy[Shapes::kMax] = {};
    gs_texture_t *ftex[Shapes::kMax] = {};
    uint32_t fcx[Shapes::kMax] = {};
    uint32_t fcy[Shapes::kMax] = {};
};

struct TextureLayer {
    std::string path[Shapes::kMax];
    std::string source_name[Shapes::kMax];
    gs_image_file_ex_t img[Shapes::kMax]{};
    bool img_loaded[Shapes::kMax] = {};
    uint64_t img_tick[Shapes::kMax] = {};
    obs_source_t *obs_src[Shapes::kMax] = {};
    bool src_active[Shapes::kMax] = {};
    gs_texrender_t *texrender[Shapes::kMax] = {};
    std::string fpath[Shapes::kMax];
    gs_image_file_ex_t fimg[Shapes::kMax]{};
    bool fimg_loaded[Shapes::kMax] = {};
    uint64_t fimg_tick[Shapes::kMax] = {};
    std::string fsource_name[Shapes::kMax];
    obs_source_t *fobs_src[Shapes::kMax] = {};
    bool fsrc_active[Shapes::kMax] = {};
    gs_texrender_t *ftexrender[Shapes::kMax] = {};
};

void textures_update(const Shapes &shapes, TextureLayer &out,
             obs_source_t *self);
void textures_render(TextureLayer &layer, SlotTextures &out);
void textures_free(TextureLayer &layer);

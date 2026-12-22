#pragma once

#include <obs-module.h>

#include <string>

enum ShapeType {
    SHAPE_DOT = 0,
    SHAPE_SQUARE,
    SHAPE_DIAMOND,
    SHAPE_PLUS,
    SHAPE_POLYGON,
    SHAPE_STAR,
    SHAPE_LINES_H,
    SHAPE_LINES_V,
    SHAPE_CUSTOM_IMAGE,
    SHAPE_OBS_SOURCE,
};

enum DispMode {
    DISP_NONE = 0,
    DISP_ORBIT,
    DISP_WAVE,
    DISP_RANDOM,
    DISP_FALL,
};

struct Shapes {
    static constexpr int kMax = 8;
    int count = 1;
    int types[kMax] = {SHAPE_DOT, SHAPE_DOT, SHAPE_DOT,
               SHAPE_DOT, SHAPE_DOT, SHAPE_DOT,
               SHAPE_DOT, SHAPE_DOT};
    int stroke[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};

    uint32_t stroke_color[kMax] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                   0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                   0xFFFFFFFF, 0xFFFFFFFF};
    int stroke_opacity[kMax] = {100, 100, 100, 100, 100, 100, 100, 100};
    bool fill_grad[kMax] = {false, false, false, false,
                   false, false, false, false};
    uint32_t fill_grad_color[kMax] = {0xFF000000, 0xFF000000, 0xFF000000,
                      0xFF000000, 0xFF000000, 0xFF000000,
                      0xFF000000, 0xFF000000};
    bool stroke_grad[kMax] = {false, false, false, false,
                  false, false, false, false};
    int fill_grad_type[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    bool fill_grad_invert[kMax] = {false, false, false, false,
                     false, false, false, false};
    int fill_grad_dir[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int stroke_grad_type[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    bool stroke_grad_invert[kMax] = {false, false, false, false,
                      false, false, false, false};
    int stroke_grad_dir[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    uint32_t stroke_grad_color[kMax] = {0xFF000000, 0xFF000000, 0xFF000000,
                       0xFF000000, 0xFF000000, 0xFF000000,
                       0xFF000000, 0xFF000000};
    int grain[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int grain_scale[kMax] = {1, 1, 1, 1, 1, 1, 1, 1};

    bool glow_on[kMax] = {false, false, false, false,
                  false, false, false, false};
    int glow[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    uint32_t glow_color[kMax] = {0xFFFFFFFF, 0xFFFFFFFF,
                    0xFFFFFFFF, 0xFFFFFFFF,
                    0xFFFFFFFF, 0xFFFFFFFF,
                    0xFFFFFFFF, 0xFFFFFFFF};
    bool shadow_on[kMax] = {false, false, false, false,
                   false, false, false, false};
    int shadow[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int shadow_angle[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int shadow_dist[kMax] = {8, 8, 8, 8, 8, 8, 8, 8};
    int shadow_blur_type[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int shadow_blur[kMax] = {50, 50, 50, 50, 50, 50, 50, 50};
    uint32_t shadow_color[kMax] = {0xFF000000, 0xFF000000,
                   0xFF000000, 0xFF000000,
                   0xFF000000, 0xFF000000,
                   0xFF000000, 0xFF000000};
    bool fill_tex_on[kMax] = {false, false, false, false,
                  false, false, false, false};
    int fill_tex_mode[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    std::string fill_tex_path[kMax];
    std::string fill_tex_source[kMax];
    int opacity[kMax] = {100, 100, 100, 100, 100, 100, 100, 100};

    uint32_t color[kMax] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                0xFFFFFFFF, 0xFFFFFFFF};
    int edge_smooth[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int size[kMax] = {50, 50, 50, 50, 50, 50, 50, 50};
    int rotation[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    double auto_speed[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int pulse[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    double pulse_speed[kMax] = {1, 1, 1, 1, 1, 1, 1, 1};
    int disp_mode[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int disp_amt[kMax] = {25, 25, 25, 25, 25, 25, 25, 25};
    double disp_freq[kMax] = {0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5};
    int polygon_sides[kMax] = {6, 6, 6, 6, 6, 6, 6, 6};
    std::string image_path[kMax];
    std::string source_name[kMax];
    int vis_mode[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int vis_amount[kMax] = {30, 30, 30, 30, 30, 30, 30, 30};
    double vis_speed[kMax] = {1, 1, 1, 1, 1, 1, 1, 1};
    int twinkle[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    double twinkle_speed[kMax] = {1, 1, 1, 1, 1, 1, 1, 1};
    int size_var[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int rotation_var[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
    int hue_var[kMax] = {0, 0, 0, 0, 0, 0, 0, 0};
};

void shapes_properties(obs_properties_t *props, obs_source_t *self);

obs_source_t *props_source(obs_properties_t *props);
void shapes_defaults(obs_data_t *data);
void shapes_update(obs_data_t *data, Shapes &out);

void shapes_migrate(obs_data_t *data);

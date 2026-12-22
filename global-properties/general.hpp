#pragma once

#include <obs-module.h>

enum GridType {
    GRID_SQUARE = 0,
    GRID_STAGGERED,
    GRID_HEX,
    GRID_DIAMOND,
    GRID_POLAR,
    GRID_RANDOM,
};

enum MirrorAxis {
    MIRROR_NONE = 0,
    MIRROR_H,
    MIRROR_V,
    MIRROR_BOTH,
};

struct General {
    int grid_type = GRID_SQUARE;
    int density = 16;
    int mirror_axis = 0;
    int mirror_count = 1;
    int mix = 0;
    int opacity = 100;
    int vignette = 0;
};

void general_properties(obs_properties_t *props);
void general_defaults(obs_data_t *data);
void general_update(obs_data_t *data, General &out);

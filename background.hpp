#pragma once

#include <obs-module.h>

struct Background {
    bool paint = false;
    uint32_t color = 0xFF202020;
    int opacity = 100;
};

void background_properties(obs_properties_t *props);
void background_defaults(obs_data_t *data);
void background_update(obs_data_t *data, Background &out);

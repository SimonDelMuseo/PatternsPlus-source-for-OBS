#pragma once

#include <obs-module.h>

#include "shapes.hpp"

void shape_variation_properties(obs_properties_t *props, int slot);
void shape_variation_defaults(obs_data_t *data, int slot);
void shape_variation_update(obs_data_t *data, int slot, Shapes &out);

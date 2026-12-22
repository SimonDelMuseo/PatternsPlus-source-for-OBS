#pragma once

#include <obs-module.h>

#include "shapes.hpp"

void shape_style_properties(obs_properties_t *props, int slot,
                obs_source_t *self);
void shape_style_defaults(obs_data_t *data, int slot);
void shape_style_update(obs_data_t *data, int slot, Shapes &out);

void shape_style_migrate(obs_data_t *data, int slot, int type);

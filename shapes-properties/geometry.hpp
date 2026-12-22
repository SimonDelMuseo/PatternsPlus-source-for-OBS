#pragma once

#include <obs-module.h>

#include "shapes.hpp"

void shape_geometry_properties(obs_properties_t *props, int slot);
void shape_geometry_defaults(obs_data_t *data, int slot);
void shape_geometry_update(obs_data_t *data, int slot, Shapes &out);

void shape_geometry_set_visible(obs_properties_t *props, int slot,
                    bool visible);

#pragma once

#include <obs-module.h>

#include "shapes.hpp"

void shape_motion_properties(obs_properties_t *props, int slot);
void shape_motion_defaults(obs_data_t *data, int slot);
void shape_motion_update(obs_data_t *data, int slot, Shapes &out);

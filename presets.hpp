#pragma once

#include <obs-module.h>

#define PRESET_KEY "preset"

void presets_defaults(obs_data_t *data);

void presets_properties(obs_properties_t *props, obs_source_t *source);

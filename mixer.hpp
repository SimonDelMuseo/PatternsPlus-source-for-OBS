#pragma once

#include <obs-module.h>

#include "global-properties/general.hpp"
#include "global-properties/motion.hpp"

void mixer_properties(obs_properties_t *props);
void mixer_defaults(obs_data_t *data);
void mixer_update(obs_data_t *data, General &general,
              Motion &motion);

static inline bool mix_active(int shape_count)
{
    return shape_count >= 2;
}

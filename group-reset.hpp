#pragma once

#include <obs-module.h>

#include <string>

bool reset_group_cb(obs_properties_t *props, obs_property_t *property,
            void *data);

std::string group_reset_label(const char *group_label_key);

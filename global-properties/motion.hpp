#pragma once

#include <obs-module.h>

#include <string>

enum MoveType {
    MOVE_LINEAR = 0,
    MOVE_TRIANGLE,
    MOVE_BOUNCE,
    MOVE_EASE,
    MOVE_ORBIT,
    MOVE_RANDOM,
};

struct Motion {
    double speed = 0.0;
    int angle = 0;
    int type = MOVE_LINEAR;
    double freq = 0.25;
    double drift = 0.0;
    double drift_speed = 1.0;

    bool parallax = false;
    int px_speed = 50;
    int px_scale = 60;
    int px_opacity = 50;

    bool audio_move = false;
    std::string audio_source;
    int audio_intensity = 100;
};

void motion_properties(obs_properties_t *props);
void motion_defaults(obs_data_t *data);
void motion_update(obs_data_t *data, Motion &out);

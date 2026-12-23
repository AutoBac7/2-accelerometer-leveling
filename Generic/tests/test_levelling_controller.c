#include <assert.h>
#include <float.h>
#include <math.h>
#include <stdio.h>

#include "../levelling_controller.h"
#include "../levelling_math.h"

static LevellingAxisConfig default_config(void) {
    LevellingAxisConfig config;
    config.proportional_gain = 0.5f;
    config.integral_gain = 0.1f;
    config.direction = 1.0f;
    config.deadband = 0.5f;
    config.max_step = 1.5f;
    config.max_acceleration = 0.2f;
    config.minimum_position = 0.0f;
    config.maximum_position = 270.0f;
    config.centre_position = 135.0f;
    return config;
}

int main(void) {
    LevellingState state;
    LevellingAxisConfig config = default_config();
    float sensor = 10.0f;
    float desired = 0.0f;
    float output = 0.0f;

    levelling_init(&state, &config, 1u);
    assert(fabsf(state.axes[0].position - 135.0f) < 0.001f);

    levelling_update(&state, &config, &sensor, &desired, &output, 1u, 1u, 1u);
    assert(output < 135.0f);

    levelling_update(&state, &config, &sensor, &desired, &output, 1u, 0u, 1u);
    assert(fabsf(output - state.axes[0].position) < 0.001f);

    LevellingVector3 tilt = levelling_roll_pitch_tilt(
        (LevellingVector3){0.0f, 0.0f, 1.0f});
    assert(fabsf(tilt.x) < 0.001f);
    assert(fabsf(tilt.y) < 0.001f);
    assert(fabsf(levelling_signed_angle_difference(170.0f, -170.0f) - 20.0f) < 0.001f);
    assert(isinf(levelling_normalize_angle(INFINITY)));
    assert(isfinite(levelling_normalize_angle(FLT_MAX)));
    assert(isfinite(levelling_normalize_angle(-FLT_MAX)));
    assert(fabsf(levelling_normalize_angle(FLT_MAX)) <= 180.0f);
    assert(fabsf(levelling_normalize_angle(-FLT_MAX)) <= 180.0f);

    LevellingState invalid_state;
    LevellingAxisConfig invalid_config = default_config();
    float invalid_sensor = INFINITY;
    float invalid_output = 0.0f;
    levelling_init(&invalid_state, &invalid_config, 1u);
    assert(levelling_update(&invalid_state, &invalid_config, &invalid_sensor,
                            &desired, &invalid_output, 1u, 1u, 1u) == 0u);

    puts("levelling controller tests passed");
    return 0;
}

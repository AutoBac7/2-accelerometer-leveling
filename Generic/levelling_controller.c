#include "levelling_controller.h"

#include <math.h>

#define LEVELING_FINITE(value) (isfinite(value))

float levelling_clamp(float value, float minimum, float maximum) {
    if (maximum < minimum) {
        float temporary = minimum;
        minimum = maximum;
        maximum = temporary;
    }
    if (!LEVELING_FINITE(value)) {
        if (LEVELING_FINITE(minimum)) return minimum;
        if (LEVELING_FINITE(maximum)) return maximum;
        return 0.0f;
    }
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}

void levelling_init(LevellingState *state,
                    const LevellingAxisConfig *configs,
                    uint8_t axis_count) {
    if (state == 0) return;
    if (axis_count > LEVELING_MAX_AXES) axis_count = LEVELING_MAX_AXES;

    state->axis_count = axis_count;
    for (uint8_t i = 0u; i < axis_count; ++i) {
        float centre = configs ? configs[i].centre_position : 0.0f;
        state->axes[i].integral_trim = 0.0f;
        state->axes[i].last_step = 0.0f;
        state->axes[i].position = LEVELING_FINITE(centre) ? centre : 0.0f;
    }
}

uint8_t levelling_update(LevellingState *state,
                         const LevellingAxisConfig *configs,
                         const float *sensor_values,
                         const float *desired_values,
                         float *output_positions,
                         uint8_t axis_count,
                         uint8_t sensors_valid,
                         uint8_t sensors_agree) {
    if (state == 0 || configs == 0 || sensor_values == 0 ||
        desired_values == 0 || output_positions == 0) {
        return 0;
    }
    if (axis_count > LEVELING_MAX_AXES) axis_count = LEVELING_MAX_AXES;
    uint8_t measurements_valid = 1u;

    for (uint8_t i = 0u; i < axis_count; ++i) {
        LevellingAxisConfig config = configs[i];
        LevellingAxisState *axis = &state->axes[i];

        if (!LEVELING_FINITE(config.proportional_gain) ||
            !LEVELING_FINITE(config.integral_gain) ||
            !LEVELING_FINITE(config.direction) ||
            !LEVELING_FINITE(config.deadband) ||
            !LEVELING_FINITE(config.max_step) ||
            !LEVELING_FINITE(config.max_acceleration) ||
            !LEVELING_FINITE(config.minimum_position) ||
            !LEVELING_FINITE(config.maximum_position) ||
            !LEVELING_FINITE(config.centre_position) ||
            config.deadband < 0.0f ||
            config.max_step < 0.0f ||
            config.max_acceleration < 0.0f ||
            config.maximum_position < config.minimum_position) {
            measurements_valid = 0u;
            axis->last_step = 0.0f;
            output_positions[i] = axis->position;
            continue;
        }
        if (config.direction == 0.0f) config.direction = 1.0f;
        axis->position = levelling_clamp(
            axis->position, config.minimum_position, config.maximum_position);

        float error = sensor_values[i] - desired_values[i];
        if (!LEVELING_FINITE(error)) {
            measurements_valid = 0u;
            axis->last_step = 0.0f;
            output_positions[i] = axis->position;
            continue;
        }
        if (fabsf(error) < config.deadband) error = 0.0f;

        if (!sensors_valid || !sensors_agree) {
            axis->last_step = 0.0f;
            output_positions[i] = axis->position;
            continue;
        }

        float integral_limit =
            fabsf(config.centre_position - config.minimum_position) >
                    fabsf(config.maximum_position - config.centre_position)
                ? fabsf(config.centre_position - config.minimum_position)
                : fabsf(config.maximum_position - config.centre_position);

        float new_trim = axis->integral_trim + config.integral_gain * error;
        if (!LEVELING_FINITE(new_trim)) {
            measurements_valid = 0u;
            axis->last_step = 0.0f;
            output_positions[i] = levelling_clamp(
                axis->position, config.minimum_position, config.maximum_position);
            axis->position = output_positions[i];
            continue;
        }
        new_trim = levelling_clamp(new_trim, -integral_limit, integral_limit);

        float target = config.centre_position -
                       config.direction *
                           (config.proportional_gain * error + new_trim);
        if (!LEVELING_FINITE(target)) {
            measurements_valid = 0u;
            axis->last_step = 0.0f;
            output_positions[i] = levelling_clamp(
                axis->position, config.minimum_position, config.maximum_position);
            axis->position = output_positions[i];
            continue;
        }
        float step = target - axis->position;
        if (!LEVELING_FINITE(step)) {
            measurements_valid = 0u;
            axis->last_step = 0.0f;
            output_positions[i] = levelling_clamp(
                axis->position, config.minimum_position, config.maximum_position);
            axis->position = output_positions[i];
            continue;
        }
        uint8_t limited = 0u;

        if (step > config.max_step) {
            step = config.max_step;
            limited = 1u;
        } else if (step < -config.max_step) {
            step = -config.max_step;
            limited = 1u;
        }

        if (step > axis->last_step + config.max_acceleration) {
            step = axis->last_step + config.max_acceleration;
            limited = 1u;
        } else if (step < axis->last_step - config.max_acceleration) {
            step = axis->last_step - config.max_acceleration;
            limited = 1u;
        }

        axis->last_step = step;
        if (!limited) axis->integral_trim = new_trim;
        axis->position = levelling_clamp(
            axis->position + step,
            config.minimum_position,
            config.maximum_position);
        output_positions[i] = axis->position;
    }

    state->axis_count = axis_count;
    return measurements_valid && sensors_valid && sensors_agree;
}

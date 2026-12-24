#ifndef LEVELLING_CONTROLLER_H
#define LEVELLING_CONTROLLER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define LEVELING_MAX_AXES 8u

/*
 * Hardware-independent PI controller for a leveling system.
 * Position and error units are caller-defined (degrees, radians, millimeters,
 * or any other unit), as long as all values for one axis use the same unit.
 */
typedef struct {
    float proportional_gain;
    float integral_gain;
    float direction;
    float deadband;
    float max_step;
    float max_acceleration;
    float minimum_position;
    float maximum_position;
    float centre_position;
} LevellingAxisConfig;

typedef struct {
    float integral_trim;
    float last_step;
    float position;
} LevellingAxisState;

typedef struct {
    LevellingAxisState axes[LEVELING_MAX_AXES];
    uint8_t axis_count;
} LevellingState;

void levelling_init(LevellingState *state,
                    const LevellingAxisConfig *configs,
                    uint8_t axis_count);

/*
 * Update all axes. The sensor_values and desired_values arrays contain one
 * value per axis. Returns 1 when all measurements and sensor-health flags are
 * valid; returns 0 if a measurement, configuration, or health flag is invalid.
 * An invalid measurement/configuration holds only its affected axis, while
 * invalid sensor-health flags hold every axis.
 *
 * integral_gain is applied once per call. Call this function at a fixed rate
 * and scale integral_gain by that rate if time-based integration is required.
 */
uint8_t levelling_update(LevellingState *state,
                         const LevellingAxisConfig *configs,
                         const float *sensor_values,
                         const float *desired_values,
                         float *output_positions,
                         uint8_t axis_count,
                         uint8_t sensors_valid,
                         uint8_t sensors_agree);

float levelling_clamp(float value, float minimum, float maximum);

#ifdef __cplusplus
}
#endif

#endif

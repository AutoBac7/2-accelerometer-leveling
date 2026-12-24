#ifndef ACCELEROMETER_SMOOTHER_H
#define ACCELEROMETER_SMOOTHER_H

#include <stdint.h>

#define ACCELEROMETER_SMOOTHING_SAMPLES 2u

typedef struct {
    int16_t samples[ACCELEROMETER_SMOOTHING_SAMPLES][3];
    int32_t sums[3];
    uint8_t next;
    uint8_t count;
} AccelerometerSmoother;

static inline void accelerometerSmootherReset(AccelerometerSmoother *smoother) {
    for (uint8_t axis = 0u; axis < 3u; ++axis) {
        smoother->sums[axis] = 0;
        for (uint8_t sample = 0u; sample < ACCELEROMETER_SMOOTHING_SAMPLES; ++sample) {
            smoother->samples[sample][axis] = 0;
        }
    }
    smoother->next = 0u;
    smoother->count = 0u;
}

static inline void accelerometerSmootherUpdate(AccelerometerSmoother *smoother,
                                                int16_t x,
                                                int16_t y,
                                                int16_t z,
                                                int16_t *smoothX,
                                                int16_t *smoothY,
                                                int16_t *smoothZ) {
    const int16_t sample[3] = {x, y, z};
    int16_t *smoothed[3] = {smoothX, smoothY, smoothZ};

    for (uint8_t axis = 0u; axis < 3u; ++axis) {
        if (smoother->count == ACCELEROMETER_SMOOTHING_SAMPLES) {
            smoother->sums[axis] -= smoother->samples[smoother->next][axis];
        }
        smoother->samples[smoother->next][axis] = sample[axis];
        smoother->sums[axis] += sample[axis];
        uint8_t sampleCount = smoother->count < ACCELEROMETER_SMOOTHING_SAMPLES
                                  ? smoother->count + 1u
                                  : smoother->count;
        *smoothed[axis] = (int16_t)(smoother->sums[axis] / sampleCount);
    }

    if (smoother->count < ACCELEROMETER_SMOOTHING_SAMPLES) {
        smoother->count++;
    }
    smoother->next++;
    if (smoother->next == ACCELEROMETER_SMOOTHING_SAMPLES) {
        smoother->next = 0u;
    }
}

#endif

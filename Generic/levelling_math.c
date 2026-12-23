#include "levelling_math.h"

#include <math.h>

#define LEVELLING_FULL_TURN 360.0f
#define LEVELLING_HALF_TURN 180.0f

LevellingVector3 levelling_blend_vectors(LevellingVector3 first,
                                         LevellingVector3 second,
                                         float fraction) {
    LevellingVector3 result;
    result.x = first.x + fraction * (second.x - first.x);
    result.y = first.y + fraction * (second.y - first.y);
    result.z = first.z + fraction * (second.z - first.z);
    return result;
}

LevellingVector3 levelling_roll_pitch_tilt(LevellingVector3 gravity) {
    LevellingVector3 tilt;
    tilt.x = atan2f(gravity.y,
                    sqrtf(gravity.x * gravity.x + gravity.z * gravity.z)) *
             LEVELING_RAD_TO_DEG;
    tilt.y = atan2f(-gravity.x, gravity.z) * LEVELING_RAD_TO_DEG;
    tilt.z = 0.0f;
    return tilt;
}

float levelling_normalize_angle(float angle) {
    if (!isfinite(angle)) return angle;
    float normalized = fmodf(angle, LEVELLING_FULL_TURN);
    if (normalized > LEVELLING_HALF_TURN) {
        normalized -= LEVELLING_FULL_TURN;
    } else if (normalized < -LEVELLING_HALF_TURN) {
        normalized += LEVELLING_FULL_TURN;
    }
    return normalized;
}

float levelling_signed_angle_difference(float first, float second) {
    float first_normalized = levelling_normalize_angle(first);
    float second_normalized = levelling_normalize_angle(second);
    if (!isfinite(first_normalized) || !isfinite(second_normalized)) {
        return second_normalized - first_normalized;
    }
    return levelling_normalize_angle(second_normalized - first_normalized);
}

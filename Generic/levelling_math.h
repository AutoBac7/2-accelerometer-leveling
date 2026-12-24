#ifndef LEVELLING_MATH_H
#define LEVELLING_MATH_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    float x;
    float y;
    float z;
} LevellingVector3;

#ifndef LEVELING_RAD_TO_DEG
#define LEVELING_RAD_TO_DEG 57.2957795f
#endif

LevellingVector3 levelling_blend_vectors(LevellingVector3 first,
                                         LevellingVector3 second,
                                         float fraction);

LevellingVector3 levelling_roll_pitch_tilt(LevellingVector3 gravity);

float levelling_normalize_angle(float angle);

float levelling_signed_angle_difference(float first, float second);

#ifdef __cplusplus
}
#endif

#endif

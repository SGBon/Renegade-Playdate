#ifndef RENEGADE_VEC2_H
#define RENEGADE_VEC2_H

#define M_PIF 3.14159265358979323846f
#define rad(radians) ((radians)*M_PIF / 180.0f)
#define deg(degrees) ((degrees)*180.0f / M_PIF)

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

float vec2_mag(Vec2 v);

float vec2_dot(Vec2 v1, Vec2 v2);

float vec2_det(Vec2 v1, Vec2 v2);

float vec2_angle(Vec2 v1, Vec2 v2);

Vec2 vec2_add(Vec2 v1, Vec2 v2);

Vec2 vec2_sub(Vec2 v1, Vec2 v2);

Vec2 vec2_neg(Vec2 v);

Vec2 vec2_scale(Vec2 v, float scale);

Vec2 vec2_create(float x, float y);

Vec2 vec2_rotate(Vec2 v, float theta);

#endif
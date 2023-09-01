#include "vec2.h"

#include <math.h>

float vec2_mag(Vec2 v) { return sqrt(v.x * v.x + v.y * v.y); }

float vec2_dot(Vec2 v1, Vec2 v2) { return v1.x * v2.x + v1.y * v2.y; }

float vec2_det(Vec2 v1, Vec2 v2) { return v1.x * v2.y - v1.y * v2.x; }

Vec2 vec2_create(float x, float y) {
    Vec2 v = {.x = x, .y = y};
    return v;
}

float vec2_angle(Vec2 v1, Vec2 v2) {
    float det = vec2_det(v1, v2);
    int sign = det >= 0 ? -1 : 1;
    float angle = acosf(vec2_dot(v1,v2)/(vec2_mag(v1)*vec2_mag(v2)));

    // apply sign to angle, negative is clockwise, positive is counterclockwise
    return sign * fabsf(angle);
}

Vec2 vec2_rotate(Vec2 v, float theta) {
    return vec2_create(v.x * cosf(theta) - v.y * (sinf(theta)),
                       v.x * sinf(theta) + v.y * cosf(theta));
}

Vec2 vec2_add(Vec2 v1, Vec2 v2){
    return vec2_create(v1.x+v2.x,v1.y+v2.y);
}

Vec2 vec2_sub(Vec2 v1, Vec2 v2){
    return vec2_add(v1,vec2_neg(v2));
}

Vec2 vec2_neg(Vec2 v){
    return vec2_create(-v.x,-v.y);
}

Vec2 vec2_scale(Vec2 v, float scale){
    return vec2_create(v.x*scale,v.y*scale);
}
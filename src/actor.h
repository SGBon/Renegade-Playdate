#ifndef RENEGADE_ACTOR_H
#define RENEGADE_ACTOR_H

#include "vec2.h"

typedef struct Actor {
    Vec2 pos;
    Vec2 heading;
} Actor;

/**
 * compute the angle between two actors using the heading of Actor a
 * and comparing it to the direction to Actor b @
*/
float angleBetweenActors(Actor a, Actor b);

#endif
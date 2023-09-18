#include "actor.h"

float angleBetweenActors(Actor a, Actor b){
    return deg(vec2_angle(a.heading, vec2_sub(b.pos, a.pos)));
}
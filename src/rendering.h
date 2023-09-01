#ifndef RENEGADE_RENDERING_H
#define RENEGADE_RENDERING_H

#define TARGET_EXTENSION 1
#include <pd_api.h>

#include "actor.h"

void render_actors(PlaydateAPI* pd, Actor* actors, size_t numActors, Actor player);

#endif
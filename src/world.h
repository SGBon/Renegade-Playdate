#ifndef RENEGADE_WORLD_H
#define RENEGADE_WORLD_H

#include "actor.h"

#define M_PIF 3.14159265358979323846f
#define rad(radians) ((radians)*M_PIF / 180.0f)
#define deg(degrees) ((degrees)*180.0f / M_PIF)

extern int debug;

extern const int PLAYER_HEIGHT;
extern const int PLAYER_WIDTH;
extern float ground;

extern const int FOV;
extern const float HALF_FOV;
extern const float ASPECT_RATIO;

extern Actor *actorPool;

#endif
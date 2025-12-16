#include "rendering.h"

#include <math.h>

#include "world.h"

static const float PLAYER_HEIGHT = 5.0f;
static const float OTHER_HEIGHT = 5.0f;

void render_actors(PlaydateAPI* pd, Actor* actors, size_t numActors,
                  Actor player) {
    for (int i = 0; i < numActors; ++i) {
        if (debug) {
            pd->system->logToConsole("ei:%d eix:%.2f eiy:%.2f", i,
                                     actors[i].pos.x, actors[i].pos.y);
        }

        const Vec2 toActor = vec2_sub(actors[i].pos, player.pos);
        const float angle = deg(vec2_angle(player.heading, toActor));
        const float absAngle = fabsf(angle);

        // if the enemy is within our FOV, render them
        if (absAngle <= HALF_FOV) {
            const float horizontalScreenAngle =
                angle > 0 ? HALF_FOV - angle : HALF_FOV + absAngle;

            const int x = horizontalScreenAngle / FOV * LCD_COLUMNS;

            const float distance = vec2_mag(toActor);

            const float actorFloorAngle = deg(atan2f(PLAYER_HEIGHT,distance));
            const int y = actorFloorAngle/(FOV/ASPECT_RATIO)*LCD_ROWS;
            const float actorHeadAngle = deg(atan2f(PLAYER_HEIGHT-OTHER_HEIGHT,distance));

            const int width = ACTOR_WIDTH / distance;
            const int height = actorHeadAngle / ASPECT_RATIO;

            pd->graphics->fillRect(x - width / 2, y, width, y-height,
                                   kColorBlack);
            if (!i) {
                pd->system->logToConsole("X: %d, Y: %d, theta: %.2f\n", x, y,
                                         actorFloorAngle);
            }
        }
    }

    debug = 0;
}

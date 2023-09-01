#include "rendering.h"

#include <math.h>

#include "world.h"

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

        if (debug) {
            pd->system->logToConsole("angle: %.2f", angle);
        }

        // if the enemy is within our FOV, render them
        if (absAngle <= HALF_FOV) {
            const int y = ground;
            const float screenAngle =
                angle > 0 ? HALF_FOV - angle : HALF_FOV + absAngle;

            const int x = screenAngle / FOV * LCD_COLUMNS;

            const float distance = vec2_mag(toActor);

            const int width = PLAYER_WIDTH / distance;
            const int height = PLAYER_HEIGHT / distance / ASPECT_RATIO;

            pd->graphics->fillRect(x - width / 2, y - height, width, height,
                                   kColorBlack);
            if (debug) {
                pd->system->logToConsole("X: %d, Y: %d, theta: %.2f\n", x, y,
                                         screenAngle);
            }
        }
    }

    debug = 0;
}

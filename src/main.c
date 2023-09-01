#include <stdio.h>
#include <stdlib.h>

#define TARGET_EXTENSION 1
#include <pd_api.h>

#include "actor.h"
#include "actor_pool.h"
#include "rendering.h"
#include "vec2.h"
#include "world.h"

static int update(void *userdata);
const char *fontpath = "/System/Fonts/Asheville-Sans-14-Bold.pft";
LCDFont *font = NULL;

Actor player;

int debug = 3;

ActorPool enemyPool;

void initPositions(PlaydateAPI *pd);

void fire();

#ifdef _WINDLL
__declspec(dllexport)
#endif
    int eventHandler(PlaydateAPI *pd, PDSystemEvent event, uint32_t arg) {
    (void)arg;  // arg is currently only used for event = kEventKeyPressed

    if (event == kEventInit) {
        const char *err;
        font = pd->graphics->loadFont(fontpath, &err);

        initPositions(pd);

        if (font == NULL)
            pd->system->error("%s:%i Couldn't load font %s: %s", __FILE__,
                              __LINE__, fontpath, err);

        // Note: If you set an update callback in the kEventInit handler, the
        // system assumes the game is pure C and doesn't run any Lua code in the
        // game
        pd->system->setUpdateCallback(update, pd);
    }

    return 0;
}

const int TEXT_WIDTH = 86;
const int TEXT_HEIGHT = 16;

void handleActorInput(Actor *actor, PlaydateAPI *pd);

static int update(void *userdata) {
    PlaydateAPI *pd = userdata;

    handleActorInput(&player, pd);

    pd->graphics->clear(kColorWhite);

    pd->graphics->drawLine(0, ground, LCD_COLUMNS, ground, 1, kColorBlack);

    render_actors(pd, enemyPool.actors, enemyPool.size, player);

    pd->system->drawFPS(0, 0);

    return 1;
}

void handleActorInput(Actor *actor, PlaydateAPI *pd) {
    PDButtons current;
    PDButtons pushed;
    PDButtons released;

    pd->system->getButtonState(&current, &pushed, &released);

    if (current & kButtonDown) {
        actor->pos = vec2_sub(actor->pos, vec2_scale(actor->heading, 0.1));
    } else if (current & kButtonUp) {
        actor->pos = vec2_add(actor->pos, vec2_scale(actor->heading, 0.1));
    }

    if (current & kButtonRight) {
        actor->heading = vec2_rotate(actor->heading, rad(5));
    } else if (current & kButtonLeft) {
        actor->heading = vec2_rotate(actor->heading, -rad(5));
    }

    if(pushed & kButtonA){
        fire();
    }

    if (released) {
        pd->system->logToConsole(
            "position: x:%.2f y:%.2f\nheading: x:%.2f y:%.2f", actor->pos.x,
            actor->pos.y, actor->heading.x, actor->heading.y);
        debug = 3;
    }
}

void initPositions(PlaydateAPI *pd) {
    player.pos = vec2_create(0.f, 0.f);
    player.heading = vec2_create(1.f, 0.0);

    enemyPool = actorPool_init(pd->system->realloc, 4);

    Actor enemy = {.pos = vec2_create(7.f, 0.f)};
    actorPool_add(&enemyPool, enemy);

    enemy.pos = vec2_create(5.f, 3.f);
    actorPool_add(&enemyPool, enemy);

    enemy.pos = vec2_create(5.f, -3.f);
    actorPool_add(&enemyPool, enemy);

    enemy.pos = vec2_create(9.f, 1.f);
    actorPool_add(&enemyPool, enemy);
}

void fire(){

}

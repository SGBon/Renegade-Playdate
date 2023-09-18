#include <stdio.h>
#include <time.h>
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

void spawnEnemy();

void initPositions(PlaydateAPI *pd);

void fire(PlaydateAPI *pd);

void printActorPool(ActorPool *ap, PlaydateAPI *pd);

#ifdef _WINDLL
__declspec(dllexport)
#endif
    int eventHandler(PlaydateAPI *pd, PDSystemEvent event, uint32_t arg) {
    (void)arg;  // arg is currently only used for event = kEventKeyPressed

    if (event == kEventInit) {
        srand(time(NULL));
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

uint32_t lastUpdate = 0;
static int update(void *userdata) {
    PlaydateAPI *pd = userdata;

    handleActorInput(&player, pd);

    pd->graphics->clear(kColorWhite);

    pd->graphics->drawLine(0, ground, LCD_COLUMNS, ground, 1, kColorBlack);

    render_actors(pd, enemyPool.actors, enemyPool.size, player);

    pd->system->drawFPS(0, 0);

    uint32_t seconds = pd->system->getSecondsSinceEpoch(NULL);
    if(seconds > lastUpdate && seconds % 5 == 0){
        pd->system->logToConsole("%d",seconds);
        lastUpdate = seconds;
        spawnEnemy();
        printActorPool(&enemyPool,pd);
    }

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

    if (pushed & kButtonA) {
        fire(pd);
    }

    if (released) {
        pd->system->logToConsole(
            "position: x:%.2f y:%.2f\nheading: x:%.2f y:%.2f", actor->pos.x,
            actor->pos.y, actor->heading.x, actor->heading.y);
        //debug = 3;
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

#define SHOT_ANGLE 10.0f

void fire(PlaydateAPI *pd) {
    size_t hit = SIZE_MAX;
    for(int i = 0; i < enemyPool.size; i++){
        const Actor enemy = enemyPool.actors[i];
        const float angle = fabsf(angleBetweenActors(player,enemy));
        if(angle <= SHOT_ANGLE){
            hit = i;
            break;
        }
    }

    if(hit != SIZE_MAX){
        actorPool_remove(&enemyPool,hit);
        printActorPool(&enemyPool,pd);
    }
}

const int radius = 10;
void spawnEnemy(){
    const float x = rand() % radius - radius/2.f;
    const float y = rand() % radius - radius/2.f;
    Actor enemy = {.pos = vec2_create(x,y)};
    actorPool_add(&enemyPool,enemy);
}

void printActorPool(ActorPool *ap, PlaydateAPI *pd){
    char arrStr[ap->allocated+3];
    pd->system->logToConsole("=======");
    for(size_t i = 0; i < ap->allocated; ++i){
        if(i<ap->size){
            pd->system->logToConsole("xxxxxxx");
        }else{
            pd->system->logToConsole("-------");
        }
    }
    pd->system->logToConsole("_______");
}
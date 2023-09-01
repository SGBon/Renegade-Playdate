#include "actor_pool.h"

#define RESCALE_FACTOR 2
#define MINIMIMUM_ALLOCATED 4

ActorPool actorPool_init(void* (*reallocator)(void* ptr, size_t),
                         size_t initialSize) {
    Actor* actors = NULL;
    size_t allocated = initialSize > 0 ? initialSize : MINIMIMUM_ALLOCATED;
    actors = reallocator(actors, allocated);

    ActorPool ap = {.actors = actors,
                    .allocated = allocated,
                    .size = 0,
                    .reallocator = reallocator};
    return ap;
}

void actorPool_add(ActorPool* ap, Actor actor) {
    if (ap->size == ap->allocated) {
        // allocate more space
        const size_t newAllocated = ap->allocated * RESCALE_FACTOR;
        Actor* newPtr = ap->reallocator(ap->actors, newAllocated);

        ap->actors = newPtr;
        ap->allocated = newAllocated;
    }

    ap->actors[ap->size] = actor;
    ap->size++;
}

void actorPool_remove(ActorPool* ap, size_t index) {
    if (index < ap->size) {
        if (ap->size > 0) {
            ap->size--;

            if (ap->size > 0) {
                ap->actors[index] = ap->actors[ap->size];
            }

            if (ap->size <= ap->allocated / RESCALE_FACTOR &&
                ap->size > MINIMIMUM_ALLOCATED) {
                size_t newAllocated = ap->allocated / RESCALE_FACTOR;

                ap->actors = ap->reallocator(ap->actors, newAllocated);
                ap->allocated = newAllocated;
            }
        }
    }
}

void actorPool_cleanup(ActorPool* ap) {
    ap->reallocator(ap->actors, 0);
    ap->allocated = 0;
    ap->size = 0;
    ap->actors = NULL;
}
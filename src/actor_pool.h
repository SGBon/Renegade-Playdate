#ifndef RENEGADE_ACTOR_POOL_H
#define RENEGADE_ACTOR_POOL_H

#include <stddef.h>

#include "actor.h"

typedef struct ActorPool {
    Actor *actors;
    size_t size;
    size_t allocated;
    void *(*reallocator)(void *ptr,size_t);
} ActorPool;

ActorPool actorPool_init(void *(*allocator)(void *ptr,size_t), size_t initialSize);

void actorPool_add(ActorPool *ap, Actor actor);

void actorPool_remove(ActorPool *ap, size_t index);

#endif  // RENEGADE_ACTOR_POOL_H
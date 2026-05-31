#ifndef COLLIDER_H
#define COLLIDER_H

#include "../../utility/utility.h"

typedef struct {
    SDL_FRect rect;
}Collider;

int8_t DrawCollider(Collider *collider, SDL_Renderer *renderer);

#endif
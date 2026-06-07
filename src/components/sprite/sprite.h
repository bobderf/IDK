#ifndef SPRITE_H
#define SPRITE_H

#include <SDL3/SDL.h>
#include "../core/entity.h"

typedef struct {
    SDL_Texture texture;
    Entity* parent;
} Sprite;

#endif

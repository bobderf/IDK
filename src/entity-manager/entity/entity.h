#ifndef ENTITY_H
#define ENTITY_H
// Made header includes
#include "../../utility/utility.h"

typedef struct Entity {
    // Whether the entity is active or not for the object pooling system.
    bool active;
    // Physics properties
    FVector2d position;
    FVector2d velocity;
    float mass;
    SDL_FRect collider;
} Entity;

int8_t Entity_Update();
int8_t Entity_Render(SDL_Renderer *renderer);

#endif // ENTITY_H
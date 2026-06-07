#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include <SDL3/SDL.h>
#include "../core/entity.h"
#include "../../utility/vector/vector.h"

typedef enum{
    DYNAMIC,
    KINEMATIC,
    STATIC
} PhysicsType;

typedef struct {
    Entity* parent;
    SDL_FRect Collider;
    Vector velocity;
    Vector force;
    float mass;
    PhysicsType type;
} Rigidbody;

#endif

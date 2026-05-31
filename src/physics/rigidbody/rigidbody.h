#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include "../../utility/utility.h"
#include "../collider/collider.h"

typedef struct{
    FVector2d position;
    FVector2d velocity;
    FVector2d force;
    float mass;
    float friction;
    bool kinematic;
    Collider collider;
} Rigidbody;

int8_t Rigidbody_Init(Rigidbody *rb, Collider coll, FVector2d pos, bool kinematic, float m, float f);
int8_t Rigidbody_Update(Rigidbody *rb);
int8_t Rigidbody_AddVectorForce(Rigidbody *rb, FVector2d force);

#endif
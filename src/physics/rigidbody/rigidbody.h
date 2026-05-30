#ifndef RIGIDBODY_H
#define RIGIDBODY_H

#include "../../utility/utility.h"

typedef struct{
    FVector2d position;
    FVector2d velocity;
    float mass;
    float friction;
} Rigidbody;

int8_t Rigidbody_Init(Rigidbody *rb, FVector2d pos, FVector2d vel, float m, float f);
int8_t Rigidbody_Update(Rigidbody *rb);
int8_t Rigidbody_AddVectorForce(Rigidbody *rb, FVector2d force);

#endif
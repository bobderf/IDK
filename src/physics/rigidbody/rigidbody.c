#include "rigidbody.h"

int8_t Rigidbody_Init(Rigidbody *rb, Collider coll, FVector2d pos, bool kinematic, float m, float f){
    if (!rb){
        perror("ERROR: Rigidbody_Init: Invalid Parameters");
        return INVALID_PARAMETERS;
    }
    rb->collider = coll;
    rb->position = pos;
    rb->velocity = (FVector2d){0.0f, 0.0f};
    rb->mass = m;
    rb->friction = f;
    rb->kinematic = kinematic;
    return SUCCESS;
}

int8_t Rigidbody_Update(Rigidbody *rb){
    if (rb->kinematic){
        rb->velocity = FVector2d_Scale(rb->velocity, rb->friction);
        FVector2d acc = FVector2d_Scale(rb->force, (1 / rb->mass));
        rb->velocity = FVector2d_Add(rb->velocity, FVector2d_Scale(acc, delta_time));
        rb->position = FVector2d_Add(rb->position, FVector2d_Scale(rb->velocity, delta_time));
    }
    // Update the position of the collider
    rb->collider.rect.x = rb->position.x;
    rb->collider.rect.y = rb->position.y;
    return SUCCESS;
}

int8_t Rigidbody_AddVectorForce(Rigidbody *rb, FVector2d force){
    return SUCCESS;
}
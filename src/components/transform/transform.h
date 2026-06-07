#ifndef TRANSFORM_H
#define TRANSFORM_H

#include "../../utility/vector/vector.h"
#include "../core/entity.h"

typedef struct {
    Entity* parent;
    Vector position;
    float rotation;
} Transform;

#endif
            
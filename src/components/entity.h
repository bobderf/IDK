#ifndef ENTITY_H
#define ENTITY_H

#include "rigidbody/rigidbody.h"
#include "sprite/sprite.h"
#include "transform/transform.h"

typedef struct {
    Transform transform;
    Rigidbody rigidbody;
    Sprite sprite;
} Entity;

#endif

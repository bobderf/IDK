#ifndef ENTITY_H
#define ENTITY_H
// Made header includes
#include "../../utility/utility.h"

typedef struct Entity {
    // Whether the entity is active or not for the object pooling system.
    bool active;
    // A float position of the thing
    FVector2d position;
} Entity;

#endif // ENTITY_H
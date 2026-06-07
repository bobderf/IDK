#ifndef ENTITY_MANAGER_H
#define ENTITY_MANAGER_H

#include <stdlib.h>
#include "../components/entity.h"

#define MAX_ENTITIES 100

typedef struct{
    uint entity_count;
    Entity* entities[MAX_ENTITIES];
}Entity_Manager;

#endif
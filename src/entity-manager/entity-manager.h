#ifndef ENTITY_MANAGER_H
#define ENTITY_MANAGER_H
// Library includes
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
// Made header includes
#include "entity/entity.h"
//Macros
#define MAX_ENTITIES 100
// List of entities
typedef struct EntityManager {
    Entity entities[MAX_ENTITIES];
    // Object pooling system variables
    uint_t empty_entiy_index;
    uint_t entity_count;
} EntityManager;
// Function to initialize the entity manager
EntityManager* EntityManager_Init();
// Function to add an entity to the manager
int8_t EntityManager_AddEntity(EntityManager *manager, Entity *entity);
/*
    I needed a function to set entities which is very commonly used.
    It's just a small piece of code but removes a little clutter. 
    You should never use this function outside of the entity manager.
    It's just for internal use of repetitve code.
    The entity manager is the safe gaurd prevent any memory damage or something like that.
*/
void setEntity(Entity *entity, uint_t index, EntityManager *manager);
// Function to remove an entity from the manager
int8_t EntityManager_RemoveEntity(EntityManager *manager, int index);
// Function to update all entities
int8_t EntityManager_Update(EntityManager *manager);
// Function to render all entities
int8_t EntityManager_Render(EntityManager *manager, SDL_Renderer *renderer);
// Function to clean up the entity manager
int8_t EntityManager_Destroy(EntityManager *manager);

#endif // ENTITY_MANAGER_H
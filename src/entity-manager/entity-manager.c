#include "entity-manager.h"

//Sets the entity
void setEntity(Entity *entity, uint_t index, EntityManager *manager){
    manager->entities[index] = *entity; // Add entity to the manager
    manager->entities[index].active = true; // Mark the entity as active
    manager->entity_count++;
}

// Function to initialize the entity manager
EntityManager* EntityManager_Init() {
    EntityManager *manager = (EntityManager *)malloc(sizeof(EntityManager));
    if (!manager) {
        perror("ERROR: EntityManager_Init: Failed to allocate memory for EntityManager\n");
        return NULL; // Memory allocation failed
    }
    manager->entity_count = 0;
    manager->empty_entiy_index = 0;
    for (int i = 0; i < MAX_ENTITIES; i++) {
        manager->entities[i].active = false; // Mark all entities as inactive
    }
    return manager; // Success
}

int8_t EntityManager_AddEntity(EntityManager *manager, Entity *entity) {
    if (!manager || !entity) {
        perror("ERROR: EntityManager_AddEntity: Invalid parameters\n");
        return INVALID_PARAMETERS; // Invalid parameters
    }
    if (manager->entity_count >= MAX_ENTITIES) {
        perror("WARNING: EntityManager_AddEntity: Maximum entity limit reached\n");
        return WARNING; // Maximum entity limit reached
    }
    int empty_index = manager->empty_entiy_index;
    if (manager->entities[empty_index].active == false){
        setEntity(entity, empty_index, manager);
        return SUCCESS; // Success
    }else {
        for (int i = 0; i < manager->entity_count; i++){
            if (manager->entities[i].active == false){
                setEntity(entity, i, manager);
                return SUCCESS; // Success
            }
        }
    }
    return SUCCESS; // Success
}

int8_t EntityManager_RemoveEntity(EntityManager *manager, int index) {
    if (!manager || index < 0 || index >= MAX_ENTITIES) {
        perror("ERROR: EntityManager_RemoveEntity: Invalid parameters\n");
        return INVALID_PARAMETERS; // Invalid parameters
    }
    if (manager->entities[index].active == false) {
        perror("WARNING: EntityManager_RemoveEntity: Entity at index is already inactive\n");
        return WARNING; // Entity at index is already inactive
    }
    manager->entities[index].active = false; // Mark the entity as inactive
    manager->entity_count--;
    return SUCCESS; // Success
}

// Function to update all entities, and not sure in what way yet.
int8_t EntityManager_Update(EntityManager *manager) {
    if (!manager) {
        perror("ERROR: EntityManager_Update: Invalid manager\n");
        return INVALID_PARAMETERS; // Invalid manager
    }
    printf("EntityManager_Update: Larp Update\n");
    return SUCCESS; // Success
}

// Function to render all entities, and not sure in what way yet.
int8_t EntityManager_Render(EntityManager *manager, SDL_Renderer *renderer) {
    if (!manager || !renderer) {
        perror("ERROR: EntityManager_Render: Invalid parameters\n");
        return INVALID_PARAMETERS; // Invalid parameters
    }
    printf("EntityManager_Render: Larp Render\n");
    return SUCCESS; // Success
}

// Cleans up all the entity manager allocations in the heap.
int8_t EntityManager_Destroy(EntityManager *manager) {
    if (!manager) {
        perror ("ERROR: EntityManager_Destroy: Invalid manager\n");
        return INVALID_PARAMETERS; // Invalid manager
    }
    free(manager);
    return SUCCESS; // Success
}
#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H
// Made header includes
#include "../utility/utility.h"

typedef struct {
    FVector2d mouse_position;
    Vector2d input_vector;
} InputManager;

uint8_t InputManager_Init(InputManager *manager);
uint8_t InputManager_Update(InputManager *manager, SDL_Event *event);

#endif // INPUT_MANAGER_H
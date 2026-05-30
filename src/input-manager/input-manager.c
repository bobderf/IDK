#include "input-manager.h"

uint8_t InputManager_Init(InputManager *manager) {
    if (!manager) {
        printf("ERROR: InputManager_Init: Invalid manager\n");
        return INVALID_PARAMETERS; // Invalid manager
    }
    manager->mouse_position = (FVector2d){0.0f, 0.0f};
    manager->input_vector = (Vector2d){0, 0};
    return SUCCESS; // Success
}

uint8_t InputManager_Update(InputManager *manager, SDL_Event *event) {
    if (!manager || !event) {
        printf("ERROR: InputManager_Update: Invalid parameters\n");
        return INVALID_PARAMETERS; // Invalid parameters
    }
    SDL_Scancode scancode = event->key.scancode;
    // Use the SDL event to update the input state of the vectors.
    switch (event->type) {
        case SDL_EVENT_KEY_DOWN:
            // Update input_vector based on the scancode
            switch (scancode) {
                case SDL_SCANCODE_W:
                    manager->input_vector.y = -1; // Move up
                    break;
                case SDL_SCANCODE_S:
                    manager->input_vector.y = 1; // Move down
                    break;
                case SDL_SCANCODE_A:
                    manager->input_vector.x = -1; // Move left
                    break;
                case SDL_SCANCODE_D:
                    manager->input_vector.x = 1; // Move right
                    break;
                default:
                    break; // No change for other keys
            }
            break;
        case SDL_EVENT_KEY_UP:
            // Update input_vector based on the scancode
            switch (scancode) {
                case SDL_SCANCODE_W:
                    manager->input_vector.y = 0; // Stop moving up
                    break;
                case SDL_SCANCODE_S:
                    manager->input_vector.y = 0; // Stop moving down
                    break;
                case SDL_SCANCODE_A:
                    manager->input_vector.x = 0; // Stop moving left
                    break;
                case SDL_SCANCODE_D:
                    manager->input_vector.x = 0; // Stop moving right
                    break;
                default:
                    break; // No change for other keys
            }
            break;
    }
    // Update input state based on the event
    return SUCCESS; // Success
}
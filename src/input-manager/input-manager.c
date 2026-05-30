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
    SDL_Scancode scancode = event->key.scancode;
    static int xInput;
    static int yInput;
    // Use the SDL event to update the input state of the vectors.
    switch (event->type) {
        case SDL_EVENT_KEY_DOWN:
            // Adding to the input value
            if (scancode == SDL_SCANCODE_W){
                yInput += -1;
            }
            if (scancode == SDL_SCANCODE_S){
                yInput += 1;
            }
            if (scancode == SDL_SCANCODE_A){
                xInput += -1;
            }
            if (scancode == SDL_SCANCODE_D){
                xInput += 1;
            }
            break;
        case SDL_EVENT_KEY_UP:
            // Subtracting from the input value
            if (scancode == SDL_SCANCODE_W){
                yInput -= -1;
            }
            if (scancode == SDL_SCANCODE_S){
                yInput -= 1;
            }
            if (scancode == SDL_SCANCODE_A){
                xInput -= -1;
            }
            if (scancode == SDL_SCANCODE_D){
                xInput -= 1;
            }
            break;
        case SDL_EVENT_QUIT:
            return QUIT; // Quit event
        default:
            break; // No change for other events
    }
    // Cap the input values and turn it into the vector
    xInput = SDL_clamp(xInput, -1, 1);
    yInput = SDL_clamp(yInput, -1, 1);
    // Converting the values back into the input vector to keep a smoother input system.
    manager->input_vector = (Vector2d) {xInput, yInput};
    // Update input state based on the event
    return SUCCESS; // Success
}
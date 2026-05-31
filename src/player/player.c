#include "player.h"

// Function to initialize the player
int8_t Player_Init(Player *player, FVector2d position, const char *name, InputManager *input_manager) {
    if (!player || !name || !input_manager) {
        printf("ERROR: Player_Init: Invalid parameters\n");
        return INVALID_PARAMETERS; // Invalid parameters
    }
    strncpy(player->name, name, sizeof(player->name) - 1);
    player->name[sizeof(player->name) - 1] = '\0'; // Ensure null-termination
    player->input_manager = input_manager;
    // Initialize physics properties
    Rigidbody_Init(&player->rb, (Collider){position.x, position.y, COLLIDER_WIDTH, COLLIDER_HEIGHT}, position, true, PLAYER_MASS, PLAYER_VEL_LOSS);
    return SUCCESS; // Success
}

// Function to update the player state
int8_t Player_Update(Player *player) {
    if (!player) {
        printf("ERROR: Player_Update: Invalid player\n");
        return INVALID_PARAMETERS; // Invalid player
    }
    // Normalize the input vector
    FVector2d normalInput = FVector2d_Normalize(Vector2dToFloat(player->input_manager->input_vector));
    FVector2d force = FVector2d_Scale(normalInput, PLAYER_MOVE_FORCE);
    Rigidbody_AddVectorForce(&player->rb, force);
    // Update the rigidbody every frame 
    Rigidbody_Update(&player->rb);
    return SUCCESS; // Success
}

// Function to render the player
int8_t Player_Render(Player *player, SDL_Renderer *renderer) {
    // Render player collider for now
    DrawCollider(&player->rb.collider, renderer);
    // Draw some debug text
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderDebugTextFormat(renderer, 20, 20, "VelX: %.2f", player->rb.velocity.x);
    SDL_RenderDebugTextFormat(renderer, 20, 40, "Vely: %.2f", player->rb.velocity.y);
    return SUCCESS; // Success
}

// Function to clean up player resources
int8_t Player_Destroy(Player *player) {
    if (!player) {
        printf("ERROR: Player_Destroy: Invalid player\n");
        return INVALID_PARAMETERS; // Invalid player
    }
    // Currently no dynamic resources to free, but this is where you would do it
    return SUCCESS; // Success
}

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
    player->velocity = (FVector2d){0.0f, 0.0f};
    player->position = position;
    player->move_force = PLAYER_MOVE_FORCE;
    player->mass = PLAYER_MASS;
    player->velocity_loss = PLAYER_VEL_LOSS;
    // Initialize the collider
    player->Collider.x = player->position.x;
    player->Collider.y = player->position.y;
    player->Collider.w = COLLIDER_WIDTH;
    player->Collider.h = COLLIDER_HEIGHT;
    return SUCCESS; // Success
}

// Function to update the player state
int8_t Player_Update(Player *player) {
    if (!player) {
        printf("ERROR: Player_Update: Invalid player\n");
        return INVALID_PARAMETERS; // Invalid player
    }
    // Decrease velocity from friction
    player->velocity = FVector2d_Scale(player->velocity, player->velocity_loss);
    // Normalize the input vector
    FVector2d normalInput = FVector2d_Normalize(Vector2dToFloat(player->input_manager->input_vector));
    // Update player velocity based on input
    FVector2d force = FVector2d_Scale(normalInput, player->move_force);
    FVector2d acceleration = FVector2d_Scale(force, (1 / player->mass));
    player->velocity = FVector2d_Add(player->velocity, acceleration);
    // Change the player's position based on velocity
    player->position = FVector2d_Add(player->position, player->velocity);
    // Move the collider with the player
    player->Collider.x = player->position.x;
    player->Collider.y = player->position.y;
    return SUCCESS; // Success
}

// Function to render the player
int8_t Player_Render(Player *player, SDL_Renderer *renderer) {
    // Render player collider for now
    //DrawCollider(renderer, &player->Collider);
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderFillRect(renderer, &player->Collider);
    // Draw some debug text
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    SDL_RenderDebugTextFormat(renderer, 20, 20, "VelX: %.2f", player->velocity.x);
    SDL_RenderDebugTextFormat(renderer, 20, 40, "Vely: %.2f", player->velocity.y);
    FVector2d normal = FVector2d_Normalize(player->velocity);
    SDL_RenderDebugTextFormat(renderer, 20, 60, "nX: %.2f", normal.x);
    SDL_RenderDebugTextFormat(renderer, 20, 80, "nY: %.2f", normal.y);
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

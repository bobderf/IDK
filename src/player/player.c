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
    // Update player velocity based on input
    player->velocity.x += (player->move_force * player->input_manager->input_vector.x) / player->mass;
    player->velocity.y += (player->move_force * player->input_manager->input_vector.y) / player->mass;
    // Change the player's position based on velocity
    player->position.x += player->velocity.x;
    player->position.y += player->velocity.y;
    // Move the collider with the player
    player->Collider.x = player->position.x;
    player->Collider.y = player->position.y;
    return SUCCESS; // Success
}

// Function to render the player
int8_t Player_Render(Player *player, SDL_Renderer *renderer) {
    if (!player || !renderer) {
        printf("ERROR: Player_Render: Invalid parameters\n");
        return INVALID_PARAMETERS; // Invalid parameters
    }
    // Render player collider for now
    DrawCollider(renderer, &player->Collider);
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

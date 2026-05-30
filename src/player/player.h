#ifndef PLAYER_H
#define PLAYER_H
// Made header includes
#include "../utility/utility.h"
#include "../input-manager/input-manager.h"
// Macros
#define PLAYER_MOVE_FORCE 1.0f
#define PLAYER_MASS 1000.0f
#define COLLIDER_WIDTH 50.0f
#define COLLIDER_HEIGHT 50.0f
#define PLAYER_VEL_LOSS 0.98f

typedef struct Player {
    //Physics properties
    SDL_FRect Collider;
    FVector2d position;
    FVector2d velocity;
    float move_force;
    float mass;
    float velocity_loss;
    // Other properties
    char name[50];
    InputManager *input_manager;
} Player;

int8_t Player_Init(Player *player, FVector2d position, const char *name, InputManager *input_manager);
int8_t Player_Update(Player *player);
int8_t Player_Render(Player *player, SDL_Renderer *renderer);
int8_t Player_Destroy(Player *player);

#endif // PLAYER_H
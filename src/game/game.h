#ifndef GAME_H
#define GAME_H
// Library includes
#include "../utility/utility.h"
#include "../input-manager/input-manager.h"
#include "../entity-manager/entity-manager.h"
#include "../player/player.h"
#include "../gui/gui.h"
// Macros
#define WINDOW_NAME "Game Window"
typedef struct {
    GameState state;
    SDL_Window* window;
    SDL_Renderer* renderer;
    EntityManager* entity_manager;
    InputManager input_manager;
    Player player;
    GUI gui;
    // delta time stuff
    Uint64 last_time;
    Uint64 current_time;
} Game;

SDL_AppResult Game_Init(Game *game);
SDL_AppResult Game_Update(Game *game);
SDL_AppResult Game_Render(Game *game);
SDL_AppResult Game_HandleEvent(Game *game, SDL_Event *event);
void Game_Cleanup(Game *game);

#endif // GAME_H
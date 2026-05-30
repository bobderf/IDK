#define SDL_MAIN_USE_CALLBACKS

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "game/game.h"

Game game;

// SDL App init where all that stuff get's initialized
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    printf("Init\n");
    return Game_Init(&game);
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    printf("Update\n");
    return Game_Update(&game);
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    printf("Event\n");
    return Game_HandleEvent(&game, event);
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    printf("Cleanup\n");
    Game_Cleanup(&game);
}
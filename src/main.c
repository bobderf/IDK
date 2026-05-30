#define SDL_MAIN_USE_CALLBACKS

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "entity-manager/entity-manager.h"
#include "player/player.h"
#include "input-manager/input-manager.h"
#include "gui/gui.h"

/*
    Seting the game state formally in a variable is usless and possibly perpetually wrong.
    This is just to do it in case it need to be done later to have a better handle on the 
    the constant changing of the physics engine so it's changing state and reliablity are in question.
*/
GameState state = GAME_STATE_INITIALIZING;
// SDL components
SDL_Window* window;
SDL_Renderer* renderer;
// Game components
EntityManager* entity_manager;
InputManager input_manager;
Player player;
// Graphical components
GUI gui;

// SDL App init where all that stuff get's initialized
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO)){
        printf("ERROR: SDL_AppInit: Failed to initialize SDL\n");
        return SDL_APP_FAILURE;
    }
    // Create window and renderer
    if (!SDL_CreateWindowAndRenderer("Game Window", WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &window, &renderer)){
        printf("ERROR: SDL_AppInit: Failed to create window and renderer\n");
        return SDL_APP_FAILURE;
    }
    // Initialize game components
    entity_manager = EntityManager_Init();
    if (!entity_manager) {
        printf("ERROR: SDL_AppInit: Failed to initialize entity manager\n");
        return SDL_APP_FAILURE;
    }
    if (InputManager_Init(&input_manager) != SUCCESS) {
        printf("ERROR: SDL_AppInit: Failed to initialize input manager\n");
        return SDL_APP_FAILURE;
    }
    if (Player_Init(&player, (FVector2d){WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f}, "Player1", &input_manager) != SUCCESS) {
        printf("ERROR: SDL_AppInit: Failed to initialize player\n");
        return SDL_APP_FAILURE;
    }
    return SDL_APP_CONTINUE;
}

void render() {
    SDL_RenderClear(renderer);
    Player_Render(&player, renderer);
    EntityManager_Render(entity_manager, renderer);
    SDL_RenderPresent(renderer);
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    // Update all the game components
    if (Player_Update(&player) != SUCCESS) {
        printf("ERROR: SDL_AppIterate: Failed to update player\n");
        return SDL_APP_FAILURE;
    }
    if (EntityManager_Update(entity_manager) != SUCCESS) {
        printf("ERROR: SDL_AppIterate: Failed to update entity manager\n");
        return SDL_APP_FAILURE;
    }
    // Render the game
    render();
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    if (!event) {
        printf("ERROR: SDL_AppEvent: Invalid event\n");
        return SDL_APP_FAILURE;
    }
    InputManager_Update(&input_manager, event);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    // Clean up game components
    Player_Destroy(&player);
    EntityManager_Destroy(entity_manager);
    // Clean up resources
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}
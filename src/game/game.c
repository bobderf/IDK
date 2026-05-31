#include "game.h"

SDL_AppResult Game_Init(Game *game) {
    if (!game) {
        perror("ERROR: Game_Init: Invalid game pointer\n");
        return SDL_APP_FAILURE; // Invalid game pointer
    }
    // Set the initial state of the game
    game->state = GAME_STATE_INITIALIZING;
    // Initialize SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        perror("ERROR: Game_Init: Failed to initialize SDL\n");
        return SDL_APP_FAILURE; // Failed to initialize SDL
    }
    // Create window and renderer
    if (!SDL_CreateWindowAndRenderer(WINDOW_NAME, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE, &game->window, &game->renderer)) {
        perror("ERROR: Game_Init: Failed to create window and renderer\n");
        return SDL_APP_FAILURE; // Failed to create window and renderer
    }
    // Initialize game components
    game->entity_manager = EntityManager_Init();
    if (!game->entity_manager) {
        perror("ERROR: Game_Init: Failed to initialize entity manager\n");
        return SDL_APP_FAILURE; // Failed to initialize entity manager
    }
    if (InputManager_Init(&game->input_manager) != SUCCESS) {
        perror("ERROR: Game_Init: Failed to initialize input manager\n");
        return SDL_APP_FAILURE; // Failed to initialize input manager
    }
    if (Player_Init(&game->player, (FVector2d){WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f}, "Player1", &game->input_manager) != SUCCESS) {
        perror("ERROR: Game_Init: Failed to initialize player\n");
        return SDL_APP_FAILURE; // Failed to initialize player
    }
    // Initialize GUI
    if (GUI_Init(&game->gui, game->renderer) != SUCCESS) {
        perror("ERROR: Game_Init: Failed to initialize GUI\n");
        return SDL_APP_FAILURE; // Failed to initialize GUI
    }
    // Return success
    game->state = GAME_STATE_RUNNING;
    game->last_time = SDL_GetPerformanceCounter();
    game->current_time = 0;
    return SDL_APP_CONTINUE;
}

SDL_AppResult Game_Update(Game *game) {
    // Update to get the delta time for all that good stuff
    game->current_time = SDL_GetPerformanceCounter();
    delta_time = (float)(game->current_time - game->last_time) / (double)SDL_GetPerformanceFrequency();
    game->last_time = game->current_time;
    // All the lame memory checks are below this
    if (!game) {
        perror("ERROR: Game_Update: Invalid game pointer\n");
        return SDL_APP_FAILURE; // Invalid game pointer
    }
    // Update all the game components
    if (EntityManager_Update(game->entity_manager) != SUCCESS) {
        perror("ERROR: Game_Update: Failed to update entity manager\n");
        return SDL_APP_FAILURE; // Failed to update entity manager
    }
    if (Player_Update(&game->player) != SUCCESS) {
        perror("ERROR: Game_Update: Failed to update player\n");
        return SDL_APP_FAILURE; // Failed to update player
    }
    if (GUI_Update(&game->gui) != SUCCESS) {
        perror("ERROR: Game_Update: Failed to update GUI\n");
        return SDL_APP_FAILURE; // Failed to update GUI
    }
    // Return success
    return Game_Render(game);
}

SDL_AppResult Game_Render(Game *game) {
    if (!game) {
        perror("ERROR: Game_Render: Invalid game pointer\n");
        return SDL_APP_FAILURE; // Invalid game pointer
    }
    // Clear the renderer using a black background
    SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 255);
    SDL_RenderClear(game->renderer);
    // Render all game components
    if (Player_Render(&game->player, game->renderer) != SUCCESS) {
        perror("ERROR: Game_Render: Failed to render player\n");
        return SDL_APP_FAILURE; // Failed to render player
    }
    if (EntityManager_Render(game->entity_manager, game->renderer) != SUCCESS) {
        perror("ERROR: Game_Render: Failed to render entity manager\n");
        return SDL_APP_FAILURE; // Failed to render entity manager
    }
    // Present the rendered frame
    SDL_RenderPresent(game->renderer);
    // Return success
    return SDL_APP_CONTINUE;
}

SDL_AppResult Game_HandleEvent(Game *game, SDL_Event *event) {
    // Handle input events
    int result = InputManager_Update(&game->input_manager, event);
    if (result == QUIT) {
        return SDL_APP_SUCCESS; // Quit event
    }else if (result != SUCCESS){
        game->state = GAME_STATE_CLOSING;
        return SDL_APP_FAILURE;
    }
    // Return success
    return SDL_APP_CONTINUE;
}

void Game_Cleanup(Game *game){
    SDL_DestroyWindow(game->window);
    SDL_DestroyRenderer(game->renderer);
    EntityManager_Destroy(game->entity_manager);
    Player_Destroy(&game->player);
    SDL_Quit();
    return;
}
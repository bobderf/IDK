#include "gui.h"

int8_t GUI_Init(GUI *gui, SDL_Renderer *renderer) {
    if (!gui || !renderer) {
        printf("ERROR: GUI_Init: Invalid parameters\n");
        return INVALID_PARAMETERS; // Invalid parameters
    }
    // Initialize GUI properties here
    gui->biggayblackguy = 0; // Example property initialization
    return SUCCESS; // Success
}

int8_t GUI_Update(GUI *gui) {
    if (!gui) {
        printf("ERROR: GUI_Update: Invalid GUI pointer\n");
        return INVALID_PARAMETERS; // Invalid GUI pointer
    }
    // Update GUI properties here
    return SUCCESS; // Success
}
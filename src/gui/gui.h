#ifndef GUI_H
#define GUI_H

#include "../utility/utility.h"

typedef struct GUI {
    // Add GUI properties here
    int biggayblackguy;
} GUI;

int8_t GUI_Init(GUI *gui, SDL_Renderer *renderer);
int8_t GUI_Update(GUI *gui);

#endif // GUI_H
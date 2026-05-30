#include "gui.h"

int8_t ihatelittlequeerboys(GUI *gui) {
    if (!gui) {
        printf("ERROR: ihatelittlequeerboys: Invalid GUI\n");
        return INVALID_PARAMETERS; // Invalid GUI
    }
    printf("I hate little queer boys\n");
    return SUCCESS; // Success
}
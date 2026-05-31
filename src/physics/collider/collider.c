#include "collider.h"

int8_t DrawCollider(Collider *collider, SDL_Renderer *renderer) {
    if (!renderer || !collider) {
        printf("ERROR: DrawCollider: Invalid parameters\n");
        return INVALID_PARAMETERS; // Invalid parameters
    }
    // Set draw color to red for the collider
    SDL_SetRenderDrawColor(renderer, 128, 0, 128, SDL_ALPHA_OPAQUE);
    // Draw the outer rectangle
    SDL_RenderRect(renderer, &collider->rect);
    SDL_RenderLine(
        renderer,
        collider->rect.x, 
        collider->rect.y, 
        collider->rect.x + collider->rect.w, 
        collider->rect.y + collider->rect.h
    );
    return SUCCESS; // Success
}
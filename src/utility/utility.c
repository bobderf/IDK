#include "utility.h"

// Vector2d functions
Vector2d Vector2d_Add(Vector2d a, Vector2d b) {
    Vector2d result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    return result;
}

Vector2d Vector2d_Subtract(Vector2d a, Vector2d b) {
    Vector2d result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    return result;
}

Vector2d Vector2d_Scale(Vector2d v, float scalar) {
    Vector2d result;
    result.x = (int)(v.x * scalar);
    result.y = (int)(v.y * scalar);
    return result;
}

// FVector2d functions
FVector2d FVector2d_Add(FVector2d a, FVector2d b) {
    FVector2d result;
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    return result;
}

FVector2d FVector2d_Subtract(FVector2d a, FVector2d b) {
    FVector2d result;
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    return result;
}

FVector2d FVector2d_Scale(FVector2d v, float scalar) {
    FVector2d result;
    result.x = v.x * scalar;
    result.y = v.y * scalar;
    return result;
}

// Function to draw a rectangular collider with a hollow shape
int8_t DrawCollider(SDL_Renderer *renderer, SDL_FRect *collider) {
    if (!renderer || !collider) {
        printf("ERROR: DrawCollider: Invalid parameters\n");
        return INVALID_PARAMETERS; // Invalid parameters
    }
    // Set draw color to red for the collider
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    // Draw the outer rectangle
    SDL_RenderRect(renderer, collider);
    // Draw A line across the rect
    SDL_RenderLine(
        renderer,
        collider->x, collider->y,
        collider->x + collider->w, collider->y + collider->h
    );
    return SUCCESS; // Success
}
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

float FVector2d_Magnitude(FVector2d vec){
    float x = vec.x * vec.x;
    float y = vec.y * vec.y;
    float magnitude = SDL_sqrtf(x + y);
    return magnitude;
}

FVector2d FVector2d_Normalize(FVector2d vec){
    float magnitude = FVector2d_Magnitude(vec);
    if (magnitude == 0.0f){
        return (FVector2d){0.0f, 0.0f};
    }
    float x = vec.x / magnitude;
    float y = vec.y / magnitude;
    FVector2d normalVec = {x, y};
    return normalVec;
}

//Vector conversions
Vector2d FVector2dToInt(FVector2d vec){
    int x = (int)vec.x;
    int y = (int)vec.y;
    return (Vector2d) {x, y};
}
FVector2d Vector2dToFloat(Vector2d vec){
    float x = (float)vec.x;
    float y = (float)vec.y;
    return (FVector2d) {x, y};
}

//Other thangs
bool isFVec2d_Zero(FVector2d vec){
    if (vec.x == 0 && vec.y == 0){
        return true;
    }
    return false;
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
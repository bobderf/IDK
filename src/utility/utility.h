#ifndef UTILITY_H
#define UTILITY_H
// Library includes
#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
//Macros
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
/*
    I didn't really understand why it was claiming that the SDL App results where missing.
    So I went ahead and defined my own.
    It's probably fine and I can use it with more certainty.
*/
#define QUIT 2
#define WARNING 1
#define SUCCESS 0
#define INVALID_PARAMETERS -1
#define ALLOCATION_FAILURE -2
// data types
#define uint_t unsigned int

// Game states
typedef enum {
    GAME_STATE_INITIALIZING,
    GAME_STATE_RUNNING,
    GAME_STATE_PAUSED,
    GAME_STATE_CLOSING,
} GameState;

// Vector structures
typedef struct {
    int x;
    int y;
} Vector2d;

typedef struct {
    int x;
    int y;
    int z;
} Vector3d;

// Floating point versions
typedef struct {
    float x;
    float y;
} FVector2d;

typedef struct {
    float x;
    float y;
    float z;
} FVector3d;
//Vector conversion
Vector2d FVector2dToInt(FVector2d vec);
FVector2d Vector2dToFloat(Vector2d vec);

// Vector operations non-float
Vector2d Vector2d_Add(Vector2d a, Vector2d b);
Vector2d Vector2d_Subtract(Vector2d a, Vector2d b);
Vector2d Vector2d_Scale(Vector2d v, float scalar);

// Vector operations float
FVector2d FVector2d_Add(FVector2d a, FVector2d b);
FVector2d FVector2d_Subtract(FVector2d a, FVector2d b);
FVector2d FVector2d_Scale(FVector2d v, float scalar);

// Checks if a vector is zero
bool isFVec2d_Zero(FVector2d vec);

// Vector normalize
float FVector2d_Magnitude(FVector2d vec);
FVector2d FVector2d_Normalize(FVector2d vec);

// Draw rectagular collider
int8_t DrawCollider(SDL_Renderer *renderer, SDL_FRect *collider);

#endif // UTILITY_H
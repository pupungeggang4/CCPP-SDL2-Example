#ifndef GAMEVAR_H
#define GAMEVAR_H

#include "common.h"

struct GameVar {
    SDL_Window* window; SDL_Renderer* renderer;
    int width; int height; float aspRatio; float scale;
    SDL_Rect viewport;
};

extern GameVar gameVar;

#endif

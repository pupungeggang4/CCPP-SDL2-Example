#ifndef GAMEVAR_H
#define GAMEVAR_H

#include "common.h"

struct GameVar {
    SDL_Window* window; SDL_Renderer* renderer;
    int width; int height; float aspRatio; float scale; int running;
    SDL_Rect viewport; int mouseX; int mouseY;
};

extern GameVar gameVar;

#endif

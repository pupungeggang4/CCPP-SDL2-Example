#ifndef GAMEVAR_H
#define GAMEVAR_H

#include "common.h"

struct GameVar {
    SDL_Window* window; SDL_Renderer* renderer;
    int width; int height; float aspRatio; float scale; int running; int fullscreen;
    SDL_Rect viewport; float mouseX; float mouseY;
};

extern GameVar gameVar;

#endif

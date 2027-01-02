#ifndef GAMEVAR_H
#define GAMEVAR_H

#include "common.h"

struct GameVar {
    SDL_Window* window; SDL_Renderer* renderer;
    int width; int height; float aspRatio; float scale; int running; int fullscreen;
    SDL_Rect viewport; SDL_Point mouse;

    int scene; int sceneNext; int menu;
};

extern GameVar gameVar;

#endif

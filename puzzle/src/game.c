#include "gamevar.h"
#include "game.h"

int gameInit(GameVar* gameVar) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_Log("%s\n", SDL_GetError());
        return 0;
    }
    gameVar->window = SDL_CreateWindow(
        "Puzzle Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 0, 0, SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!gameVar->window) {
        SDL_Log("%s\n", SDL_GetError());
        SDL_Quit();
        return 0;
    }
    gameVar->renderer = SDL_CreateRenderer(gameVar->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!gameVar->renderer) {
        SDL_Log("%s\n", SDL_GetError());
        SDL_DestroyWindow(gameVar->window);
        SDL_Quit();
        return 0;
    }

    SDL_ShowCursor(SDL_DISABLE);
    SDL_DisplayMode dm;
    SDL_GetDisplayMode(0, 0, &dm);
    gameVar->width = 800; gameVar->height = 600; gameVar->aspRatio = 0.75f;
    if (dm.w * gameVar->aspRatio > dm.h) {
        gameVar->viewport.h = dm.h; gameVar->viewport.w = gameVar->viewport.h / gameVar->aspRatio;
        gameVar->viewport.x = (dm.w - gameVar->viewport.w) / 2.0f; gameVar->viewport.y = 0;
        gameVar->scale = (float)gameVar->viewport.w / gameVar->width;
    } else {
        gameVar->viewport.w = dm.w; gameVar->viewport.h = gameVar->viewport.w / gameVar->aspRatio;
        gameVar->viewport.y = (dm.h - gameVar->viewport.h) / 2.0f; gameVar->viewport.x = 0;
        gameVar->scale = (float)gameVar->viewport.w / gameVar->width;
    }

    gameVar->running = TRUE;
    return 1;
}

void gameLoop(GameVar* gameVar) {
    gameInputHandle(gameVar);

    // Render
    SDL_RenderSetViewport(gameVar->renderer, NULL);
    SDL_RenderSetScale(gameVar->renderer, 1.0f, 1.0f);
    SDL_SetRenderDrawColor(gameVar->renderer, 0, 0, 0, 255);
    SDL_RenderClear(gameVar->renderer);

    SDL_RenderSetViewport(gameVar->renderer, &gameVar->viewport);
    SDL_RenderSetScale(gameVar->renderer, gameVar->scale, gameVar->scale);
    SDL_SetRenderDrawColor(gameVar->renderer, 255, 255, 0, 255);
    SDL_RenderFillRect(gameVar->renderer, &(SDL_Rect){0, 0, 800, 600});
    SDL_SetRenderDrawColor(gameVar->renderer, 0, 255, 0, 255);
    SDL_RenderFillRect(gameVar->renderer, &(SDL_Rect){gameVar->mouseX - 10, gameVar->mouseY - 10, 20, 20});
    SDL_RenderPresent(gameVar->renderer);
}

void gameInputHandle(GameVar* gameVar) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.scancode == SDL_SCANCODE_F10) gameVar->running = FALSE;
        }
    }
    SDL_GetMouseState(&gameVar->mouseX, &gameVar->mouseY);
}

void gameCleanup(GameVar* gameVar) {
    SDL_DestroyRenderer(gameVar->renderer);
    SDL_DestroyWindow(gameVar->window);
}

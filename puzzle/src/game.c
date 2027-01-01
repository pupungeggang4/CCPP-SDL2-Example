#include "gamevar.h"
#include "game.h"

int gameInit(GameVar* gameVar) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_Log("%s\n", SDL_GetError());
        return 0;
    }
    gameVar->window = SDL_CreateWindow(
        "Puzzle Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_ALLOW_HIGHDPI);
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

    SDL_RenderSetLogicalSize(gameVar->renderer, 800, 600);
    gameVar->running = TRUE;
    gameVar->fullscreen = TRUE;
    return 1;
}

void gameLoop(GameVar* gameVar) {
    gameInputHandle(gameVar);

    SDL_SetRenderDrawColor(gameVar->renderer, 0, 0, 0, 255);
    SDL_RenderClear(gameVar->renderer);
    SDL_SetRenderDrawColor(gameVar->renderer, 255, 255, 0, 255);
    SDL_RenderFillRect(gameVar->renderer, &(SDL_Rect){0, 0, 800, 600});
    SDL_SetRenderDrawColor(gameVar->renderer, 0, 255, 0, 255);
    SDL_RenderFillRect(gameVar->renderer, &(SDL_Rect){gameVar->mouseX - 10, gameVar->mouseY - 10, 20, 20});
    SDL_RenderPresent(gameVar->renderer);
}

void gameInputHandle(GameVar* gameVar) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            gameVar->running = FALSE;
        } if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.scancode == SDL_SCANCODE_F10) gameVar->running = FALSE;
            else if (event.key.keysym.scancode == SDL_SCANCODE_F) {
                gameVar->fullscreen = 1 - gameVar->fullscreen;
                if (gameVar->fullscreen) {
                    SDL_SetWindowFullscreen(gameVar->window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                } else {
                    SDL_SetWindowFullscreen(gameVar->window, 0);
                }
            }
            printf("%.1f %.1f\n", gameVar->mouseX, gameVar->mouseY);
        }
    }
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    SDL_RenderWindowToLogical(gameVar->renderer, mx, my, &gameVar->mouseX, &gameVar->mouseY);
}

void gameCleanup(GameVar* gameVar) {
    SDL_DestroyRenderer(gameVar->renderer);
    SDL_DestroyWindow(gameVar->window);
}

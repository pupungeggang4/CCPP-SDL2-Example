#include "asset.h"
#include "ui.h"
#include "gamevar.h"

#include "render.h"
#include "scene.h"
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
    gameVar->scene = S_TITLE; gameVar->sceneNext = -1;
    sceneReadys[gameVar->scene](gameVar);
    return 1;
}

void gameLoop(GameVar* gameVar) {
    gameInputHandle(gameVar);

    sceneUpdates[gameVar->scene](gameVar);

    SDL_SetRenderDrawColor(gameVar->renderer, 0, 0, 0, 255);
    SDL_RenderClear(gameVar->renderer);
    SDL_SetRenderDrawColor(gameVar->renderer, 68, 68, 68, 255);
    SDL_RenderFillRect(gameVar->renderer, &(SDL_Rect){0, 0, 800, 600});

    sceneRenders[gameVar->scene](gameVar);

    SDL_RenderPresent(gameVar->renderer);

    if (gameVar->sceneNext != -1) {
        gameVar->scene = gameVar->sceneNext;
        sceneReadys[gameVar->scene](gameVar);
        gameVar->sceneNext = -1;
    }
}

void gameInputHandle(GameVar* gameVar) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            gameVar->running = FALSE;
        }
		if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.scancode == SDL_SCANCODE_F10) gameVar->running = FALSE;
            else if (event.key.keysym.scancode == SDL_SCANCODE_F) {
                gameVar->fullscreen = 1 - gameVar->fullscreen;
                if (gameVar->fullscreen) {
                    SDL_SetWindowFullscreen(gameVar->window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                } else {
                    SDL_SetWindowFullscreen(gameVar->window, 0);
                }
            }
        }
		if (event.type == SDL_MOUSEBUTTONUP) {
			printf("%d %d\n", gameVar->mouse.x, gameVar->mouse.y);
			if (event.button.button == SDL_BUTTON_LEFT) {
				if (SDL_PointInRect(&gameVar->mouse, &uiTitle.buttonQuit)) gameVar->running = FALSE;
			}
		}
    }
    int mx, my; float rmx, rmy;
    SDL_GetMouseState(&mx, &my);
    SDL_RenderWindowToLogical(gameVar->renderer, mx, my, &rmx, &rmy);
	gameVar->mouse.x = (int)rmx; gameVar->mouse.y = (int)rmy;
}

void gameCleanup(GameVar* gameVar) {
    SDL_DestroyRenderer(gameVar->renderer);
    SDL_DestroyWindow(gameVar->window);
}

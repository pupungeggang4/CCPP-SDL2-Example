#include "gamevar.h"
#include "render.h"

void drawRect(GameVar* gameVar, SDL_Rect rect, SDL_Color color) {
    SDL_SetRenderDrawColor(gameVar->renderer, color.r, color.g, color.b, color.a);
    SDL_RenderFillRect(gameVar->renderer, &rect);
}

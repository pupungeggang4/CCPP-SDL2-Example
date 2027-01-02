#ifndef ASSET_H
#define ASSET_H

#include "common.h"

struct Color {
	SDL_Color white; SDL_Color yellow; SDL_Color cyan; SDL_Color magenta;
	SDL_Color black; SDL_Color red; SDL_Color green; SDL_Color blue;
	SDL_Color gray;
};

struct Asset {
};

extern Color color;
extern Asset asset;

#endif

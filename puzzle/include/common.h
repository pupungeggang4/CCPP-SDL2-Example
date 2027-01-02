#ifndef COMMON_H
#define COMMON_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

enum Bool {FALSE, TRUE};
enum Scene {S_TITLE, S_GAME};

typedef struct Asset Asset;
typedef struct Color Color;
typedef struct UITitle UITitle;

typedef struct Field Field;
typedef struct SceneTitle SceneTitle;
typedef struct SceneGame SceneGame;
typedef struct SceneMenu SceneMenu;
typedef struct GameVar GameVar;

#endif

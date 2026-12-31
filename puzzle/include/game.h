#ifndef GAME_H
#define GAME_H

#include "common.h"

int gameInit(GameVar* gameVar);
void gameLoop(GameVar* gameVar);
void gameInputHandle(GameVar* gameVar);
void gameCleanup(GameVar* gameVar);

#endif

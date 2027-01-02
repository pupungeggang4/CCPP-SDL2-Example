#ifndef SCENE_H
#define SCENE_H

#include "common.h"

void sceneTitleReady(GameVar*);
void sceneTitleUpdate(GameVar*);
void sceneTitleRender(GameVar*);
void sceneTitleKeyDown(GameVar*);

void sceneGameReady(GameVar*);
void sceneGameUpdate(GameVar*);
void sceneGameRender(GameVar*);
void sceneGameKeyDown(GameVar*);

void sceneMenuReady(GameVar*);
void sceneMenuUpdate(GameVar*);
void sceneMenuRender(GameVar*);
void sceneMenuKeyDown(GameVar*);

extern void (*sceneReadys[])(GameVar*);
extern void (*sceneUpdates[])(GameVar*);
extern void (*sceneRenders[])(GameVar*);
extern void (*sceneKeyDowns[])(GameVar*);

#endif

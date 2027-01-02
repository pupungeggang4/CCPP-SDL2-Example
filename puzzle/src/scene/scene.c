#include "scene.h"

void (*sceneReadys[])(GameVar*) = {sceneTitleReady, sceneGameReady};
void (*sceneUpdates[])(GameVar*) = {sceneTitleUpdate, sceneGameUpdate};
void (*sceneRenders[])(GameVar*) = {sceneTitleRender, sceneGameRender};
void (*sceneKeyDowns[])(GameVar*) = {sceneTitleKeyDown, sceneGameKeyDown};

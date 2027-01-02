#include "asset.h"
#include "ui.h"
#include "gamevar.h"
#include "render.h"
#include "scene.h"

void sceneTitleReady(GameVar* gameVar) {
}

void sceneTitleUpdate(GameVar* gameVar) {
}

void sceneTitleRender(GameVar* gameVar) {
    drawRect(gameVar, uiTitle.buttonStart, color.yellow);
	drawRect(gameVar, uiTitle.buttonQuit, color.magenta);
}

void sceneTitleKeyDown(GameVar* gameVar) {
}

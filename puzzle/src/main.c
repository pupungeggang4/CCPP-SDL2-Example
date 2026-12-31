#include "gamevar.h"
#include "game.h"

int main(int argc, char** argv) {
    int result = gameInit(&gameVar);
    if (!result) return 0;
    while (gameVar.running) {
        gameLoop(&gameVar);
    }
    gameCleanup(&gameVar); 
	return 0;
}

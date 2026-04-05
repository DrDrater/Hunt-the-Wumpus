#include "graphics.h"
#include "Game.h"
#include "config.h"
using namespace graphics;

void draw() {
    Game * game = reinterpret_cast<Game *>(getUserData());
    game-> draw();
}

void update(float ms) {
    Game * game = reinterpret_cast<Game *>(getUserData());
    game-> update();
}

int main() {

    Game mygame;

    createWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Blue Grid Test"); // 1. window creation

    setUserData(&mygame);

    setCanvasSize(CANVAS_WIDTH, CANVAS_HEIGHT); // 2. 1200x800 canvas
    setCanvasScaleMode(CANVAS_SCALE_FIT);

    setDrawFunction(draw); // 4. callbacks
    setUpdateFunction(update);

    mygame.init();

    startMessageLoop(); // 5. begin loop (idfk)

    destroyWindow(); // 6. cleaning

    return 0;
}

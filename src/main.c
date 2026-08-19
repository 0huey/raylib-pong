#include <raylib.h>
#include <stdlib.h>
#include <stdint.h>
#include "screen.h"

Application app;

const int init_height = 400;
const int init_width  = 600;

int main(void) {
    app.frame_counter = 0;
    InitWindow(init_width, init_height, "raylib pong");
    SetTargetFPS(60);

    ChangeScreen(TITLE);

    while (!WindowShouldClose()) {
        app.update();
        app.frame_counter++;
    }

    CloseWindow();
}

void ChangeScreen(GameScreen new_screen) {
    app.screen = new_screen;

    switch (new_screen) {
        case TITLE:
            TitleScreenInit();
            app.update = &TitleScreenUpdate;
            break;

        case GAMEPLAY:
            GameplayScreenInit();
            app.update = &GameplayScreenUpdate;
            break;

        default:
            exit(1234);
    }
}

#include <raylib.h>
#include "screen.h"

struct LogoData {
    Vector2 pos;
    Vector2 direction;
};

const int text_size = 30;

struct LogoData logo;

void TitleScreenInit(Application* app) {
    app->update = &TitleScreenUpdate;

    logo.pos.x = GetScreenWidth() / 2;
    logo.pos.y = GetScreenHeight() / 2;
    logo.direction.x = (float)GetRandomValue(-100, 100);
    logo.direction.y = (float)GetRandomValue(-100, 100);
}

void TitleScreenUpdate(void) {
    if (IsKeyPressed(KEY_ENTER)) {
        ChangeScreen(GAMEPLAY);
        return;
    }

    float delta = GetFrameTime();

    int textw = MeasureText("Pong", text_size);

    if (logo.pos.x < 0 || logo.pos.x > GetScreenWidth() - textw) {
        logo.direction.x *= -1;
    }
    if (logo.pos.y < 0 || logo.pos.y > GetScreenHeight() - text_size) {
        logo.direction.y *= -1;
    }
    logo.pos.x += delta * logo.direction.x;
    logo.pos.y += delta * logo.direction.y;

    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("Pong", logo.pos.x, logo.pos.y, text_size, WHITE);
    EndDrawing();
}

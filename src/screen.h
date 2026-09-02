#include <stdint.h>

typedef void FrameUpdate(void);

typedef enum GameScreen {
    TITLE,
    GAMEPLAY
} GameScreen;

typedef struct Application {
    int64_t frame_counter;
    GameScreen screen;
    FrameUpdate* update;
} Application;

void ChangeScreen(GameScreen new_screen);
void TitleScreenInit(Application* app);
void TitleScreenUpdate(void);
void GameplayScreenInit(Application* app);
void GameplayScreenUpdate(void);

#include <raylib.h>
#include <raymath.h>
#include <stdio.h>
#include <math.h>
#include "screen.h"

#define NUM_PLAYERS 2
#define PLAYER1 0
#define PLAYER2 1

typedef struct Player {
    Rectangle paddle;
    int score;

} Player;

typedef struct Ball {
    Vector2 pos;
    Vector2 velocity;
    float speed;
} Ball;

typedef enum Powerup_Type {
    LARGE = 0,
    STICKY,
    NUM_POWERUP_TYPES
} Powerup_Type;

typedef enum Powerup_State {
    INACTIVE,
    FIELD,
    ACTIVE
} Powerup_State;

typedef struct Powerup {
    Powerup_Type type;
    Powerup_State state;
    Vector2 pos;
    int player;
    double time;
} Powerup;

typedef struct Pong {
    Player players[NUM_PLAYERS];
    Ball ball;
    Powerup powerup;
    double start_time;
} Pong;

Pong game;

void BallInit(int player);

const int paddle_width  = 5;
const int paddle_height = 50;
const float paddle_speed = 100.0;
const int paddle_edge_offset = 5;

const int ball_radius = 10;
const float ball_initial_speed = 100.0;
const float ball_speed_increase = 10.0;

const double start_delay = 2.0;

const double powerup_delay = 30.0;

const int score_padding = 20;
const int font_size = 20;

void GameplayScreenInit(Application* app) {
    app->update = &GameplayScreenUpdate;

    game.players[PLAYER1].paddle = (Rectangle){
        .x = paddle_edge_offset,
        .y = GetScreenHeight() / 2 - paddle_height / 2,
        .width = paddle_width,
        .height = paddle_height
    };

    game.players[PLAYER2].paddle = (Rectangle){
        .x = GetScreenWidth() - paddle_edge_offset - paddle_width,
        .y = GetScreenHeight() / 2 - paddle_height / 2,
        .width = paddle_width,
        .height = paddle_height
    };

    game.powerup.state = INACTIVE;

    BallInit(-1);
}

void BallInit(int player) {
    game.start_time = GetTime();

    game.ball.pos = (Vector2){
        .x = GetScreenWidth() / 2,
        .y = GetScreenHeight() / 2,
    };

    game.ball.speed = ball_initial_speed;
    game.ball.velocity.y = (float)GetRandomValue(-2, 2) / 10.0;
    game.ball.velocity.x = 1.0 - fabsf(game.ball.velocity.y);

    if (player == PLAYER1) {
    }
    else if (player == PLAYER2 || GetRandomValue(0,1) == 1) {
        game.ball.velocity.x *= -1.0;
    }
}

void GameplayScreenUpdate(void) {
    if (GetTime() > game.start_time + start_delay) {
        for (int i = 0; i < NUM_PLAYERS; i++) {
            if (CheckCollisionCircleRec(game.ball.pos, ball_radius, game.players[i].paddle)) {

                // get percentage of hit along paddle
                float reflect_angle = Normalize(game.ball.pos.y,
                                          game.players[i].paddle.y,
                                          game.players[i].paddle.y + game.players[i].paddle.height);

                //adjust to +- 50% of paddle
                reflect_angle -= 0.5;

                game.ball.velocity.y = Clamp(game.ball.velocity.y + reflect_angle, -0.5, 0.5);

                game.ball.velocity.x = 1.0 - fabsf(game.ball.velocity.y);

                if (i == PLAYER1) {
                    game.ball.pos.x = game.players[i].paddle.x + game.players[i].paddle.width + ball_radius + 1;
                }
                else {
                    game.ball.pos.x = game.players[i].paddle.x - ball_radius - 1;
                    game.ball.velocity.x *= -1.0;
                }

                game.ball.speed += ball_speed_increase;
                break;
            }
        }

        if (game.ball.pos.y - ball_radius <= 0 || game.ball.pos.y + ball_radius >= GetScreenHeight()) {
            game.ball.velocity.y *= -1.0;
        }

        if (game.ball.pos.x - ball_radius <= 0) {
            game.players[PLAYER2].score++;
            BallInit(PLAYER2);
            return;
        }
        else if (game.ball.pos.x + ball_radius >= GetScreenWidth()) {
            game.players[PLAYER1].score++;
            BallInit(PLAYER1);
            return;
        }

        Vector2 movement = Vector2Scale(game.ball.velocity, game.ball.speed * GetFrameTime());
        game.ball.pos = Vector2Add(game.ball.pos, movement);

        switch (game.powerup.state) {
            case INACTIVE: {
                if (GetTime() > game.start_time + powerup_delay) {
                    game.powerup.state = FIELD;
                    game.powerup.pos = (Vector2){
                        .x = GetScreenWidth() / 2 + GetRandomValue(-100, 100),
                        .y = GetScreenHeight() / 2 + GetRandomValue(-150, 150)
                    };
                    game.powerup.type = LARGE;//GetRandomValue(0, NUM_POWERUP_TYPES-1);
                    game.powerup.state = FIELD;
                }
                break;
            }
            case FIELD: {
                if (CheckCollisionCircles(game.ball.pos, ball_radius, game.powerup.pos, font_size)) {
                    game.powerup.state = ACTIVE;
                    game.powerup.player = game.ball.velocity.x > 0 ? PLAYER1 : PLAYER2;

                    // init powerup
                   switch (game.powerup.type) {
                       case LARGE: {
                           game.players[game.powerup.player].paddle.height = paddle_height * 3;
                           //game.paddle[game.powerup.player].y =
                        }
                    }
                }
                break;
            }
            case ACTIVE: {
                switch (game.powerup.type) {
                    case LARGE: {
                        if (game.players[game.powerup.player].paddle.height > paddle_height) {
                            float reduce = 5.0 * GetFrameTime();
                            game.players[game.powerup.player].paddle.height -= reduce;
                            game.players[game.powerup.player].paddle.y += reduce/2;
                        }
                        else {
                            game.players[game.powerup.player].paddle.height = paddle_height;
                            game.powerup.state = INACTIVE;
                        }
                        break;
                    }
                }
                break;
            }
        }
    }

    if (IsKeyDown(KEY_W) && game.players[PLAYER1].paddle.y > 0) {
        game.players[PLAYER1].paddle.y -= paddle_speed * GetFrameTime();
    }
    else if (IsKeyDown(KEY_S) && game.players[PLAYER1].paddle.y + game.players[PLAYER1].paddle.height < GetScreenHeight()) {
        game.players[PLAYER1].paddle.y += paddle_speed * GetFrameTime();
    }

    if (IsKeyDown(KEY_UP) && game.players[PLAYER2].paddle.y > 0) {
        game.players[PLAYER2].paddle.y -= paddle_speed * GetFrameTime();
    }
    else if (IsKeyDown(KEY_DOWN) && game.players[PLAYER2].paddle.y + game.players[PLAYER2].paddle.height < GetScreenHeight()) {
        game.players[PLAYER2].paddle.y += paddle_speed * GetFrameTime();
    }

    BeginDrawing();
    ClearBackground(BLACK);

    char p1score[4];
    char p2score[4];

    snprintf(p1score, sizeof(p1score), "%d", game.players[PLAYER1].score);
    snprintf(p2score, sizeof(p2score), "%d", game.players[PLAYER2].score);

    int textw = MeasureText(p2score, font_size);
    DrawText(p1score, score_padding, score_padding, font_size, WHITE);
    DrawText(p2score, GetScreenWidth() - score_padding - textw,
             score_padding, font_size, WHITE);

    if (game.powerup.state == FIELD) {
        char* p = "?";
        switch (game.powerup.type) {
            case LARGE:
                p = "L";
                break;
            case STICKY:
                p = "S";
                break;
        }
        textw = MeasureText(p, font_size);
        DrawCircleV(game.powerup.pos, font_size, BLUE);
        DrawText(p, game.powerup.pos.x - textw/2, game.powerup.pos.y - font_size/2, font_size, WHITE);
    }

    for (int i = 0; i < NUM_PLAYERS; i++) {
        DrawRectangleRec(game.players[i].paddle, WHITE);
    }
    DrawCircleV(game.ball.pos, ball_radius, WHITE);

    EndDrawing();
}

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cmake-build-debug/_deps/raylib-src/src/raylib.h"

const Color red = {.r = 255, .g = 0, .b = 0, .a = 255};
const Color green = {.r = 0, .g = 255, .b = 0, .a = 255};
const Color scoreblue = {.r = 0, .g = 255, .b = 255, .a = 128};
const Color white = {.r = 255, .g = 255, .b = 255, .a = 255};
const Color black = {.r = 0, .g = 0, .b = 0, .a = 255};

typedef enum {
    TitleScreen,
    Game,
} State;

typedef struct {
    int x;
    int y;
} Thing;

typedef enum {
    null,
    down,
    right,
    up,
    left,
} dir;

typedef struct {
    int x;
    int y;
    int time;
} Part;


Thing *CreateApple() {
    Thing *Apple = malloc(sizeof(Thing));
    Apple->x = GetRandomValue(0, 80);
    Apple->y = GetRandomValue(0, 60);
    return Apple;
}

int main(void) {
    State *GameState = calloc(1, sizeof(State)); // create pointer to game state, set it to 0

    Thing *TheSnake = malloc(sizeof(Thing)); //create the snake
    TheSnake->x = 1;
    TheSnake->y = 30;
    dir Snekdir = right;
    dir Newdir = null;
    short int Snakespeed = 5;

    int parts = 1;

    Part *Snekpart = malloc(parts * sizeof(Part));
    Snekpart[0].time = 1;

    Thing *Apple = CreateApple(); //create one apple

    *GameState = Game;

    InitWindow(800, 600, "Snek");
    SetTargetFPS(60);
    SetRandomSeed(time(NULL));

    int gameframe = 0;
    long long int score = 0;
    short int AppleEaten = 0;

    while (!WindowShouldClose()) {

        // input

        short int input = 0;
        input = 2 * IsKeyPressed(KEY_DOWN) + 3 * IsKeyPressed(KEY_RIGHT) + 4 * IsKeyPressed(KEY_UP) + 8 * IsKeyPressed(KEY_LEFT);

        //         15
        //    12 | 4 | 7
        // 14  8 | 0 | 3  9
        //    10 | 2 | 5
        //         13       17 = 0

        switch (input) {
                case 2:
                case 5:
                case 13: Newdir = down; break;

                case 3:
                case 7:
                case 9: Newdir = right; break;

                case 4:
                case 12:
                case 15: Newdir = up; break;

                case 8:
                case 10:
                case 14: Newdir = left; break;

                default: Newdir; break;
        }

        if (gameframe % Snakespeed == 0) {
            switch (Newdir) {
                case null: break;
                case down: if (Snekdir != up) Snekdir = Newdir; break;
                case right: if (Snekdir != left) Snekdir = Newdir; break;
                case up: if (Snekdir != down) Snekdir = Newdir; break;
                case left: if (Snekdir != right) Snekdir = Newdir; break;
            }
        }

        // game logic

        switch (*GameState) {

            case TitleScreen:

                DrawText("example base code template", 260, 550, 20, LIGHTGRAY);
                break;

            case Game:

                if (gameframe % Snakespeed == 0) {
                    for (int i = 0; i < parts; i++) {
                        Snekpart[i].time -= 1;

                        if (Snekpart[i].time == 0) {
                            Snekpart[i].time = parts;
                            Snekpart[i].x = TheSnake->x;
                            Snekpart[i].y = TheSnake->y;
                        }
                    }

                    switch (Snekdir) {
                        case down: TheSnake->y += 1; break;
                        case right: TheSnake->x += 1; break;
                        case up: TheSnake->y -= 1; break;
                        case left: TheSnake->x -= 1; break;
                    }
                }


                if (AppleEaten == 0) {
                    free(Apple);
                    Apple = CreateApple();
                    AppleEaten = 1;
                }

                if (TheSnake->x == Apple->x && TheSnake->y == Apple->y) {
                    score++;
                    parts++;

                    Part *Temppart = realloc(Snekpart, parts * sizeof(Part));
                    Snekpart = Temppart;

                    for (int i = 0; i < parts; i++) {
                        Snekpart[i].time += 1;
                    }
                    Snekpart[parts - 1].time = 1;
                    Snekpart[parts - 1].x = TheSnake->x;
                    Snekpart[parts - 1].y = TheSnake->y;

                    AppleEaten = 0;
                }

        }

        // drawing

        BeginDrawing();

        switch (*GameState) {

            case TitleScreen:

                ClearBackground(black);
                DrawText("example base code template", 260, 550, 20, LIGHTGRAY);
                break;

            case Game:

                ClearBackground(black);
                DrawRectangle(TheSnake->x * 10, TheSnake->y * 10, 10, 10, white);
                DrawRectangle(Apple->x * 10, Apple->y * 10, 10, 10, red);

                for (int i = 0; i < parts; i++) {
                    if (Snekpart[i].time != 0) {
                        DrawRectangle(Snekpart[i].x * 10, Snekpart[i].y * 10, 10, 10, green);
                    }
                }

                char scorestr[21];
                snprintf(scorestr, sizeof(scorestr), "%lld", score);
                DrawText(scorestr, 5, 0, 50, scoreblue);
        }

        EndDrawing();

        gameframe++;
        if (gameframe >= 60) gameframe = 0;
    }

    free(GameState);
    free(Apple);
    free(TheSnake);
    free(Snekpart);

    CloseWindow();

    return 0;
}

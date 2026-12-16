#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "cmake-build-debug/_deps/raylib-src/src/raylib.h"

#include "leak.h"

const Color red = {.r = 255, .g = 0, .b = 0, .a = 255};
const Color green = {.r = 0, .g = 255, .b = 0, .a = 255};
const Color yellow = {.r = 255, .g = 255, .b = 0, .a = 255};
const Color scoreblue = {.r = 0, .g = 255, .b = 255, .a = 128};
const Color white = {.r = 255, .g = 255, .b = 255, .a = 255};
const Color black = {.r = 0, .g = 0, .b = 0, .a = 255};

typedef enum {
    TitleScreen,
    Game,
    Explode,
    Win,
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
    Apple->x = GetRandomValue(0, 79);
    Apple->y = GetRandomValue(0, 59);
    return Apple;
}

int main(void) {
    State *GameState = calloc(1, sizeof(State)); // create pointer to game state, set it to 0

    Thing *TheSnake = malloc(sizeof(Thing)); //create the snake
    TheSnake->x = 1;
    TheSnake->y = 30;
    dir Snekdir = right;
    dir Newdir = null;
    short int Snakespeed = 7;
    short int Hellmode = 0;

    int parts = 1;

    Part *Snekpart = malloc(parts * sizeof(Part));
    Snekpart[0].time = 1;

    Thing *Apple = CreateApple(); //create one apple

    *GameState = TitleScreen;

    InitWindow(800, 600, "Snek");
    SetTargetFPS(60);
    SetRandomSeed(time(NULL));

    int gameframe = 0;
    long long int score = 0;
    long long int hiscore = 0;
    short int AppleEaten = 0;

    FILE *fileptr = fopen("Hiscore.snake", "r");
    if (fileptr == NULL) {
        hiscore = 0;
    }
    else fscanf(fileptr, "%lld", &hiscore);
    fclose(fileptr);

    short int HiscoreSaved = 0;
    short int MainMenuSelect = 0;
    short int paused = 0;

    while (!WindowShouldClose()) {

        // input

        short int input = 0;
        input = 2 * IsKeyPressed(KEY_DOWN) + 3 * IsKeyPressed(KEY_RIGHT) + 4 * IsKeyPressed(KEY_UP) + 8 * IsKeyPressed(KEY_LEFT);

        if (paused == 0 && IsKeyPressed(KEY_P)) paused = 1;
        else if (paused == 1 && IsKeyPressed(KEY_P)) paused = 0;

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

        if (Hellmode == 1) Snakespeed = 3;
        if (Hellmode == 0) {
            Snakespeed = 7;
            if (score >= 5) Snakespeed = 6;
            if (score >= 10) Snakespeed = 5;
            if (score >= 20) Snakespeed = 4;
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

                switch (MainMenuSelect) {
                    case 0:
                        if (Newdir == down) {
                            MainMenuSelect = 1; break;
                        }
                        if (IsKeyPressed(KEY_ENTER)) {
                            *GameState = Game; Newdir = right; break;
                        }
                    case 1:
                        if (Newdir == up) {
                            MainMenuSelect = 0; break;
                        }
                        if (Newdir == right) Hellmode = 1;
                        if (Newdir == left) Hellmode = 0;
                }

                break;

            case Game:

                if (parts >= 4799) {

                    if (score > hiscore && HiscoreSaved == 0) {
                        fileptr = fopen("Hiscore.snake", "w");
                        fprintf(fileptr, "%lld\n", score);
                        fclose(fileptr);
                        HiscoreSaved = 1;
                    }

                    *GameState = Win;
                    break;
                }

                if (paused == 0) {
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

                        for (int i = 0; i < parts; i++) {
                            if (TheSnake->x == Snekpart[i].x && TheSnake->y == Snekpart[i].y) {

                                if (score > hiscore && HiscoreSaved == 0) {
                                    fileptr = fopen("Hiscore.snake", "w");
                                    fprintf(fileptr, "%lld\n", score);
                                    hiscore = score;
                                    fclose(fileptr);
                                    HiscoreSaved = 1;
                                }

                                *GameState = Explode;
                                break;
                            }
                            if (TheSnake->x <= -1 || TheSnake->x >= 80 || TheSnake->y <= -1 || TheSnake->y >= 60) {

                                if (score > hiscore && HiscoreSaved == 0) {
                                    fileptr = fopen("Hiscore.snake", "w");
                                    fprintf(fileptr, "%lld\n", score);
                                    hiscore = score;
                                    fclose(fileptr);
                                    HiscoreSaved = 1;
                                }

                                *GameState = Explode;
                                break;
                            }
                        }
                    }
                }

                short int overlap = 0;
                if (AppleEaten == 0) {
                    do {
                        free(Apple);
                        Apple = CreateApple();
                        overlap = 0;
                        if (TheSnake->x == Apple->x && TheSnake->y == Apple->y) overlap +=1;
                        for (int i = 0; i < parts; i++) {
                            if (Snekpart[i].x == Apple->x && Snekpart[i].y == Apple->y) overlap +=1;
                        }
                    } while (overlap != 0 && parts < 4799);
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

                break;

            case Explode:
                if (IsKeyPressed(KEY_ENTER)) {
                    *GameState = TitleScreen;
                    parts = 1;
                    Snekpart[0].time = 1;
                    TheSnake->x = 1;
                    TheSnake->y = 30;
                    Snekdir = right;
                    score = 0;
                    break;
                }
                if (IsKeyPressed(KEY_R)) {
                    *GameState = Game;
                    parts = 1;
                    Snekpart[0].time = 1;
                    TheSnake->x = 1;
                    TheSnake->y = 30;
                    Newdir = right;
                    Snekdir = right;
                    score = 0;
                    break;
                }

                break;

        }

        // drawing

        BeginDrawing();

        switch (*GameState) {

            case TitleScreen:

                ClearBackground(black);
                DrawText("Snek", 20, 20, 50, white);

                DrawText("Hiscore:", 20, 90, 30, white);

                char hiscorestr[21];
                snprintf(hiscorestr, sizeof(hiscorestr), "%lld", hiscore);
                DrawText(hiscorestr, 160, 80, 50, green);

                Color SelColor = white;

                if (MainMenuSelect == 0) SelColor = yellow;
                DrawText("Start Game", 20, 140, 30, SelColor);
                SelColor = white;
                if (MainMenuSelect == 1) SelColor = yellow;
                DrawText("Speed: ", 20, 180, 30, SelColor);

                if (Hellmode == 0) DrawText("Normal", 140, 180, 30, white);
                if (Hellmode == 1) DrawText("FAST!", 140, 180, 30, red);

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

                if (paused == 1) DrawText("Game Paused", 300, 290, 30, white);

                break;

            case Explode:

                ClearBackground(black);
                DrawText("You Lost! Your score:", 240, 170, 30, white);
                DrawText(scorestr, 340, 210, 50, yellow);
                if (HiscoreSaved == 1) DrawText("High score is saved!", 240, 270, 30, white);

                break;

            case Win:

                ClearBackground(black);
                DrawText("You Won! Your score:", 240, 170, 30, white);
                DrawText(scorestr, 340, 210, 50, yellow);
                if (HiscoreSaved == 1) DrawText("High score is saved!", 240, 270, 30, white);

                break;
        }

        EndDrawing();

        if (paused ==0) gameframe++;
        if (gameframe >= 1000) gameframe = 0;
    }

    free(GameState);
    free(Apple);
    free(TheSnake);
    free(Snekpart);

    CloseWindow();

    return 0;
}

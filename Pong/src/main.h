#ifndef PONG_MAIN_H
#define PONG_MAIN_H

#include <stdbool.h>
#include <raylib.h>
#include "pad.h"
#include "ball.h"
#include "ai.h"

#define INITIAL_BALL_VELOCITY ((Vector2){ .x = 300, .y = 150 })

typedef struct
{
    Pad player1;
    Pad player2;
    ball Ball;
    bool inMenu;
    bool vsAI;
    int level;
    AI ai;
    float ballSpeedMultiplier;
    float padspeedmultiplier;
    float serveTimer;
    bool speedUp;
} GameData;

void Loop(GameData* data);
void Update(GameData* data);
void Draw(GameData* data);

#endif
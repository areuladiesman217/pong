#ifndef PONG_BALL_H
#define PONG_BALL_H

#include <stdbool.h>
#include <raylib.h>
#include "pad.h"

typedef struct
{
    Vector2 position;
    Vector2 velocity;
} ball;

void updateball(ball* Ball);
void drawball(ball* Ball);
bool detecttouch(ball* Ball, Pad* pad);

#endif

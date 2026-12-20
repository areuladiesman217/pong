
#ifndef PONG_AI_H
#define PONG_AI_H

#include <stdbool.h>
#include <raylib.h>
#include "pad.h"
#include "ball.h"

typedef struct
{
    float speed;     // max pad speed in pixels/second
    float reaction;  // seconds between decisions
    int error;       // max aim error in pixels
    bool predict;    // true = predict where the ball will land
    float timer;
    float targetY;
} AI;

// level: 1 = easy, 2 = medium, 3 = hard
void aiinit(AI* ai, int level);
void aiupdate(AI* ai, Pad* pad, ball* Ball, float speedMult);

#endif

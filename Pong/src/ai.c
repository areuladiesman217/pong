
#include "ai.h"
#include <math.h>
static float predicty(ball* Ball, Pad* pad)
{
    float h = (float)GetScreenHeight();

    if (Ball->velocity.x == 0)
        return Ball->position.y;

    float t = (pad->Position.x - Ball->position.x) / Ball->velocity.x;

    float y = Ball->position.y + Ball->velocity.y * t;

    while (y < 0 || y > h)
    {
        if (y < 0)
            y = -y;

        if (y > h)
            y = 2 * h - y;
    }

    return y;
}

void aiinit(AI* ai, int level)
{
    switch (level)
    {
        case 1:
            ai->speed = 130;
            ai->reaction = 0.50f;
            ai->error = 120;
            ai->predict = false;
            break;

        case 2:
            ai->speed = 175;
            ai->reaction = 0.30f;
            ai->error = 85;
            ai->predict = true;
            break;

        case 3:
            ai->speed = 245;
            ai->reaction = 0.12f;
            ai->error = 35;
            ai->predict = true;
            break;
    }

    ai->timer = 0;
    ai->targetY = GetScreenHeight() / 2.f;
}

void aiupdate(AI* ai, Pad* pad, ball* Ball, float speedMult)
{
    float dt = GetFrameTime();

    ai->timer -= dt;

    if (ai->timer <= 0)
    {
        ai->timer = ai->reaction;

        if (Ball->velocity.x > 0)
        {
            float y = ai->predict ? predicty(Ball, pad) : Ball->position.y;
            ai->targetY = y + GetRandomValue(-ai->error, ai->error);
        }
        else
        {
            ai->targetY = GetScreenHeight() / 2.f;
        }
    }

    float diff = ai->targetY - pad->Position.y;
    float step = ai->speed * speedMult * dt;

    if (fabsf(diff) < 2.0f)
 {
    pad->Position.y = ai->targetY;
 }
    else if (diff > 0)
 {
    pad->Position.y += fminf(step, diff);
 }
    else
 {
    pad->Position.y -= fminf(step, -diff);
 }

    float half = pad->Size.y / 2;

    if (pad->Position.y < half)
        pad->Position.y = half;

    if (pad->Position.y > GetScreenHeight() - half)
        pad->Position.y = GetScreenHeight() - half;
}

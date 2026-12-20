#include "ball.h"

void updateball(ball* Ball)
{
    Ball->position.x += GetFrameTime() * Ball->velocity.x;
    Ball->position.y += GetFrameTime() * Ball->velocity.y;
}

void drawball(ball* Ball)
{
    DrawRectangle(Ball->position.x - 5, Ball->position.y - 5, 10, 10, BLUE);
}

bool detecttouch(ball* Ball, Pad* pad)
{
    if (Ball->position.x >= pad->Position.x &&
        Ball->position.x <= pad->Position.x + pad->Size.x)
    {
        if (Ball->position.y >= pad->Position.y - (pad->Size.y / 2) &&
            Ball->position.y <= pad->Position.y + (pad->Size.y / 2))
        {
            return true;
        }
    }
    return false;
}

#ifndef PONG_PAD_H
#define PONG_PAD_H

#include <raylib.h>

typedef struct {
    int UpButton;
    int DownButton;
} InputScheme;

typedef struct {
    InputScheme Scheme;
    int Score;
    float Speed;
    Vector2 Position;
    Vector2 Size;
} Pad;

void updatepad(Pad* pad, float speedMult);
void Drawpad(Pad* pad);

#endif

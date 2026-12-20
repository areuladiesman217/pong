
#include "main.h"
#include <math.h>

static bool HitPad(ball* b, Pad* pad, float prevX){
    float left = pad->Position.x;
    float right = pad->Position.x+pad->Size.x;

    float minX=fminf(prevX,b->position.x);
    float maxX=fmaxf(prevX,b->position.x);
    
    bool xoverlap=maxX>=left && minX<=right;
    bool yoverlap= b->position.y>=pad->Position.y-pad->Size.y/2-5&&
    b->position.y<=pad->Position.y+pad->Size.y/2+5;
    return xoverlap && yoverlap;


}

static const char* levelNames[] = {"", "EASY", "MEDIUM", "HARD"};

#define BALL_ACCELERATION 0.8f
#define MAX_BALL_SPEED 4.0f
#define SERVE_DELAY 1.0f
#define PAD_xlr8 0.8f
#define MAX_PAD_SPEED 4.0f
#define SERVE_DELAY 1.0f


static void ResetBall(GameData* data, float direction)
{
    Vector2 pos = {
        .x = GetScreenWidth() / 2.f,
        .y = GetScreenHeight() / 2.f
    };

    data->Ball.position = pos;
    data->Ball.velocity = INITIAL_BALL_VELOCITY;
    data->Ball.velocity.x *= direction;

    if (GetRandomValue(0, 1))
        data->Ball.velocity.y *= -1;

    data->ballSpeedMultiplier = 1.0f;
    data->padspeedmultiplier = 1.0f;
}

static void StartMatch(GameData* data, bool vsAI, int level)
{
    float midY = GetScreenHeight() / 2.f;

    data->vsAI = vsAI;
    data->level = level;
    data->inMenu = false;

    data->player1.Score = 0;
    data->player2.Score = 0;

    data->player1.Position.y = midY;
    data->player2.Position.y = midY;

    data->serveTimer = 0;

    if (vsAI)
        aiinit(&data->ai, level);

    ResetBall(data, 1.f);
}

static void DrawMenu(GameData* data)
{
    int w = GetScreenWidth();

    const char* title = "PONG";

    const char* lines[] = {
        "1 - Easy AI",
        "2 - Medium AI",
        "3 - Hard AI",
        "4 - Two players"
    };

    const char* hint =
        "W/S: left pad    Up/Down: right pad    M: menu";

    DrawText(title, w / 2 - MeasureText(title, 60) / 2,
             60, 60, WHITE);

    for (int i = 0; i < 4; i++)
    {
        DrawText(lines[i],
                 w / 2 - MeasureText(lines[i], 24) / 2,
                 170 + i * 40, 24, LIGHTGRAY);
    }

    const char* mode = data->speedUp
    ? "Speed: SPEEDS UP   (SPACE to change)"
    : "Speed: STEADY   (SPACE to change)";

    DrawText(mode, w / 2 - MeasureText(mode, 20) / 2, 340, 20, YELLOW);
    

    DrawText(hint,
             w / 2 - MeasureText(hint, 16) / 2,
             400, 16, GRAY);
}

int main(void)
{
    InitWindow(800, 450, "Pong");
    SetTargetFPS(60);

    int height = GetScreenHeight();
    int width = GetScreenWidth();

    GameData data = {0};
    data.inMenu = true;
    data.speedUp = true;

    Vector2 padSize = {.x = 10, .y = 100};

    InputScheme player1Input = {
        .UpButton = KEY_W,
        .DownButton = KEY_S
    };

    Vector2 player1Position = {
        .x = 20,
        .y = height / 2.f
    };

    data.player1.Position = player1Position;
    data.player1.Size = padSize;
    data.player1.Speed = 220;
    data.player1.Scheme = player1Input;

    InputScheme player2Input = {
        .UpButton = KEY_UP,
        .DownButton = KEY_DOWN
    };

    Vector2 player2Position = {
        .x = width - 20.f - padSize.x,
        .y = height / 2.f
    };

    data.player2.Position = player2Position;
    data.player2.Size = padSize;
    data.player2.Speed = 220;
    data.player2.Scheme = player2Input;

    ResetBall(&data, 1.f);

    Loop(&data);

    CloseWindow();
    return 0;
}

void Loop(GameData* data)
{
    while (!WindowShouldClose())
    {
        Update(data);
        Draw(data);
    }
}

void Update(GameData* data)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float dt = GetFrameTime();

    if (IsKeyPressed(KEY_SPACE))
    data->speedUp = !data->speedUp;

    if (data->inMenu)
    {
        if (IsKeyPressed(KEY_ONE))
            StartMatch(data, true, 1);
        else if (IsKeyPressed(KEY_TWO))
            StartMatch(data, true, 2);
        else if (IsKeyPressed(KEY_THREE))
            StartMatch(data, true, 3);
        else if (IsKeyPressed(KEY_FOUR))
            StartMatch(data, false, 0);

        return;
    }

    // Update paddles
    updatepad(&data->player1,data->padspeedmultiplier);

    if (data->vsAI)
        aiupdate(&data->ai, &data->player2, &data->Ball,data->padspeedmultiplier);
    else
        updatepad(&data->player2,data->padspeedmultiplier);

    // Pause the ball after someone scores
    if (data->serveTimer > 0)
    {
        data->serveTimer -= dt;

        if (data->serveTimer < 0)
            data->serveTimer = 0;

        return;
    }

    if(data->speedUp){

    data->padspeedmultiplier+=PAD_xlr8*dt;

    if (data->padspeedmultiplier >MAX_PAD_SPEED )
    {
        data->padspeedmultiplier = MAX_PAD_SPEED;
    }
    

    // Increase ball speed over time
    data->ballSpeedMultiplier += BALL_ACCELERATION * dt;

    if (data->ballSpeedMultiplier > MAX_BALL_SPEED)
        data->ballSpeedMultiplier = MAX_BALL_SPEED;
 }

    float prevX=data->Ball.position.x;
    updateball(&data->Ball);

    // Additional movement for acceleration
    data->Ball.position.x +=
        data->Ball.velocity.x *
        (data->ballSpeedMultiplier - 1.0f) * dt;

    data->Ball.position.y +=
        data->Ball.velocity.y *
        (data->ballSpeedMultiplier - 1.0f) * dt;

    // Paddle collisions
    if (data->Ball.velocity.x < 0 &&
        HitPad(&data->Ball, &data->player1,prevX))
    {
        data->Ball.velocity.x *= -1;
    }

    if (data->Ball.velocity.x > 0 &&
        HitPad(&data->Ball, &data->player2,prevX))
    {
        data->Ball.velocity.x *= -1;
    }

    // Wall collisions
    if (data->Ball.position.y > height ||
        data->Ball.position.y < 0)
    {
        data->Ball.velocity.y *= -1;
    }

    // Player 1 scores
    if (data->Ball.position.x > width)
    {
        data->player1.Score++;

        ResetBall(data, -1.f);
        data->serveTimer = SERVE_DELAY;
        return;
    }

    // Player 2 scores
    if (data->Ball.position.x < 0)
    {
        data->player2.Score++;

        ResetBall(data, 1.f);
        data->serveTimer = SERVE_DELAY;
        return;
    }
}

void Draw(GameData* data)
{
    BeginDrawing();
    ClearBackground(BLACK);

    if (data->inMenu)
    {
        DrawMenu(data);
        EndDrawing();
        return;
    }

    Vector2 from = {
        .x = GetScreenWidth() / 2.f,
        .y = 5
    };

    Vector2 to = {
        .x = GetScreenWidth() / 2.f,
        .y = GetScreenHeight() - 5.f
    };

    DrawLineEx(from, to, 2, LIGHTGRAY);

    const char* scoreLeft =
        TextFormat("%d", data->player1.Score);

    int scoreSizeLeft = MeasureText(scoreLeft, 20);

    DrawText(scoreLeft,
             (GetScreenWidth() / 2) - 10 - scoreSizeLeft,
             10, 20, LIGHTGRAY);

    const char* scoreRight =
        TextFormat("%d", data->player2.Score);

    DrawText(scoreRight,
             (GetScreenWidth() / 2) + 10,
             10, 20, LIGHTGRAY);

    const char* label = data->vsAI
    ? TextFormat("AI: %s | %s", levelNames[data->level], data->speedUp ? "SPEED UP" : "STEADY")
    : TextFormat("2 PLAYERS | %s", data->speedUp ? "SPEED UP" : "STEADY");

    DrawText(label, 10, GetScreenHeight() - 25, 16, GRAY);

    drawball(&data->Ball);
    Drawpad(&data->player1);
    Drawpad(&data->player2);

    if (data->serveTimer > 0)
    {
        DrawText("READY...",
                 GetScreenWidth() / 2 - 40,
                 GetScreenHeight() / 2 + 40,
                 20, WHITE);
    }

    EndDrawing();
}

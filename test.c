#include "raylib.h"

int main(void)
{
    InitWindow(400, 200, "music test");
    InitAudioDevice();
    Music m = LoadMusicStream("mainsong.ogg");
    PlayMusicStream(m);
    SetTargetFPS(60);
    while (!WindowShouldClose()) {
        UpdateMusicStream(m);
        BeginDrawing();
        ClearBackground(BLACK);
        DrawText(TextFormat("frames: %u  playing: %d", m.frameCount, IsMusicStreamPlaying(m)), 20, 80, 20, WHITE);
        EndDrawing();
    }
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
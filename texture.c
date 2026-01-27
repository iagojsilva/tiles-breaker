#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <raylib.h>

int main(){
    int screenWidth = 800;
    int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Texture");
    SetTargetFPS(60);

    const char *fileName = "breakout_pieces.png";
    
    Texture2D texture = LoadTexture(fileName);
    SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR); // Makes the texture smoother when upscaled

    Vector2   pos    = { 0, 0 };
    Rectangle source = { 47, 112, 64, 16 };
    Rectangle dest = { 0, 0, 80, 20 };

    while(!WindowShouldClose()){
        BeginDrawing();
        DrawTexturePro(texture, source, dest, pos, 0.0, WHITE);
        // DrawTextureRec(texture, source, pos, WHITE);
        ClearBackground(BLACK);
        EndDrawing();
    }    
    CloseWindow();
    return 0;
}

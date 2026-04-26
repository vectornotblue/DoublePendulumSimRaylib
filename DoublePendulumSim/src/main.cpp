#include <raylib.h>
#include <math.h>
const int WIDTH = 900;
const int HEIGHT = 600;

void draw_pendulum(float l, Vector2 startPos, float theta){
     
    Vector2 endPos = (Vector2){startPos.x + l*sinf(theta), startPos.y + l*cosf(theta)};
    DrawLineEx(startPos,endPos, 3, WHITE);
}

int main() 
{
    const Color darkGreen = {20, 160, 133, 255};
    
    constexpr int screenWidth = WIDTH;
    constexpr int screenHeight = HEIGHT;
    Vector2 startPos = (Vector2){.5*WIDTH,0};
    float theta = 0.0f;
    float lenght = 100.0f;
    InitWindow(screenWidth, screenHeight, "Double Pendulum Simulation Raylib");
    SetTargetFPS(60);
    
    while (!WindowShouldClose())
    {
        
        BeginDrawing();
            ClearBackground(BLACK);
            draw_pendulum(lenght, startPos, theta);
            
        EndDrawing();
    }
    
    CloseWindow();
}
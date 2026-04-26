#include <raylib.h>
#include <math.h>
#include <vector>
const int WIDTH = 1920;
const int HEIGHT = 1080;
const int ballRadius = 10;
bool isPaused;
Vector2 startPos = (Vector2){0.5f*WIDTH,0.5f*HEIGHT};
const float g = 9.81f;


class DoublePendulum {
public: 
    float length[2], mass[2], theta[2], theta_v[2];//first theta derivation, theta velocity
    float theta_a[2];//second theta derivation, theta acceleration
    DoublePendulum(float initAngle1, float initAngle2){
        length[0] = length[1] = 2.5f;
        mass[0] = mass[1] = 1.0f;
        theta[0] = initAngle1*DEG2RAD;
        theta[1] = initAngle2*DEG2RAD;
        theta_v[0] = theta_v[1] = 0.0f;
        theta_a[0] = theta_a[1] = 0.0f;
    }
    void draw_pendulum(){

        int scale = 100;
        Vector2 endPos = (Vector2){startPos.x + scale*length[0]*sinf(theta[0]), startPos.y + scale*length[0]*cosf(theta[0])};
        Vector2 endPos2 = (Vector2){endPos.x + scale*length[1]*sinf(theta[1]), endPos.y + scale*length[1]*cosf(theta[1])};
        DrawLineEx(startPos,endPos, 2, WHITE);
        DrawLineEx(endPos, endPos2, 2, WHITE);
        DrawCircle(endPos.x, endPos.y, ballRadius, BLUE);
        DrawCircle(endPos2.x, endPos2.y, ballRadius, BLUE);
        

    }

    void move_pendulum(float deltaTime){
        float num1 = -g * (2 * mass[0] + mass[1]) * sinf(theta[0]);
        float num2 = -mass[1] * g * sinf(theta[0]-2*theta[1]);
        float num3 = -2*sinf(theta[0]-theta[1])*mass[1]; 
        float num4 = pow(theta_v[1],2)*length[1] + pow(theta_v[0],2)*length[0]*cosf(theta[0]-theta[1]);
        float den = length[0]*(2*mass[0] + mass[1] - mass[1] * cosf(2*theta[0] - 2*theta[1]));
        theta_a[0] = (num1 + num2 + num3 * num4) / den;
        
        num1 = 2* sinf(theta[0]-theta[1]);
        num2 = pow(theta_v[0],2)*length[0]*(mass[0]+mass[1]);
        num3 = g * (mass[0]+ mass[1])*cosf(theta[0]);
        num4 = pow(theta_v[1],2)*length[1]*mass[1]*cosf(theta[0]-theta[1]);
        den = length[1]*(2*mass[0]+mass[1] -mass[1]*cosf(2*theta[0]-2*theta[1]));
        theta_a[1] = num1*(num2 + num3 + num4) / den;

        theta_v[0] += theta_a[0] * deltaTime; 
        theta[0] += theta_v[0] *deltaTime; 
        theta_v[1] += theta_a[1] * deltaTime; 
        theta[1] += theta_v[1] * deltaTime; 
    }    
    
};

int main() 
{
    constexpr int screenWidth = WIDTH;
    constexpr int screenHeight = HEIGHT;
    
    InitWindow(screenWidth, screenHeight, "Double Pendulum Simulation Raylib");
    SetTargetFPS(60);
    int pendAmount = 20;
    std::vector<DoublePendulum> pendulums;
    pendulums.reserve(pendAmount);
    float sAngle = 180.0f;
    float sAngleOffSet = 0.001f;
    for (int i = 0; i < pendAmount; i++){
        pendulums.emplace_back(sAngle, sAngle-i*sAngleOffSet-sAngleOffSet);
    }

    isPaused = true;
    
    while (!IsKeyPressed(KEY_SPACE) && !WindowShouldClose()){
        BeginDrawing();
            ClearBackground(BLACK);
            DrawText("Press SPACE to Start", 10, 10, 30, BLUE);            
        EndDrawing();
    }
    
    while (!WindowShouldClose())
    {     
        if(IsKeyPressed(KEY_SPACE)){
            isPaused = !isPaused;
        } 
        if(IsKeyPressed(KEY_R)){
            isPaused = false;
            pendulums.clear();
            for (int i = 0; i < pendAmount; i++){
                pendulums.emplace_back(sAngle, sAngle-i*sAngleOffSet-sAngleOffSet);
            }
        }
        float deltaTime =  GetFrameTime();
        BeginDrawing();
            ClearBackground(BLACK);
            DrawText("SPACE - Pause/Resume    R - Restart", 10,10,30,BLUE);
            for (auto& dp : pendulums){
                if(!isPaused){
                    dp.move_pendulum(deltaTime);
                }
                dp.draw_pendulum();
            }
        EndDrawing();
    }
    
    CloseWindow();
}
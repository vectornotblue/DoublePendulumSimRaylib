#include <raylib.h>
#include <math.h>
const int WIDTH = 900;
const int HEIGHT = 600;
const int ballRadius = 10;
float init_Angle[2] = {180, 179.999};
float length[2] = {1.0f, 1.0f};
float theta[2] = {init_Angle[0]*DEG2RAD, init_Angle[1]*DEG2RAD};
float theta_v[2] = {0.0f,0.0f}; //first theta derivation, theta velocity;
float theta_a[2] = {0.0f,0.0f}; //second theta derivation, theta acceleration;
float mass[2] = {1.0f, 1.0f};
const float g = 9.81f;

void draw_pendulum(Vector2 startPos, float theta, float theta2){
    int scale = 100;
    Vector2 endPos = (Vector2){startPos.x + scale*length[0]*sinf(theta), startPos.y + scale*length[0]*cosf(theta)};
    Vector2 endPos2 = (Vector2){endPos.x + scale*length[1]*sinf(theta2), endPos.y + scale*length[1]*cosf(theta2)};
    DrawLineEx(startPos,endPos, 2, WHITE);
    DrawLineEx(endPos, endPos2, 2, WHITE);
    DrawCircle(endPos.x, endPos.y, ballRadius, BLUE);
    DrawCircle(endPos2.x, endPos2.y, ballRadius, BLUE);
    

}

void move_pendulum(){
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

    float deltaTime =  GetFrameTime();
    theta_v[0] += theta_a[0] * deltaTime; 
    theta[0] += theta_v[0] *deltaTime; 
    theta_v[1] += theta_a[1] * deltaTime; 
    theta[1] += theta_v[1] * deltaTime; 

};

int main() 
{
    constexpr int screenWidth = WIDTH;
    constexpr int screenHeight = HEIGHT;
    Vector2 startPos = (Vector2){.5*WIDTH,.5*HEIGHT-50};
    
    InitWindow(screenWidth, screenHeight, "Double Pendulum Simulation Raylib");
    SetTargetFPS(60);
    
    while (!WindowShouldClose())
    {
        
        BeginDrawing();
            ClearBackground(BLACK);
            move_pendulum();
            draw_pendulum(startPos, theta[0], theta[1]);
            
        EndDrawing();
    }
    
    CloseWindow();
}
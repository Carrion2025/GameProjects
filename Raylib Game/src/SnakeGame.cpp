#include "raylib.h"
#include <vector>
#include <cstddef>


struct Segment {
    int x, y;
};

int main() {
    const int screenWidth = 600;
    const int screenHeight = 600;
    const int cellSize = 20;
    const int gridWidth = screenWidth / cellSize;
    const int gridHeight = screenHeight / cellSize;

    InitWindow(screenWidth, screenHeight, "Snake Game");
    SetTargetFPS(60);   

   
    std::vector<Segment> snake = { {gridWidth/2, gridHeight/2} };
    int dirX = 1, dirY = 0;  

    Segment food = {
    GetRandomValue(0, gridWidth - 1),
    GetRandomValue(0, gridHeight - 1)
};

    float moveTimer = 0.0f;
    float moveInterval = 0.15f;

    while (!WindowShouldClose()) {
    
        if (IsKeyPressed(KEY_UP) && dirY != 1) { dirX = 0; dirY = -1; }
        if (IsKeyPressed(KEY_DOWN) && dirY != -1) { dirX = 0; dirY =  1; }
        if (IsKeyPressed(KEY_LEFT) && dirX != 1) { dirX = -1; dirY = 0; }
        if (IsKeyPressed(KEY_RIGHT) && dirX != -1) { dirX = 1; dirY = 0; }

        bool collidedWithSelf = false;

    for (size_t i = 1; i < snake.size(); ++i) {
        if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
            collidedWithSelf = true;
            break;
        }
    }
    if (collidedWithSelf) {
            CloseWindow();
            return 0;
    }

        moveTimer += GetFrameTime();

        bool shouldMove = false;
        if (moveTimer >= moveInterval) {
            moveTimer = 0.0f;
            shouldMove = true;
        }
       
        if (shouldMove) {
            Segment newHead = snake[0];
            newHead.x += dirX;
            newHead.y += dirY;
    
    if (newHead.x < 0 || newHead.x >= gridWidth ||
    newHead.y < 0 || newHead.y >= gridHeight) {
        CloseWindow();
        return 0;
    }

    if (newHead.x < 0 || newHead.x >= gridWidth ||
        newHead.y < 0 || newHead.y >= gridHeight) {

    CloseWindow();
    return 0;
    }
        
        snake.insert(snake.begin(), newHead);
        if (newHead.x == food.x && newHead.y == food.y) {
            food.x = GetRandomValue(0, gridWidth - 1);
            food.y = GetRandomValue(0, gridHeight - 1);
        }
        else{
            snake.pop_back();
        }
    }
      
        BeginDrawing();
        ClearBackground(BLACK);

        DrawRectangle(food.x * cellSize, food.y * cellSize, cellSize, cellSize, RED);
       
        for (auto &s : snake) {
            DrawRectangle(s.x * cellSize, s.y * cellSize, cellSize, cellSize, GREEN);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}

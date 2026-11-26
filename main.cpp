#include <raylib.h>

int main() {
    const int screenWidth = 1600;
    const int screenHeight = 900;
    const float spriteScale = 2.0f;

    InitWindow(screenWidth, screenHeight, "Web Game");
    SetTargetFPS(60);

    // Tilemap
    Texture2D tilemapAsset = LoadTexture("resources/selected/tileset/Dungeon_Tileset.png");
    

    Vector2 playerPosition = { 400.0f, 300.0f };
    
    int radius = GetRandomValue(30, 50);
    double gravity = 2.0f;
    double yVel = 0.0;
    bool isGrounded = false;
    
    while(!WindowShouldClose()) {
        if (IsKeyDown(KEY_RIGHT)) playerPosition.x += 5.0f;
        if (IsKeyDown(KEY_LEFT)) playerPosition.x -= 5.0f;
        
        if (IsKeyDown(KEY_UP) && isGrounded) {
            yVel = -30.0f;
            radius = GetRandomValue(radius + 5, radius + 10);
        }

        yVel += gravity;
        playerPosition.y += yVel;

        if (playerPosition.y + radius >= screenHeight) {
            
            if (radius >= 20) {
                radius = GetRandomValue(radius - 10, radius - 5);
            }
            
            playerPosition.y = screenHeight - radius;
            yVel *= -0.9;
            isGrounded = true;
        } else {  
            isGrounded = false;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTextureEx(tilemapAsset, (Vector2){100.0f, 100.0f}, 0.0f, spriteScale, WHITE);
        DrawCircleV(playerPosition, radius, DARKBLUE);
        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

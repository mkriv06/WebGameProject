#include <raylib.h>
#include <vector>
#include <raymath.h>

const int SCREEN_WIDTH = 1600;
const int SCREEN_HEIGHT = 900;
const float SPRITE_SIZE = 16.0f;
const float SPRITE_SCALE = 4.0f;

const char* TILEMAP_PATH = "resources/selected/tileset/Dungeon_Tileset.png";
Texture2D tilemapAsset;
int tilemapColumns;

const char* PLAYER_PATH = "resources/selected/characters/Dungeon_Character_2.png";
const float PLAYER_SPEED = 300.0f;
Texture2D playerAsset;
int playerColumns;

enum Tiles {
    TILE_WALL_RIGHT = 0,
    TILE_WALL_TOP = 1,
    TILE_WALL_LEFT = 5,
    TILE_WALL_BOTTOM = 41,
    TILE_FLOOR = 6,  
};

bool isTileSolid(int tileIndex) {
    switch (tileIndex) {
        case TILE_WALL_RIGHT:
        case TILE_WALL_TOP:
        case TILE_WALL_LEFT:
        case TILE_WALL_BOTTOM:
            return true;
        default:
            return false;
    }
}

Rectangle getSpriteRect(int index, int columns) {
        float x = float(index % columns) * SPRITE_SIZE;
        float y = float(index / columns) * SPRITE_SIZE;
        return Rectangle{ x, y, SPRITE_SIZE, SPRITE_SIZE };
}

struct Tilemap {
    int width, height;
    std::vector<int> tiles;
    
    int getTile(int x, int y) {
        if (x < 0 || x >= width || y < 0 || y >= height) return -1;
        return tiles[y * width + x];
    }
};

void drawTilemap(Tilemap& tilemap, Vector2 position) {
    for (int y = 0; y < tilemap.height; y++) {
        for (int x = 0; x < tilemap.width; x++) {
            int tileIndex = tilemap.getTile(x, y);
            if (tileIndex >= 0) {
                Rectangle sourceRect = getSpriteRect(tileIndex, tilemapColumns);
                Vector2 drawPos = { position.x + x * SPRITE_SIZE * SPRITE_SCALE, position.y + y * SPRITE_SIZE * SPRITE_SCALE };
                DrawTexturePro(tilemapAsset, sourceRect, Rectangle{ drawPos.x, drawPos.y, SPRITE_SIZE * SPRITE_SCALE, SPRITE_SIZE * SPRITE_SCALE }, Vector2{0, 0}, 0.0f, WHITE);
            }
        }
    }
}

void drawPlayer(Vector2 position, int frame, bool facingRight) {
    Rectangle src = getSpriteRect(frame, playerColumns);
    if (!facingRight) src.width = -src.width;
    Rectangle dst = { position.x, position.y, SPRITE_SIZE * SPRITE_SCALE, SPRITE_SIZE * SPRITE_SCALE };
    DrawTexturePro(playerAsset, src, dst, Vector2{0, 0}, 0.0f, WHITE);
}

void generateStage(Tilemap& tilemap) {
    for (int i = 0; i < tilemap.width * tilemap.height; i++) {
        tilemap.tiles.push_back(TILE_FLOOR);
    }

    for (int x = 0; x < tilemap.width; x++) {
        tilemap.tiles[x] = TILE_WALL_TOP;
        tilemap.tiles[(tilemap.height - 1) * tilemap.width + x] = TILE_WALL_BOTTOM;
    }

    for (int y = 0; y < tilemap.height; y++) {
        tilemap.tiles[y * tilemap.width] = TILE_WALL_RIGHT;
        tilemap.tiles[y * tilemap.width + (tilemap.width - 1)] = TILE_WALL_LEFT;
    }
}

int main() {
    
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Web Game");
    SetTargetFPS(60);

    tilemapAsset = LoadTexture(TILEMAP_PATH);
    tilemapColumns = tilemapAsset.width / SPRITE_SIZE;

    playerAsset = LoadTexture(PLAYER_PATH);
    playerColumns = playerAsset.width / SPRITE_SIZE;

    // Tilemap
    
    Tilemap tilemap;
    tilemap.width = 10;
    tilemap.height = 10;

    generateStage(tilemap);


    // Player
    
    Vector2 playerPos = { 400.0f, 300.0f };
    int playerFrame = 0;
    bool facingRight = true;

    // Game loop

    while(!WindowShouldClose()) {

        Vector2 playerDirection = {0.0f, 0.0f};

        if (IsKeyDown(KEY_RIGHT)) playerDirection.x += 1.0f;
        if (IsKeyDown(KEY_LEFT)) playerDirection.x -= 1.0f;
        if (IsKeyDown(KEY_UP)) playerDirection.y -= 1.0f;
        if (IsKeyDown(KEY_DOWN)) playerDirection.y += 1.0f;

        if (playerDirection.x < 0) facingRight = false;
        else if (playerDirection.x > 0) facingRight = true;

        playerPos += Vector2Normalize(playerDirection) * PLAYER_SPEED * GetFrameTime();

        BeginDrawing();

        ClearBackground(RAYWHITE);

        drawTilemap(tilemap, Vector2{100.0f, 100.0f});
        drawPlayer(playerPos, playerFrame, facingRight);
        
        
        EndDrawing();
    }

    UnloadTexture(tilemapAsset);
    UnloadTexture(playerAsset);

    CloseWindow();
    return 0;
}

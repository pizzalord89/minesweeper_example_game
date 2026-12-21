#include "raylib.h"
#include <ctime>
#include <cstdlib>
#define MAP_WIDTH 25
#define MAP_HEIGHT 25
struct Tile { //so i dont have to do the math every time i want to get the tile coordinates
    int x;
    int y;
};

Tile WorldToTile(float x, float y, int tile_size)
{
    Tile tile;
    tile.x = x / tile_size;
    tile.y = y / tile_size;
    return tile;
}
bool gameover = false;
bool win = false;

struct Cell{
    bool mine;
    bool revealed;
    int adjacentMines;
    bool flagged;

    Cell(){
        mine = (rand() % 100 < 100);
        revealed = false;
        adjacentMines = 0;
        flagged = false;
        
    }
    ~Cell() {
    }
};
void CalculateAdjacentMines(Cell map[MAP_HEIGHT][MAP_WIDTH]){
    for(int y = 0; y < MAP_HEIGHT; y++){
        for (int x = 0; x < MAP_WIDTH; x++){
            if (map[y][x].mine){
                continue;
            }
                

            map[y][x].adjacentMines = 0;

            for (int ny = y - 1; ny <= y + 1; ny++){   //go from the cell above to the cell below exmpe (4,4)(5,4)(6,4)(4,5)....
                for (int nx = x - 1; nx <= x + 1; nx++){ //go from the cell to the left to righht
                    if (nx < 0 || nx >= MAP_WIDTH || ny < 0 || ny >= MAP_HEIGHT){
                            continue;
                    }
                        

                    if (nx == x && ny == y){
                        continue;
                    }
                        

                    if (map[ny][nx].mine){
                        map[y][x].adjacentMines++;
                    }
                        
        }
        }
        }
    }
}
void RevealCell(Cell map[MAP_HEIGHT][MAP_WIDTH], int x, int y){
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT){
            return;
    }
    if (map[y][x].revealed){
            return;
    }
    if (map[y][x].mine){
        return;
    }
    map[y][x].revealed = true;
    if (map[y][x].adjacentMines > 0){
        return;
    }
    for (int ny = y - 1; ny <= y + 1; ny++){
    for (int nx = x - 1; nx <= x + 1; nx++){
        RevealCell(map, nx, ny);
        }
    }
}
bool checkwin(Cell map[MAP_HEIGHT][MAP_WIDTH]){
    for (int y = 0; y < MAP_HEIGHT; y++){
        for (int x = 0; x < MAP_WIDTH; x++){
            if (!map[y][x].mine && !map[y][x].revealed){
                return false;
            }
        }
    }

    return true;
}

int main()
{
    // Settings
    srand(time(NULL));
    int TILE_SIZE = 32;

    float worldWidth = MAP_WIDTH * TILE_SIZE;
    float worldHeight = MAP_HEIGHT * TILE_SIZE;

    int GUI_TOP = GetScreenHeight() * 0.10f;

    //map
    Cell map[25][25] = {};
    CalculateAdjacentMines(map);


    InitWindow(1600, 800, "20/20 c++ project o algo");

    Texture2D cellTexture = LoadTexture("sprites/cell.png");
    Texture2D revealedTexture = LoadTexture("sprites/open_cell.png");
    Texture2D bombTexture = LoadTexture("sprites/bomb.png");
    Texture2D flagTexture = LoadTexture("sprites/flag.png");
    Texture2D winImage = LoadTexture("images/winimage.png");
    Texture2D gameOverImage = LoadTexture("images/gameover.png");

    Camera2D camera = { 0 };
    camera.target = { worldWidth / 2.0f, worldHeight / 2.0f };
    camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    camera.rotation = 0;
    camera.zoom = 1.0f;

    float halfViewWidth = GetScreenWidth() / (2.0f * camera.zoom);
    float halfViewHeight = GetScreenHeight() / (2.0f * camera.zoom);
    

    while (!WindowShouldClose())
    {
        if(gameover == true){
            
                    BeginDrawing();
            ClearBackground(BLACK);

            DrawTexturePro(
                gameOverImage,
                { 0, 0, (float)gameOverImage.width, (float)gameOverImage.height }, //what part of the iamge to draw
                { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() }, //where to draw and how big
                { 0, 0 }, //rotation , (useless here)
                0, //rotation but in like on point (useless here)
                WHITE
            );
            EndDrawing();
    }
    else if(win == true){
            
                    BeginDrawing();
            ClearBackground(BLACK);

            DrawTexturePro(
                winImage,
                { 0, 0, (float)winImage.width, (float)winImage.height },
                { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() },
                { 0, 0 },
                0,
                WHITE
            );
            EndDrawing();
    }
    else{
        // Mouse coordinates
        Vector2 mouseWorld = GetScreenToWorld2D(GetMousePosition(), camera); //get the mouse position in the world coordinates
        Tile mouseTile = WorldToTile(mouseWorld.x, mouseWorld.y, TILE_SIZE); //convert it to tile coordinates

        // Zoom
        camera.zoom += GetMouseWheelMove() * 0.1f;

        if (camera.zoom > 5.0f)
            camera.zoom = 5.0f;
        else if (camera.zoom < 0.5f)
            camera.zoom = 0.5f;

        // useless but i will leave it here for now
        halfViewWidth = GetScreenWidth() / (2.0f * camera.zoom);
        halfViewHeight = GetScreenHeight() / (2.0f * camera.zoom);

        //movy the camera mousy
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
        {
            camera.target = mouseWorld;
            //why i am doing this project ?

        }

        // Cell selection
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            if (mouseTile.x >= 0 && mouseTile.x < MAP_WIDTH && mouseTile.y >= 0 && mouseTile.y < MAP_HEIGHT){
                    if (map[mouseTile.y][mouseTile.x].mine && !map[mouseTile.y][mouseTile.x].flagged ){
                     gameover = true;
            }
                    else if (!map[mouseTile.y][mouseTile.x].revealed && !map[mouseTile.y][mouseTile.x].flagged){
                     RevealCell(map, mouseTile.x, mouseTile.y);
            }
        }
        if (checkwin(map)){
             win= true;
        }
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)) {
            if(!map[mouseTile.y][mouseTile.x].revealed){
            if(map[mouseTile.y][mouseTile.x].flagged) {
            map[mouseTile.y][mouseTile.x].flagged = false;
             }
            else {
            map[mouseTile.y][mouseTile.x].flagged = true;
        }
            }
        }


        // Rendering aka drawing stuff screen
        BeginDrawing();
        ClearBackground(BLACK);

        BeginMode2D(camera);

        // Draw grid
                for (int y = 0; y < MAP_HEIGHT; y++){
                    for (int x = 0; x < MAP_WIDTH; x++){
                         if (!map[y][x].revealed){
                                DrawTexture(cellTexture, x * TILE_SIZE, y * TILE_SIZE, WHITE);
                            }
                         else if(map[y][x].revealed && map[y][x].adjacentMines > 0 && !map[y][x].mine){
                            DrawTexture(revealedTexture, x * TILE_SIZE, y * TILE_SIZE, WHITE);
                            DrawText(TextFormat("%d", map[y][x].adjacentMines), x * TILE_SIZE + 8, y * TILE_SIZE + 5, 22, BLUE); //22 being font size

                         }
                         else if(map[y][x].revealed && map[y][x].mine){
                            DrawTexture(revealedTexture, x * TILE_SIZE, y * TILE_SIZE, WHITE);
                            DrawTexture(bombTexture, x * TILE_SIZE, y * TILE_SIZE, WHITE);
                         }

                         else{
                                DrawTexture(revealedTexture, x * TILE_SIZE, y * TILE_SIZE, WHITE);
                            }
                          if(!map[y][x].revealed && map[y][x].flagged){
                            DrawTexture(flagTexture, x * TILE_SIZE, y * TILE_SIZE, WHITE);
                         }
                    }
                }

            
        

        EndMode2D();


        DrawRectangle(0, 0, GetScreenWidth(), GUI_TOP, DARKGRAY);
        DrawText("MINESWEEPER", 20, 20, 30, WHITE);

        EndDrawing();
        }
  
    }
    UnloadTexture(cellTexture);
    CloseWindow();
    return 0;
}
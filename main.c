#include <stdio.h>
#include <unistd.h>
#include <raylib.h>

int windowWidth = 800;
int windowHeight = 600;

typedef struct {
    int radius, x, y, speed, dy;
} ball;

typedef struct {
    int x, y, width, height;
    bool hit;
} tile;

typedef struct {
    int x, y, width, height;
} paddle;

void SetTiles(tile tiles[]){
    int spacing = 10;
    int x = 20;
    int y = 10;
    int width = 60;
    int height = 20;
    int tilesArea = windowHeight - 400;
    int index = 0;
    while (height <= tilesArea - y){
        while (width <= windowWidth - x) {
            tile t;
            t.x = x;
            t.y = y;
            t.width = width;
            t.height = height;
            t.hit = false;
            tiles[index] = t;
            x = x + width + spacing; 
            index++;
        }
        y = y + height + spacing;
        x = 20;
    }
    return;
}

void SetBall(ball *b){
    int radius = 8;
    int speed = 2;
    int dy = 1;
    int x = (windowWidth / 2) - radius;
    int y = (windowHeight / 2) - radius;
    b->x = x;
    b->y = y;
    b->radius = radius;
    b->speed = speed;
    b->dy = dy;
}

void SetPaddle(paddle *p){
    int width = 80;
    int height = 20;
    int x = (windowWidth / 2) - (width / 2);
    int y = windowHeight - 50;
    p->x = x;
    p->y = y;
    p->width = width;
    p->height = height;
}

void DrawElementBall(ball b){
    DrawCircle(b.x, b.y, b.radius, MAROON);
}

void DrawElementTiles(tile tiles[], size_t size){
    for (int i = 0; i <= size; i++) {
        tile t = tiles[i];
        if (t.hit == true) {
            continue;
        }
        DrawRectangle(t.x, t.y, t.width, t.height, BLUE);
    }
}

void DrawElementPaddle(paddle p){
    DrawRectangle(p.x, p.y, p.width, p.height, BEIGE);
}

void ListenMouse(paddle *p, int mouseX){
    p->x = mouseX;
}

void BallMove(ball *b) {
    b->y = b->y + (b->speed*b->dy);
}

bool isPaddleCollision(ball b, paddle p) {
    int ballEdgeX = b.x + b.radius;
    int ballEdgeY = b.y + b.radius;

    if (
            ballEdgeX >= p.x && ballEdgeX <= p.x+p.width &&
            ballEdgeY >= p.y && ballEdgeY <= p.y+p.height
       )
    {
        printf("paddleX: %d, paddleY: %d, circleX: %d, circleY: %d\n", p.x, p.y, b.x, b.y);
        return true;
    }
    return false;
}

bool isTileCollision(ball b, tile t) {
    int ballEdgeX = b.x + b.radius;
    int ballEdgeY = b.y + b.radius;

    if (
            ballEdgeX >= t.x && ballEdgeX <= t.x+t.width &&
            ballEdgeY >= t.y && ballEdgeY <= t.y+t.height
       )
    {
        printf("tileX: %d, tileY: %d, circleX: %d, circleY: %d\n", t.x, t.y, b.x, b.y);
        return true;
    }
    return false;
}

int CheckCollision(ball *b, paddle p, tile tiles[], size_t size) {
    if (isPaddleCollision(*b, p)){
        b->dy = -1;
    }

    for (int i = 0; i <= size; i++){
        tile t = tiles[i];
        if (isTileCollision(*b, t) && t.hit == false){
            b->dy = 1;
            b->speed = b->speed + 1;
            t.hit = true;
            tiles[i] = t;
        }
    }
}

int main(){
    InitWindow(windowWidth, windowHeight, "Tile Breaker");

    int tilesAmount = 66;
    tile tiles[tilesAmount]; 
    SetTiles(tiles);

    paddle p;
    SetPaddle(&p);

    ball b;
    SetBall(&b);

    while(!WindowShouldClose()){
        usleep(16.666 * 1000);
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawElementTiles(tiles, tilesAmount);
            DrawElementPaddle(p);
            DrawElementBall(b);
            ListenMouse(&p, GetMouseX());
            BallMove(&b);
            CheckCollision(&b, p, tiles, tilesAmount);
        EndDrawing();
    }    
    CloseWindow();
    return 0;
}

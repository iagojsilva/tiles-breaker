#include <stdio.h>
#include <raylib.h>

int windowWidth = 800;
int windowHeight = 600;

typedef enum {
    Tile, Paddle
} elementType;

typedef struct {
  elementType type;
  int x, y, width, height;
} element; 

void SetTiles(element elements[]){
    int spacing = 10;
    int x = 20;
    int y = 10;
    int width = 60;
    int height = 20;
    int tilesArea = windowHeight - 400;
    int index = 0;
    while (height <= tilesArea - y){
        while (width <= windowWidth - x) {
            element el;
            el.x = x;
            el.y = y;
            el.width = width;
            el.height = height;
            el.type = Tile;
            elements[index] = el;
            x = x + width + spacing; 
            index++;
        }
        y = y + height + spacing;
        x = 20;
    }
    return;
}

void drawBall(){
    int width = 80;
    int height = 20;
    int x = (windowWidth / 2) - (width / 2);
    int y = windowHeight - 50;
    DrawRectangle(x, y, width, height, LIGHTGRAY);
}

void SetPaddle(element elements[], int index){
    int width = 80;
    int height = 20;
    int x = (windowWidth / 2) - (width / 2);
    int y = windowHeight - 50;
    element el;
    el.x = x;
    el.y = y;
    el.width = width;
    el.height = height;
    el.type = Paddle;
    elements[index] = el;
}

void watchHanger(){
    int mouseX = 0;

    for(;;) {
        mouseX = GetMouseX();
    }
}

void drawElements(element el[], size_t size){
    for (int i = 0; i <= size; i++) {
        switch (el[i].type) {
            case Tile: 
                DrawRectangle(el[i].x, el[i].y, el[i].width, el[i].height, LIGHTGRAY);
            case Paddle: 
                DrawRectangle(el[i].x, el[i].y, el[i].width, el[i].height, LIGHTGRAY);
        }
    }
}

void printArray(element elements[], size_t size) {
    printf("Array Size: %zu\n", size);

    for(int i = 0; i <= size; i++) {
        printf("Type: %d, ", elements[i].type);
        printf("Width: %d, ", elements[i].width);
        printf("Height: %d, ", elements[i].height);
        printf("X: %d, ", elements[i].x);
        printf("Y: %d\n", elements[i].y);
    }
}

int main(){
    InitWindow(windowWidth, windowHeight, "Tile Breaker");

    int tiles = 65;
    int paddle = 1;
    int qtd = 65 + 1;
    element elements[qtd]; 
    SetTiles(elements);
    SetPaddle(elements, tiles+paddle);

    size_t size = sizeof(elements) / sizeof(elements[0]);
    printArray(elements, size);

    while(!WindowShouldClose()){
        BeginDrawing();
            ClearBackground(RAYWHITE);
            drawElements(elements, size);
        EndDrawing();
    }    
    CloseWindow();
    return 0;
}

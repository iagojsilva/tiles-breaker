#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <raylib.h>
#include <assert.h>

typedef enum {
    HIT_NONE,
    HIT_LEFT,
    HIT_RIGHT,
    HIT_TOP,
    HIT_BOTTOM
} HitDirection;

typedef enum {
    POWER_NONE,
    POWER_PIERCING,
} Power;

typedef struct {
    Power power;
    bool gone;
    int x;
    int y;
    int width;
    int height;
} DroppedPower;

typedef struct {
    DroppedPower *items;
    size_t count;
    size_t capacity;
} Powers;

typedef struct {
    int radius, x, y, dy, dx;
    float speedX, speedY;
} Ball;

typedef struct {
    int x, y, width, height;
    bool hit;
    Power power;
} Tile;

typedef struct {
    Tile *items;
    size_t count;
    size_t hit_count;
    size_t capacity;
} Tiles;

typedef struct {
    int x, y, width, height;
} Paddle;


const char *MUSIC_BG = "assets/night_night.ogg";
const char *TEXTURE_BREAKOUT = "assets/more_breakout_pieces.png";
const char *TEXTURE_POWERS_UPS = "assets/breakout_custom.png";
const char *TEXTURE_BG = "assets/background.jpg";
const char *TEXTURE_BG_MENU_SCREEN = "assets/background-menu.png";
const char *TEXTURE_START_BUTTON = "assets/buttons.png";

int screenWidth = 600;
int screenHeight = 800;

bool gameStarted = false;
int currentPhase = 0;
bool piercing = false;

Texture2D texture;
Texture2D bgtexture;
Texture2D bgMenuTexture;
Texture2D powerTexture;
Texture2D button;

Tiles tiles = {0};
Powers powers = {0};
Paddle paddle;
Ball ball;

void reverse_direction_ball_x(Ball *b) {
   b->dx = b->dx * -1;
}

void reverse_direction_ball_y(Ball *b) {
   b->dy = b->dy * -1;
}

void printTile(Tile t) {
    printf("x: %d, y: %d, width: %d, height: %d\n", t.x, t.y, t.width, t.height);
}

void printTiles(Tiles ts) {
    printf("printing tiles...\n");
    printf("count: %ld\n", ts.count);

    for (int i = 0; i < ts.count; i++) {
        printTile(ts.items[i]);
    }
}

#define da_append(ts, t)\
    do { \
        if (ts->count >= ts->capacity) {\
            if (ts->capacity == 0) ts->capacity = 256;\
            else ts->capacity *= 2;\
            ts->items = realloc(ts->items, ts->capacity*sizeof(*ts->items));\
        }\
        ts->items[ts->count++] = t;\
    } while(0);

void drop_powers(Powers *ps, Tile t) {
    printf("dropping power\n");
    DroppedPower power = {};
    power.power = t.power;
    power.width = 20;
    power.height = 20;
    power.x = t.x + ((t.width/2) - power.width/2);
    power.y = t.y;
    power.gone = false;
    da_append(ps, power);
}


void SetTiles(){
    Tiles *tilesPtr = &tiles;
    int x = 0;
    int y = 80;
    int width = 65;
    int qtd = screenWidth / width;
    int height = 25;
    int tilesArea = screenHeight - 200;
    int maxPowers = 5;
    int currentPowers = 0;

    int rowCount = 0;
    while (height <= tilesArea - y){
        while (rowCount < qtd) {
            Tile t;
            t.x = x; 
            t.y = y;
            t.width = width;
            t.height = height;
            t.hit = false;

            int r = rand() % 2;
            int r1 = rand() % 2;
            if (r == 0 && r1 == 1 && currentPowers < maxPowers) {
                t.power = POWER_PIERCING;
                currentPowers += 1;
            } else {
                t.power = POWER_NONE;
            }
            da_append(tilesPtr, t);
            x = x + width;
            rowCount += 1;
        }
        y = y + height;
        x = 0;
        rowCount = 0;
    }
    return;
}

void SetBall(){
    Ball *ballPtr = &ball;
    int radius = 8;
    int speed = 7;
    int x = paddle.x + paddle.width/2;
    int y = paddle.y - (radius * 2);
    ballPtr->x = x;
    ballPtr->y = y;
    ballPtr->radius = radius;
    ballPtr->speedY = speed;
    ballPtr->speedX = 4.0;
    ballPtr->dy = -1;
    ballPtr->dx = 1;
}

void SetPaddle(){
    Paddle *paddlePtr = &paddle;
    int width = 100;
    int height = 20;
    int x = (screenWidth/ 2) - (width / 2);
    int y = screenHeight - 50;
    paddlePtr->x = x;
    paddlePtr->y = y;
    paddlePtr->width = width;
    paddlePtr->height = height;
}

void DrawElementBall(){
    Vector2   pos    = { 0, 0 };
    Rectangle source = { 16, 368, 16, 16 };
    Rectangle dest = { ball.x, ball.y, ball.radius*2, ball.radius*2 };

    DrawTexturePro(texture, source, dest, pos, 0.0, WHITE);
}

void DrawElementPower(){
    if (powers.count <= 0) return;
    for (size_t i = 0; i <= powers.count; i++) {
        DroppedPower power = powers.items[i];
        if (power.gone) continue;
        switch (power.power) {
            case POWER_PIERCING: {
                Rectangle source = { 128, 0, 16, 16 };
                Vector2   pos    = { 0, 0 };
                Rectangle dest = { power.x, power.y, power.width, power.height};

                DrawTexturePro(powerTexture, source, dest, pos, 0.0, WHITE);
            }
            case POWER_NONE:
                continue;
        }
    }
}

void DrawElementTiles(){
    assert(tiles.count > 0);
    for (int i = 0; i <= tiles.count; i++) {
        Tile t = tiles.items[i];
        if (t.hit == true) {
            continue;
        }
        Rectangle source = { 496, 336, 48, 16 };
        if (true){ // if (t.power == POWER_NONE) {
            source.x = 496;
            source.y = 304;
        }
        Vector2   pos    = { 0, 0 };
        Rectangle dest = { t.x, t.y, t.width, t.height };

        DrawTexturePro(texture, source, dest, pos, 0.0, WHITE);
    }
}

void DrawElementPaddle(){
    Vector2   pos    = { 0, 0 };
    Rectangle source = { 400, 464, 48, 16 };
    Rectangle dest = { paddle.x, paddle.y, paddle.width, paddle.height };

    DrawTexturePro(texture, source, dest, pos, 0.0, WHITE);
}

void ListenMouse(int mouseX){
    Paddle *paddlePtr = &paddle;
    Ball *ballPtr = &ball;
    int endOfScreen = screenWidth - paddlePtr->width;
    if (mouseX >= endOfScreen) {
        printf("log 1\n");
        printf("mouseX: %d\n", mouseX);
        paddlePtr->x = endOfScreen;
        if (gameStarted == false) {
            ballPtr->x = paddlePtr->x + (paddlePtr->width/2) - ballPtr->radius;
        }
        return;
    }
    if (mouseX <= 0) {
        paddlePtr->x = 0;
        if (gameStarted == false) {
            ballPtr->x = (paddlePtr->width/2) - ballPtr->radius;
        }
        return;
    }
    paddlePtr->x = mouseX;
    if (gameStarted == false) {
        ballPtr->x = mouseX + (paddlePtr->width/2) - ballPtr->radius;
    }
}

void PowerMove() {
    Powers *powerPtr = &powers;
    if (powerPtr->count <= 0) return;
    for (size_t i = 0; i <= powerPtr->count; i++) {
        DroppedPower power = powerPtr->items[i];
        if (power.gone) continue;
        if (power.y > screenHeight) {
            power.gone = true;
            powerPtr->items[i] = power;
            continue;
        }
        power.y += 4;
        powerPtr->items[i] = power;
    }
}

void BallMove() {
    Ball *ballPtr = &ball;
    int y = ballPtr->y + (ballPtr->speedY*ballPtr->dy);
    int x = ballPtr->x + (ballPtr->speedX*ballPtr->dx);
    int d = ballPtr->radius*2;
    // Making sure the ball does not go out of the playable area. Not even for 1 pixel.
    
    if (y >= screenHeight - d) {
        printf("game over\n");
        exit(1);
    } 

    if (y <= 0) {
        ballPtr->y = 0;
        reverse_direction_ball_y(ballPtr);  
    } else {
        ballPtr->y = y;
    }


    if (x > (screenWidth - d)) {
        ballPtr->x = screenWidth - d;
        reverse_direction_ball_x(ballPtr);  
    } else if (x <= 0){
        ballPtr->x = 0;
        reverse_direction_ball_x(ballPtr);  
    } else {
        ballPtr->x = x;
    }
}

bool isPaddleCollision(Ball b, Paddle p) {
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

bool isPowerCollision(Powers *ps, Paddle p) {
    if (ps->count <= 0) return false;
    bool collision = false;
    for (size_t i = 0; i <= ps->count; i++) {
        DroppedPower power = ps->items[i];
        if (power.gone) {
            // printf("power is gone\n");
            continue;
        };
        // printf("not, p.x: %d, p.y: %d, pa.x: %d, pa.y: %d\n", power.x, power.y, p.x, p.y);
        if (power.x >= p.x && power.x <= p.x + p.width && power.y >= p.y && power.y <= p.y + p.height) {
            printf("power collision happened, p.x: %d, p.y: %d, pa.x: %d, pa.y: %d\n", power.x, power.y, p.x, p.y);
            power.gone = true;
            collision = true;
            ps->items[i] = power;
        }
    }
    return collision;
}

int clamp(int value, int min, int max) {
    if (value < min) {
        return min;
    }
    if (value > max) {
        return max;
    }
    return value;
}

double min(double a, double b) {
    if (a > b) {
        return b; 
    }
    return a;
}

int minp(int a, int b, int c, int d) {
    if (a < b && a < c && a < d) {
        return a;
    }
    if (b < a && b < c && b < d) {
        return b;
    }
    if (c < a && c < b && c < d) {
        return c;
    }
    return d;
}

HitDirection isTileCollision(Ball b, Tile t) {
    int ballEdgeX = b.x;
    int ballEdgeY = b.y;
    int closestX = clamp(b.x, t.x, t.x + t.width);
    int closestY = clamp(b.y, t.y, t.y + t.height);
    int dx = b.x - closestX;
    int dy = b.y - closestY;

    HitDirection hit = HIT_NONE;
    if ((dx*dx) + (dy*dy) <= b.radius*b.radius && t.hit == false) {
        if (abs(dx) > abs(dy)) {
            if (dx > 0) {
                printf("HIT_LEFT\n");
                hit = HIT_LEFT;
            }
            else {
                printf("HIT_RIGHT\n");
                hit = HIT_RIGHT;
            }
        } else {
            if (dy > 0) {
                printf("HIT_TOP\n");
                hit = HIT_TOP;    // ball is above tile
            }
            else {
                printf("HIT_BOTTOM\n");
                hit = HIT_BOTTOM; // ball is below tile
            }
        }
    }
    return hit;
}


bool isBetween(int target, int boundA, int boundB) {
    return target > boundA && target < boundB;
}

void CheckCollision() {
    Ball *ballPtr = &ball;
    Powers *powersPtr = &powers;
    // Check for collision with the paddle
    if (isPaddleCollision(*ballPtr, paddle)){
        int paddleHit = (ballPtr->x + ballPtr->radius*2) - paddle.x;
        int delta = paddleHit - paddle.width/2;
        int isMiddleHit = (delta >= -10 && delta <= 10);
        int isLeftHit = delta < -10;
        int isRightHit = delta > 10;

        if (delta < 0) {
            delta = delta * -1;
        }

        if (isLeftHit){
            ballPtr->dx = -1;
        }
        if (isRightHit){
            ballPtr->dx = 1;
        }
        float speed = min(3.0 + (delta * .05), 4.5);
        if (isMiddleHit) {
            speed = (delta * .2);
            ballPtr->dx = -1;
        } 

        ballPtr->speedX = speed;
        ballPtr->dy = -1;
    }

    // Check for collision with the tiles
    for (int i = 0; i < tiles.count; i++){
        Tile t = tiles.items[i];
        HitDirection hit_direction = isTileCollision(*ballPtr, t);

        if (hit_direction != HIT_NONE && t.hit == false){
             if (t.power != POWER_NONE) {
                 drop_powers(powersPtr, t);
            };
            if (piercing == false) {
                switch (hit_direction) {
                    case HIT_NONE:
                        reverse_direction_ball_y(ballPtr);
                        break;
                    case HIT_LEFT:
                        reverse_direction_ball_x(ballPtr);
                        break;
                    case HIT_RIGHT:
                        reverse_direction_ball_x(ballPtr);
                        break;
                    case HIT_TOP:
                        reverse_direction_ball_y(ballPtr);
                        break;
                    case HIT_BOTTOM:
                        reverse_direction_ball_y(ballPtr);
                        break;
                }
            }
            t.hit = true;
            tiles.hit_count += 1;
            if (tiles.hit_count == tiles.count) {
                printf("you won\n");
                exit(0);
            }
            tiles.items[i] = t;
        }
    }

    if (isPowerCollision(powersPtr, paddle)) {
        if (piercing == false) {
            piercing = true;
            ballPtr->speedY += 4;
        }
    }
}


void DrawBackgroundMenuTexture() {
    if (bgMenuTexture.width == 0) {
        bgMenuTexture = LoadTexture(TEXTURE_BG_MENU_SCREEN);
        SetTextureFilter(bgMenuTexture, TEXTURE_FILTER_BILINEAR); // Makes the texture smoother when upscaled
    }

    Vector2   pos    = { 0, 0 };
    Rectangle source = { 0, 0, 1024, 1536 };
    Rectangle dest = { 0, 0, screenWidth, screenHeight };
    DrawTexturePro(bgMenuTexture, source, dest, pos, 0.0, ColorAlpha(WHITE, .9));
}

void DrawBackgroundTexture() {
    if (bgtexture.width == 0) {
        bgtexture = LoadTexture(TEXTURE_BG);
        SetTextureFilter(bgtexture, TEXTURE_FILTER_BILINEAR); // Makes the texture smoother when upscaled
    }

    Vector2   pos    = { 0, 0 };
    Rectangle source = { 0, 0, 640, 320 };
    Rectangle dest = { 0, 0, screenWidth, screenHeight };
    DrawTexturePro(bgtexture, source, dest, pos, 0.0, ColorAlpha(WHITE, .9));
}

bool isFirstPaint = true;

void DrawPhase() {
    if (isFirstPaint){
        texture = LoadTexture(TEXTURE_BREAKOUT);
        printf("here\n");
        SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR); // Makes the texture smoother when upscaled

        powerTexture = LoadTexture(TEXTURE_POWERS_UPS);
        SetTextureFilter(powerTexture, TEXTURE_FILTER_BILINEAR); // Makes the texture smoother when upscaled

        SetTiles();
        SetPaddle();
        SetBall();
        HideCursor();
    }


    // UpdateMusicStream(music);
    ClearBackground(GRAY);
    DrawBackgroundTexture();

    Color color = { 0, 0, 0, 100};
    Rectangle rec = {0, 0, screenWidth, screenHeight};
    DrawRectangleRec(rec, color);
    DrawElementTiles();
    DrawElementPaddle();
    DrawElementBall();
    DrawElementPower();
    ListenMouse(GetMouseX());
    if (gameStarted == false) {
        if (IsMouseButtonPressed(0)){
            gameStarted = true;
        }
    } else {
        BallMove();
        PowerMove();
        CheckCollision();
    }
    isFirstPaint = false;
}

void DrawStartButton() {
    Rectangle sourceStartButtonRegular = { 203, 97, 623, 148 };
    Rectangle sourceStartButtonHover   = { 177, 308, 671, 150 };

    int buttonWidth = 200;
    int buttonHeight = 50;
    int x = (screenWidth / 2) - (buttonWidth/2);
    int y = (screenHeight / 2) - (buttonHeight/2);
    Rectangle startButtonDest = { x, y, buttonWidth, buttonHeight };
    Vector2 startButtonPos = { 0, 0 };
    Vector2 mousePos = GetMousePosition();

    if (CheckCollisionPointRec(mousePos, startButtonDest)) {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            currentPhase = 1;
            DrawTexturePro(button, sourceStartButtonRegular, startButtonDest, startButtonPos, 0.0, WHITE);
        } else {
            startButtonDest.width = 220;
            startButtonDest.x = startButtonDest.x - 10;
            DrawTexturePro(button, sourceStartButtonHover, startButtonDest, startButtonPos, 0.0, WHITE);
        }
    } else {
        DrawTexturePro(button, sourceStartButtonRegular, startButtonDest, startButtonPos, 0.0, WHITE);
    };
}

void DrawContinueButton() {
    Rectangle sourceStartButtonRegular = { 203, 933, 623, 148 };
    Rectangle sourceStartButtonHover   = { 176, 1126, 671, 150 };

    int buttonWidth = 200;
    int buttonHeight = 50;
    int padding = 60;
    int x = (screenWidth / 2) - (buttonWidth/2);
    int y = ((screenHeight / 2) - (buttonHeight/2)) + padding;

    Rectangle startButtonDest = { x, y, buttonWidth, buttonHeight };
    Vector2 startButtonPos = { 0, 0 };
    Vector2 mousePos = GetMousePosition();

    if (CheckCollisionPointRec(mousePos, startButtonDest)) {
        startButtonDest.width = 220;
        startButtonDest.x = startButtonDest.x - 10;
        DrawTexturePro(button, sourceStartButtonHover, startButtonDest, startButtonPos, 0.0, WHITE);
    } else {
        DrawTexturePro(button, sourceStartButtonRegular, startButtonDest, startButtonPos, 0.0, WHITE);
    };
}

void DrawQuitButton() {
    Rectangle sourceQuitButtonRegular = { 203, 528, 623, 148 };
    Rectangle sourceQuitButtonHover   = { 176, 720, 671, 150 };

    int buttonWidth = 200;
    int buttonHeight = 50;
    int padding = 120;
    int x = (screenWidth / 2) - (buttonWidth/2);
    int y = ((screenHeight / 2) - (buttonHeight/2)) + padding;

    Rectangle quitButtonDest = { x, y, buttonWidth, buttonHeight };
    Vector2 quitButtonPos = { 0, 0 };
    Vector2 mousePos = GetMousePosition();

    if (CheckCollisionPointRec(mousePos, quitButtonDest)) {
        quitButtonDest.width = 220;
        quitButtonDest.x = quitButtonDest.x - 10;
        DrawTexturePro(button, sourceQuitButtonHover, quitButtonDest, quitButtonPos, 0.0, WHITE);
    } else {
        DrawTexturePro(button, sourceQuitButtonRegular, quitButtonDest, quitButtonPos, 0.0, WHITE);
    };
}

bool isFirstPaintMenu = true;

void DrawMainMenu(){
    if (isFirstPaintMenu) {
        button = LoadTexture(TEXTURE_START_BUTTON);
    }

    DrawBackgroundMenuTexture();
    Color color = { 0, 0, 0, 150};
    Rectangle rec = {0, 0, screenWidth, screenHeight};
    DrawRectangleRec(rec, color);
    DrawStartButton();
    DrawContinueButton();
    DrawQuitButton();
    ClearBackground(GRAY);
    isFirstPaintMenu = false;
}

int main(){
    InitWindow(screenWidth, screenHeight, "Tile Breaker");

    InitAudioDevice();
    Music music = LoadMusicStream(MUSIC_BG);
    // SetMusicVolume(music, 1);
    // PlayMusicStream(music);

    SetTargetFPS(60);

    while(!WindowShouldClose()){
        BeginDrawing();
        if (currentPhase != 0) {
            DrawPhase();
        } else {
            DrawMainMenu();
        }

        DrawFPS(0,0);
        EndDrawing();
    }    
    CloseWindow();
    return 0;
}

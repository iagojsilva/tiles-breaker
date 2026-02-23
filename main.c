#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <raylib.h>
#include <assert.h>

int playableAreaWidth = 600;
int playableAreaHeight = 800;
int centerX;
int centerY;
bool gameStarted = false;
bool piercing = false;

Texture2D texture;
Texture2D powerTexture;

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
    float speedX, speedY
} ball;

typedef struct {
    int x, y, width, height;
    bool hit;
    Power power;
} tile;

typedef struct {
    tile *items;
    size_t count;
    size_t capacity;
} Tiles;

typedef struct {
    int x, y, width, height;
} paddle;

int reverse_direction_ball_x(ball *b) {
   b->dx = b->dx * -1;
}

int reverse_direction_ball_y(ball *b) {
   b->dy = b->dy * -1;
}

void printTile(tile t) {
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

void drop_powers(Powers *ps, tile t) {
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


void SetTiles(Tiles *ts, Powers *ps){
    int spacing = 0;
    int no_pieces_area_size = 150;
    int x = no_pieces_area_size;
    int y = 80;
    int width = 60;
    int height = 20;
    int tilesArea = playableAreaHeight - 400;
    int maxPowers = 5;
    int currentPowers = 0;
    while (height <= tilesArea - y){
        while (playableAreaWidth - x >= no_pieces_area_size) {
            tile t;
            t.x = x + centerX;
            t.y = y + centerY;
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
            da_append(ts, t);
            x = x + width + spacing; 
        }
        y = y + height + spacing;
        x = no_pieces_area_size;
    }
    return;
}

void SetBall(ball *b, paddle p){
    int radius = 8;
    int speed = 7;
    int x = p.x + p.width/2;
    // TODO: + 2 is need due to texture rendering issue (I believe)
    int y = p.y - (radius * 2) + 2;
    b->x = x;
    b->y = y;
    b->radius = radius;
    b->speedY = speed;
    b->speedX = 4.0;
    b->dy = 1;
    b->dx = 1;
}

void SetPaddle(paddle *p){
    int width = 100;
    int height = 20;
    int x = (playableAreaWidth/ 2) - (width / 2);
    int y = playableAreaHeight - 50;
    p->x = x + centerX;
    p->y = y + centerY;
    p->width = width;
    p->height = height;
}

void DrawElementBall(ball b){
    Vector2   pos    = { 0, 0 };
    Rectangle source = { 16, 368, 16, 16 };
    Rectangle dest = { b.x, b.y, b.radius*2, b.radius*2 };

    DrawTexturePro(texture, source, dest, pos, 0.0, WHITE);
}

void DrawElementPower(Powers ps){
    if (ps.count <= 0) return;
    for (size_t i = 0; i <= ps.count; i++) {
        DroppedPower power = ps.items[i];
        if (power.gone) continue;
        switch (power.power) {
            case POWER_PIERCING:
                // DrawRectangle(power.x, power.y, power.width, power.height, BLACK);

                Vector2   pos    = { 0, 0 };
                Rectangle source = { 128, 0, 16, 16 };
                Rectangle dest = { power.x, power.y, power.width, power.height};

                DrawTexturePro(powerTexture, source, dest, pos, 0.0, WHITE);
        }
    }
}

void DrawElementTiles(Tiles ts){
    assert(ts.count > 0);
    for (int i = 0; i <= ts.count; i++) {
        tile t = ts.items[i];
        if (t.hit == true) {
            continue;
        }
        if (t.power == POWER_NONE) {
            Vector2   pos    = { 0, 0 };
            Rectangle source = { 496, 304, 48, 16 };
            Rectangle dest = { t.x, t.y, t.width, t.height };

            DrawTexturePro(texture, source, dest, pos, 0.0, WHITE);
            continue;
        }
        Vector2   pos    = { 0, 0 };
        Rectangle source = { 496, 336, 48, 16 };
        Rectangle dest = { t.x, t.y, t.width, t.height };

        DrawTexturePro(texture, source, dest, pos, 0.0, WHITE);
    }
}

void DrawElementPaddle(paddle p){
    Vector2   pos    = { 0, 0 };
    Rectangle source = { 400, 464, 48, 16 };
    Rectangle dest = { p.x, p.y, p.width, p.height };

    DrawTexturePro(texture, source, dest, pos, 0.0, WHITE);
}

void ListenMouse(paddle *p, ball *b, int mouseX){
    int playableAreaFinal = centerX + playableAreaWidth;
    if (mouseX >= playableAreaFinal - p->width) {
        p->x = playableAreaFinal - p->width;
        ShowCursor();
        if (gameStarted == false) {
            b->x = p->x + (p->width/2) - b->radius;
        }
        return;
    }
    if (mouseX <= centerX) {
        ShowCursor();
        p->x = centerX;
        if (gameStarted == false) {
            b->x = centerX + (p->width/2) - b->radius;
        }
        return;
    }
    HideCursor();
    p->x = mouseX;
    if (gameStarted == false) {
        b->x = mouseX + (p->width/2) - b->radius;
    }
}

void PowerMove(Powers *ps) {
    if (ps->count <= 0) return;
    for (size_t i = 0; i <= ps->count; i++) {
        DroppedPower power = ps->items[i];
        if (power.gone) continue;
        if (power.y > playableAreaHeight) {
            power.gone = true;
            ps->items[i] = power;
            continue;
        }
        power.y += 4;
        ps->items[i] = power;
    }
}

void BallMove(ball *b) {
    int y = b->y + (b->speedY*b->dy);
    int x = b->x + (b->speedX*b->dx);
    int d = b->radius*2;
    int finalAreaH = playableAreaHeight + centerY;
    int finalAreaW = playableAreaWidth + centerX;
    // Making sure the ball does not go out of the playable area. Not even for 1 pixel.
    if (y >= finalAreaH - d) {
        printf("game over\n");
        exit(1);
    } if (y < centerY) {
        b->y = centerY;
        b->dy = b->dy * -1;
    } else {
        b->y = y;
    }

    if (x > (finalAreaW - d)) {
        b->x = finalAreaW - d;
        b->dx = b->dx * -1;
    } else if (x < centerX) {
        b->x = centerX;
        b->dx = b->dx * -1;
    } else {
        b->x = x;
    }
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

bool isPowerCollision(Powers *ps, paddle p) {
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

HitDirection isTileCollision(ball b, tile t) {
    int ballEdgeX = b.x;
    int ballEdgeY = b.y;

    if (
            ballEdgeX >= t.x && ballEdgeX <= t.x+t.width &&
            ballEdgeY >= t.y && ballEdgeY <= t.y+t.height && t.hit == false
       )
    {
        if (t.y + t.height == ballEdgeY) {
            printf("HIT_BOTTOM\n");
            return HIT_BOTTOM;
        };

        // TODO: + 5 shouldn't be needed if ballEdgeY == tile.Y
        // Because the ball moves more than one pixel at time ballEdgeY == tile.Y is rare
        if (ballEdgeY >= t.y && ballEdgeY <= t.y + 5) {
            printf("HIT_TOP\n");
            return HIT_TOP;
        };
        if (t.x == ballEdgeX && ballEdgeY > t.y) {
            printf("HIT_LEFT\n");
            return HIT_LEFT;
        };
        if (t.x + t.width == ballEdgeX && ballEdgeY > t.y) {
            printf("HIT_RIGHT\n");
            return HIT_RIGHT;
        };
        // printf("------ unidentified hit ------\n");
        // printf("hit: tileX: %d, tileY: %d, circleX: %d, circleY: %d\n", t.x, t.y, b.x, b.y);
        // printf("------ unidentified hit ------\n");
        return HIT_NONE;
    }
    // printf("HIT_NONE\n");
    return HIT_NONE;
}

int min(int a, int b) {
    if (a > b) {
        return b; 
    }
    return a;
}

bool isBetween(int target, int boundA, int boundB) {
    return target > boundA && target < boundB;
}

int CheckCollision(ball *b, paddle p, Tiles ts, Powers *ps) {
    // Check for collision with the paddle
    if (isPaddleCollision(*b, p)){
        int paddleHit = (b->x + b->radius*2) - p.x;
        int mul = 0;
        int delta = paddleHit - p.width/2;
        int isMiddleHit = (delta >= -10 && delta <= 10);
        int isLeftHit = delta < -10;
        int isRightHit = delta > 10;

        if (delta < 0) {
            delta = delta * -1;
        }

        if (isLeftHit){
            b->dx = -1;
        }
        if (isRightHit){
            b->dx = 1;
        }
        float speed = min(3.0 + (delta * .05), 4.5);
        if (isMiddleHit) {
            speed = (delta * .2);
            b->dx = -1;
        } 

        b->speedX = speed;
        b->dy = -1;
    }

    // Check for collision with the tiles
    for (int i = 0; i <= ts.count; i++){
        tile t = ts.items[i];
        HitDirection hit_direction = isTileCollision(*b, t);

        if (hit_direction != 0 && t.hit == false){
             if (hit_direction != HIT_NONE && t.power != POWER_NONE) {
                 drop_powers(ps, t);
            };
            if (piercing == false) {
                switch (hit_direction) {
                    case HIT_NONE:
                        printf("hit none\n");
                        reverse_direction_ball_y(b);
                        break;
                    case HIT_LEFT:
                        printf("hit left\n");
                        reverse_direction_ball_x(b);
                        break;
                    case HIT_RIGHT:
                        printf("hit right\n");
                        reverse_direction_ball_x(b);
                        break;
                    case HIT_TOP:
                        printf("hit top\n");
                        reverse_direction_ball_y(b);
                        break;
                    case HIT_BOTTOM:
                        printf("hit bottom\n");
                        reverse_direction_ball_y(b);
                        break;
                }
            }
            // if (b->speedY <= 4){
            //     b->speedY = b->speedY + 1;
            // }
            t.hit = true;
            ts.items[i] = t;
        }
    }

    if (isPowerCollision(ps, p)) {
        if (piercing == false) {
            piercing = true;
            // b->speedY += 4;
        }
    }
}

int main(){
    InitWindow(playableAreaWidth, playableAreaHeight, "Tile Breaker");

    // ToggleFullscreen();
    InitAudioDevice();

    Music music = LoadMusicStream("assets/night_night.ogg");
    // SetMusicVolume(music, 1);
    // PlayMusicStream(music);

    const char *fileName = "assets/more_breakout_pieces.png";
    texture = LoadTexture(fileName);
    SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR); // Makes the texture smoother when upscaled
                                                        //
    const char *powerTexturefileName = "assets/breakout_custom.png";
    powerTexture = LoadTexture(powerTexturefileName);
    SetTextureFilter(powerTexture, TEXTURE_FILTER_BILINEAR); // Makes the texture smoother when upscaled

    Texture2D bgtexture = LoadTexture("assets/background.jpg");
    SetTextureFilter(bgtexture, TEXTURE_FILTER_BILINEAR); // Makes the texture smoother when upscaled

    centerX = (GetScreenWidth()/2)-(playableAreaWidth/2);
    centerY = (GetScreenHeight()/2)-(playableAreaHeight/2);

    Vector2   pos    = { 0, 0 };
    Rectangle source = { 0, 0, 640, 320 };
    Rectangle dest = { centerX, centerY, playableAreaWidth, playableAreaHeight };

    // TODO: Refactor this to be a dinamic array
    Tiles tiles = {0};
    Powers powers = {0};
    SetTiles(&tiles, &powers);
    printTiles(tiles);

    paddle p;
    SetPaddle(&p);

    ball b;
    SetBall(&b, p);
    SetTargetFPS(60);
    HideCursor();

    while(!WindowShouldClose()){
        BeginDrawing();
            UpdateMusicStream(music);
            ClearBackground(GRAY);
            DrawTexturePro(bgtexture, source, dest, pos, 0.0, ColorAlpha(WHITE, .9));
            DrawElementTiles(tiles);
            DrawElementPaddle(p);
            DrawElementBall(b);
            DrawElementPower(powers);
            ListenMouse(&p, &b, GetMouseX());
            if (gameStarted == false) {
                if (IsMouseButtonPressed(0)){
                    gameStarted = true;
                }
            } else {
                BallMove(&b);
                PowerMove(&powers);
                CheckCollision(&b, p, tiles, &powers);
            }
        EndDrawing();
    }    
    CloseWindow();
    return 0;
}

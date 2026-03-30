#ifndef CORE_H
#define CORE_H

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


typedef struct {
    char **items;
    size_t count;
    size_t capacity;
} Phases;

#define da_append(ts, t)\
    do { \
        if (ts->count >= ts->capacity) {\
            if (ts->capacity == 0) ts->capacity = 256;\
            else ts->capacity *= 2;\
            ts->items = realloc(ts->items, ts->capacity*sizeof(*ts->items));\
        }\
        ts->items[ts->count++] = t;\
    } while(0);

int SetPhase(size_t currentPhase, Tiles *tiles);

extern int screenWidth;
extern int screenHeight;
#endif

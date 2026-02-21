#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x, y, width, height;
    bool hit;
} Tile;

typedef struct {
    Tile *items;
    size_t count;
    size_t cap;
} Tiles; 

typedef struct {
    int *items;
    size_t count;
    size_t cap;
} Numbers; 


int main() {
    // Numbers n = {0};
    // for (int i = 0; i < 1000; i++){
    //     if (n.count >= n.cap) {
    //         if (n.cap == 0) n.cap = 256;
    //         else n.cap *= 2;
    //         n.items = realloc(n.items, n.cap * sizeof(*n.items));
    //     }
    //     n.items[n.count++] = i;
    // }

    // for (int i = 0; i < n.count; i++){
    //     printf("%d\n", n.items[i]);
    // }
    //
    Tiles ts = {0};
    for (int i = 0; i < 1000; i++){
        if (ts.count >= ts.cap) {
            if (ts.cap == 0) ts.cap = 256;
            else ts.cap *= 2;
            ts.items = realloc(ts.items, ts.cap * sizeof(*ts.items));
        }
        Tile t;
        t.width = i * 100;
        t.height = i * 200;
        t.x = i * 10;
        t.y = i * 10;
        t.hit = i % 2 == 0 ? true : false;
        ts.items[ts.count++] = t;
    }


    for (int i = 0; i < ts.count; i++){
        Tile t = ts.items[i];
        printf("width: %d, height: %d, x: %d, y:%d, hit: %b\n", t.width, t.height, t.x, t.y, t.hit);
    }
    printf("count: %d\n", ts.count);
    return 0;
}

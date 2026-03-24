#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "core.h"

char *phase =
"[number 1]\n"
"....##....\n"
"...###....\n"
"...###....\n"
"...###....\n"
"..####....\n"
".#####....\n"
"######....\n"
"###.##....\n"
"###.##....\n"
"....##....\n"
"....##....\n"
"....##....\n"
"....##....\n"
"....##....\n"
"....##....\n"
"....##....\n"
"....##....\n"
"....##....\n"
"##########\n"
"##########\n"
"##########\n";

char *phaseb =
"[number 1]\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"..........\n"
"....#.....\n";

char *phase2 =
"[number 2]\n"
"..######..\n"
".########.\n"
"##......##\n"
"........##\n"
"........##\n"
".......##.\n"
"......##..\n"
".....##...\n"
"....##....\n"
"...##.....\n"
"..##......\n"
".##.......\n"
"##........\n"
"##........\n"
"##........\n"
"##........\n"
"##########\n"
"##########\n"
"##########\n"
"..........\n"
"..........\n";


int tileWidth = 60;
int tileHeight = 25;

char *phaseName;
Phases phases = {0};

void remove_char(char *str, int index) {
    int len = strlen(str);
    if (index >= 0 && index < len) {
        // Shift characters left, including the null terminator
        memmove(&str[index], &str[index + 1], len - index);
    }
}

int SetPhase(int currentPhase, Tiles *tiles) {
    Phases *phasesPtr = &phases;
    if (phases.count == 0) {
        da_append(phasesPtr, phase);
        da_append(phasesPtr, phase2);
    }
    char *token, *string, *tofree;

    assert(currentPhase <= phases.count - 1);
    tofree = string = strdup(phases.items[currentPhase]);
    assert(string != NULL);

    int count = 0;

    while ((token = strsep(&string, "\n")) != NULL) {
        if (token[0] == '[') {
            remove_char(token, 0);
            remove_char(token, strlen(token) - 1);
            phaseName = strdup(token);
            printf("Phase Name: %s\n", token);
            continue;
        }

        for (int i = 0; i < strlen(token); i++) {
            if (token[i] == '.') {
                continue;
            }
            int x = i * tileWidth;
            int y = count * tileHeight;

            Tile t;
            t.x = x; 
            t.y = y;
            t.width = tileWidth;
            t.height = tileHeight;
            t.hit = false;

            da_append(tiles, t);
        }
        count++;
    }
        
    free(tofree);

    return 0;
}


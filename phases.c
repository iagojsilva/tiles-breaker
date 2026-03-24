#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <ctype.h>
#include <stdbool.h>
#include "core.h"


int tileWidth = 60;
int tileHeight = 25;

char *delim = "//";
char *PHASES_DIR = "game-phases/";
char *PHASE_FILE = "game-phases/numbers.txt";

char *phaseName;
Phases phases = {0};

void remove_char(char *str, int index) {
    int len = strlen(str);
    if (index >= 0 && index < len) {
        // Shift characters left, including the null terminator
        memmove(&str[index], &str[index + 1], len - index);
    }
}

char *ltrim(char *s)
{
    while(isspace(*s)) s++;
    return s;
}

char *rtrim(char *s)
{
    char* back = s + strlen(s);
    while(isspace(*--back));
    *(back+1) = '\0';
    return s;
}

char *trim(char *s)
{
    return rtrim(ltrim(s));
}

int SetPhase(int currentPhase, Tiles *tiles) {
    Phases *phasesPtr = &phases;
    if (phases.count == 0) {
        FILE *f = fopen(PHASE_FILE, "r");
        fseek(f, 0, SEEK_END);
        long fsize = ftell(f);
        fseek(f, 0, SEEK_SET);  /* same as rewind(f); */

        char *phasesStr = malloc(fsize + 1);
        fread(phasesStr, fsize, 1, f);
        fclose(f);

        phasesStr[fsize] = 0;

        char *phaseStr;
        while ((phaseStr = strsep(&phasesStr, delim)) != NULL) {
            if (trim(phaseStr)[0] == '[') {
                da_append(phasesPtr, trim(phaseStr));
            }
        }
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


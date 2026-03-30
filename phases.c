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

char phasesStr[] =
"[number 0]\n"
"..######..\n"
".########.\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
".########.\n"
"..######..\n"
"..........\n"
"//\n"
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
"##########\n"
"//\n"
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
"..........\n"
"//\n"
"[number 3]\n"
"..######..\n"
".########.\n"
"##......##\n"
"........##\n"
"........##\n"
".....####.\n"
".....####.\n"
"........##\n"
"........##\n"
"........##\n"
"........##\n"
"........##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
".########.\n"
"..######..\n"
"..........\n"
"..........\n"
"//\n"
"[number 4]\n"
"##....##..\n"
"##....##..\n"
"##....##..\n"
"##....##..\n"
"##....##..\n"
"##....##..\n"
"##....##..\n"
"##########\n"
"##########\n"
"##########\n"
"......##..\n"
"......##..\n"
"......##..\n"
"......##..\n"
"......##..\n"
"......##..\n"
"......##..\n"
"......##..\n"
"......##..\n"
"..........\n"
"..........\n"
"//\n"
"[number 5]\n"
"##########\n"
"##########\n"
"##########\n"
"##........\n"
"##........\n"
"##........\n"
"########..\n"
"#########.\n"
"........##\n"
"........##\n"
"........##\n"
"........##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
".########.\n"
"..######..\n"
"..........\n"
"..........\n"
"//\n"
"[number 6]\n"
"..######..\n"
".########.\n"
"##......##\n"
"##........\n"
"##........\n"
"##........\n"
"########..\n"
"#########.\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
".########.\n"
"..######..\n"
"..........\n"
"..........\n"
"//\n"
"[number 7]\n"
"##########\n"
"##########\n"
"##########\n"
"........##\n"
".......##.\n"
"......##..\n"
".....##...\n"
"....##....\n"
"...##.....\n"
"..##......\n"
"..##......\n"
"..##......\n"
"..##......\n"
"..##......\n"
"..##......\n"
"..##......\n"
"..##......\n"
"..##......\n"
"..##......\n"
"..........\n"
"..........\n"
"//\n"
"[number 8]\n"
"..######..\n"
".########.\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
".########.\n"
"..######..\n"
".########.\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
".########.\n"
"..######..\n"
"..........\n"
"..........\n"
"//\n"
"[number 9]\n"
"..######..\n"
".########.\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
"##......##\n"
".#########\n"
"..########\n"
"........##\n"
"........##\n"
"........##\n"
"........##\n"
"........##\n"
"........##\n"
"##......##\n"
"##......##\n"
".########.\n"
"..######..\n"
"..........\n";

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

int SetPhase(size_t currentPhase, Tiles *tiles) {
    tileWidth = screenWidth/10;
    tileHeight = (screenHeight - 300) / 20;
    if (phases.count == 0) {
        Phases *phasesPtr = &phases;
        char *start = phasesStr;
        char *pos;

        while ((pos = strstr(start, delim)) != NULL) {
            *pos = '\0';
            if (start[0] == '[') {
                da_append(phasesPtr, start);
            }
            start = pos + 3; // move past "//\n"
        }

        if (start[0] == '[') {
            da_append(phasesPtr, start);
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


#include "parseUtils.h"
#include <stdio.h>
#include <string.h>
#include <malloc.h>



int indexOf(char * buffer,char c, int n){
    int i = 0;

    while (i < n && buffer[i] != c ) {
        i++;
    }

    return i;
}

char** parseInput(const char* filename, int * w, int * h){
    FILE * file = fopen(filename, "r");

    char ** result = malloc(sizeof(char*) * 1000);

    char buffer[1000];
    memset(buffer, 0,sizeof(buffer));


    int i = 0;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        *w = strlen(buffer);
        result[i] = malloc(sizeof(char) * *w);
        memcpy(result[i], buffer, *w);
        i++;
        memset(buffer, 0,sizeof(buffer));
    }

    *h = i;
    fclose(file);
    return result;
}


void printInput(char** map, int w, int h){
    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            putchar(map[y][x]);
        }

        putchar('\n');
    }
}


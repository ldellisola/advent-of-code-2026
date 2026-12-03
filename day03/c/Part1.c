#include "parseUtils.h"
#include <stdio.h>
#include <string.h>

int discoverSquares(char **map, int startX, int w, int startY, int h);

int main() {
  int w, h;
  char **map = parseInput("../input.txt", &w, &h);

  printInput(map, w, h);

  int squares = 0;

  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      if (map[y][x] == '#') {
        squares += discoverSquares(map, x, w, y, h);
      }
    }
  }

  printf("\n\n\n There are %d squares \n\n\n", squares);
}

int discoverSquares(char **map, int startX, int w, int startY, int h) {

  int treesInSameVertical[1000];
  memset(treesInSameVertical, -1, sizeof(treesInSameVertical));
  int i = 0;
  for (int y = startY+1; y < h; y++) {
    if (map[y][startX] == '#') {
      treesInSameVertical[i++] = y;
    }
  }

  int treesInSameVerticalCount = i;

  int treesInSameHorizontal[1000];
  memset(treesInSameHorizontal, -1, sizeof(treesInSameHorizontal));
  i = 0;
  for (int x = startX+1; x < w; x++) {
    if (map[startY][x] == '#') {
      treesInSameHorizontal[i++] = x;
    }
  }

  int treesInSameHorizontalCount = i;

  int squares = 0;

  for (int vT = 0; vT < treesInSameVerticalCount; vT++) {
      for (int hT = 0; hT < treesInSameHorizontalCount; hT++) {
        int y = treesInSameVertical[vT];
        int x = treesInSameHorizontal[hT];

        if (map[y][x] == '#' && (x - startX) == (y-startY)){

            printf("square: (%d,%d) ,(%d,%d)\n",startX, startY, x,y);
            squares++;
        }
      }
  }

  return squares;
}

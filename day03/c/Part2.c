#include "parseUtils.h"
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Position {
  int x;
  int y;
};

int countAllSquares(char **map, int w, int h);
int recursiveCall(int i, struct Position *trees, int n,
                  struct Position * combination[4], int combinationN);

int main() {
  int w, h;
  char **map = parseInput("../input.txt", &w, &h);

  printInput(map, w, h);

  int squares = countAllSquares(map, w, h);

  printf("\n\n\n There are %d squares \n\n\n", squares);
  for (int y = 0; y < h; y++) {
    free(map[y]);
  }
  free(map);
}

int countAllSquares(char **map, int w, int h) {

  // Generate all 4 Tree groups
  struct Position *trees = malloc(sizeof(struct Position) * 1000);
  int i = 0;

  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      if (map[y][x] == '#') {
        struct Position pos = {x, y};
        trees[i++] = pos;
      }
    }
  }

  // count the squares
  struct Position combination[4];
  return recursiveCall(0, trees, i, &combination, 0);

  free(trees);
}

int distance(struct Position *a, struct Position *b) {
  return abs(a->x - b->x) * abs(a->x - b->x) +
         abs(a->y - b->y) * abs(a->y - b->y);
}

int isSquare(struct Position *a, struct Position *b, struct Position *c,
             struct Position *d) {

  int ab = distance(a, b);
  int ad = distance(a, d);
  int ac = distance(a, c);

  int x, z;

  if (ab == ad && ab != ac) {
    x = ac;
    z = ab;

    if (x != distance(b, d))
      return 0;

    if (z != distance(d, c))
      return 0;

    if (z != distance(b, c))
      return 0;
    ;

    return 1;

  } else if (ab == ac && ab != ad) {
    x = ad;
    z = ab;

    if (x != distance(b, c))
      return 0;

    if (z != distance(b, d))
      return 0;

    if (z != distance(c, d))
      return 0;
    ;

    return 1;

  } else if (ac == ad && ac != ab) {
    x = ab;
    z = ac;

    if (x != distance(d, c))
      return 0;

    if (z != distance(c, b))
      return 0;

    if (z != distance(d, b))
      return 0;
    ;

    return 1;
  } else {
    return 0;
  }


  return 0;
}


int possibleSquare(struct Position *a, struct Position *b, struct Position *c) {

  int ab = distance(a, b);
  int bc = distance(b,c);
  int ac = distance(a, c);

  if (ab != bc && bc != ab && ab != ac)
    return 0;


  


  return 1;
}


int recursiveCall(int i, struct Position *trees, int n,
                  struct Position *combination[4], int combinationN) {

  //printf("i: %d. cn: %d\n", i,combinationN);

  if (combinationN == 4)
    return isSquare(combination[0], combination[1], combination[2],
                    combination[3]);

  if (combinationN == 3){
    if (possibleSquare(combination[0], combination[1], combination[2]) == 0)
      return 0;
  }

  int squares = 0;

  for (int x = i; x < n; x++) {
    struct Position * pos = &trees[x];
    combination[combinationN] = pos;
    squares += recursiveCall(x + 1, trees, n, combination, combinationN + 1);
  }
  return squares;
}
#include "parseUtils.h"
#include <malloc.h>
#include <stdio.h>
#include <string.h>

// Parses the file, returns the map, heigth and witdh
struct ProgramInput *parseInput(const char *filename) {
  FILE *file = fopen(filename, "r");

  struct ProgramInput *input = malloc(sizeof(struct ProgramInput));

  char buffer[100];
  char **result = malloc(sizeof(char *) * 10000);
  memset(buffer, 0, sizeof(buffer));

  int i = 0;
  while (fgets(buffer, sizeof(buffer), file) != NULL) {
    int length = strlen(buffer);
    result[i] = malloc(sizeof(char) * length);
    memcpy(result[i], buffer, length-1);
    i++;
    memset(buffer, 0, sizeof(buffer));
  }

  input->patterns = malloc(i * sizeof(char *));
  input->patternCount = i;

  for (int j = 0; j < 10000; j++) {
    if (j < i) {
      input->patterns[j] = result[j];
    } else {
      free(result[i]);
    }
  }

  return input;
}

void freeInput(struct ProgramInput *input) {
  for (int j = 0; j < input->patternCount; j++) {
    free((void *) input->patterns[j]);
  }

  free(input);
}

int indexOf(char *buffer, char c, int n) {
  int i = 0;

  while (i < n && buffer[i] != c) {
    i++;
  }

  return i;
}
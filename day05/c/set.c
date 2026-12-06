#include "set.h"
#include <stdio.h>
#include <stdlib.h>

struct Set *createSet(int capacity) {

  struct Set *set = malloc(sizeof(struct Set));
  set->capacity = capacity;
  set->values = malloc(sizeof(int) * capacity);
  set->i = 0;
  return set;
}

void freeSet(struct Set *set) {
  free(set->values);
  free(set);
}

bool contains(struct Set *set, int value) {
  for (int i = 0; i < set->i; i++) {
    if (value == set->values[i])
      return true;
  }
  return false;
}

bool tryAdd(struct Set *set, int value) {
  if (contains(set, value)) {
    return false;
  }

  add(set, value);
  return true;
}

void add(struct Set *set, int value) {
  if (set->i == set->capacity) {
    printf("The set has no more capacity: %d\n", set->capacity);
    exit(EXIT_FAILURE);
  }

  set->values[set->i++] = value;
}
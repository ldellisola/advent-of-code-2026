#include "parseUtils.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool patternMatches(const char *string, int n, const char *pattern, int m);
int getShortestPatternLength(const char *str);
char *matchWildcardPatterns(const char *string, int n, char *wildcardPattern,
                            int m);

int IndexOf(const char *string, char ch, int n, int start) {
  for (int i = start; string[i] != 0 && i < n; i++) {
    if (string[i] == ch)
      return i;
  }

  return -1;
}

int count(const char *string, char ch, int n) {
  int number = 0;
  for (int i = 0; string[i] != 0 && i < n; i++) {
    if (string[i] == ch)
      number++;
  }

  return number;
}

bool contains(const char *string, char ch, int n) {
  for (int i = 0; string[i] != 0 && i < n; i++) {
    if (string[i] == ch)
      return true;
  }

  return false;
}

int main(void) {
  struct ProgramInput *input = parseInput("../input.txt");

  int superLength = 1;

  for (int i = 0; i < input->patternCount; i++) {
    superLength += strlen(input->patterns[i]);
  }

  char *superInput = malloc(sizeof(char) * superLength);
  memset(superInput, 0, superLength);

  int destPointer = 0;
  for (int i = 0; i < input->patternCount; i++) {
    int advance = strlen(input->patterns[i]);
    memcpy(superInput + sizeof(char) * destPointer, input->patterns[i],
           advance);
    destPointer += advance;
  }

  int count = getShortestPatternLength(superInput);

  printf("\n\n\n %d \n\n\n", count);

  freeInput(input);
  return count;
}

int getShortestPatternLength(const char *str) {
  const int len = strlen(str);

  char *pattern = malloc(sizeof(char) * len);
  memset(pattern, 0, sizeof(char) * len);

  int i = 0;

  for (i = 1; i < len; i++) {
    strncpy(pattern, str, i);
    if (matchWildcardPatterns(str, len, pattern, i)) {
      break;
    }
  }
  free(pattern);
  return i;
}

bool patternMatches(const char *string, int n, const char *pattern, int m) {
  for (int i = 0; i < n; i++) {

    if (string[i] == '?')
      continue;

    if (string[i] == pattern[i % m])
      continue;

    return false;
  }
  return true;
}

const char patternOptions[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

bool partialMatchWildcardPattern(const char *string, int n,
                                 const char *pattern, int patternSize,
                                 int partialPatternSize) {

  for (int i = patternSize; i < n ; i += patternSize) {
    for (int j = 0; j < partialPatternSize && (j + i) < n; j++) {

      if (string[i + j] == '?')
        continue;

      if (string[i+j] == pattern[j])
        continue;
       return false;
    }   
  }
  return true;
}

char *matchWildcardPatterns(const char *string, int n, char *wildcardPattern,
                            int m) {
  int wildcardIndex = IndexOf(wildcardPattern, '?', m, 0);

  if (wildcardIndex == -1) {
    if (patternMatches(string, n, wildcardPattern, m))
      return wildcardPattern;
    else
      return NULL;
  }

  if (wildcardIndex > 0 &&
      !partialMatchWildcardPattern(string, n, wildcardPattern, m,
                                   wildcardIndex - 1))
    return NULL;

  for (int i = 0; i < 6; i++) {
    wildcardPattern[wildcardIndex] = patternOptions[i];

    char *result = matchWildcardPatterns(string, n, wildcardPattern, m);
    if (result != NULL)
      return result;

    wildcardPattern[wildcardIndex] = '?';
  }

  return NULL;
}

#include "parseUtils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Operation *ParseOperation(char *buffer, int n);

// Parses the file, returns the map, heigth and witdh
const struct ProgramInput *parseInput(const char *filename) {
  FILE *file = fopen(filename, "r");

  struct ProgramInput *input = malloc(sizeof(struct ProgramInput));
  input->Operations = malloc(sizeof(struct Operation *) * 1000);

  char buffer[100];
  memset(buffer, 0, sizeof(buffer));

  int i = 0;
  int c;
  do {
    c = fgetc(file);

    if (c == ' ' || c == EOF) {
      input->Operations[input->Count++] = ParseOperation(buffer, i);
      i = 0;
      memset(buffer, 0, sizeof(buffer));

      if (c == EOF)
        break;
      continue;
    }

    buffer[i++] = c;

  } while (1);

  return input;
}

struct Operation *ParseOperation(char *buffer, int n) {
  struct Operation *op = malloc(sizeof(struct Operation));

  if (buffer[0] != '[') {
    printf("Invalid input start: %s", buffer);
    exit(EXIT_FAILURE);
  }
  if (buffer[n - 1] != ']') {
    printf("Invalid input end: %s", buffer);
    exit(EXIT_FAILURE);
  }

  if (strncmp("[oct]", buffer, 5) == 0) {
    op->Operator = OP_OCT;
  } else if (strncmp("[bksp]", buffer, 6) == 0) {
    op->Operator = OP_BACKSPACE;
  } else if (buffer[1] == '*') {
    op->Operator = OP_MULT;
    op->NumberA = parseNumber(buffer + sizeof(char) * 2, n - 3);
  } else if (buffer[1] == '/') {
    op->Operator = OP_DIV;
    op->NumberA = parseNumber(buffer + sizeof(char) * 2, n - 3);
  } else if (strpbrk(buffer, "->") != NULL) {
    int firstNumLen = strspn(buffer + sizeof(char), "0123456789");
    int firstNumber = parseNumber(buffer + sizeof(char), firstNumLen);
    op->NumberA = firstNumber;

    char *seconNumbstr = strstr(buffer, "->") + sizeof(char) * 2;
    int secondNumberLen = strlen(seconNumbstr);
    int secondNum = parseNumber(seconNumbstr, secondNumberLen - 1);
    op->NumberB = secondNum;

    op->Operator = OP_REPACE;
  } else {
    op->Operator = OP_APPEND;
    op->NumberA = parseNumber(buffer + sizeof(char), n - 2);
  }

  return op;
}

void freeInput(const struct ProgramInput *input) {

  for (int i = 0; i < input->Count; i++) {
    free((void *)input->Operations[i]);
  }

  free(input->Operations);

  free((void *)input);
}

void printOperations(struct Operation **program, int n) {
  for (int i = 0; i < n; i++) {
    struct Operation *op = program[i];
    printOperation(op);
    printf(" ");
  }
}

void printOperation(struct Operation *op) {
  switch (op->Operator) {
  case OP_APPEND:
    printf("[%d]", op->NumberA);
    break;
  case OP_BACKSPACE:
    printf("[bksp]");
    break;
  case OP_DIV:
    printf("[/%d]", op->NumberA);
    break;
  case OP_MULT:
    printf("[*%d]", op->NumberA);
    break;
  case OP_OCT:
    printf("[oct]");
    break;
  case OP_REPACE:
    printf("[%d->%d]", op->NumberA, op->NumberB);
    break;
  default:
    printf("invalid operator\n\n");
    exit(EXIT_FAILURE);
  }
}

void printInput(const struct ProgramInput *input) {

  for (int i = 0; i < input->Count; i++) {
    struct Operation *op = (void*) input->Operations[i];
    printOperation(op);
    printf("\n");
  }
}

int parseNumber(char *text, int n) {
  int i = 0;

  int number = 0;
  while (i < n && text[i] != 0 && (text[i] >= '0' && text[i] <= '9')) {
    if (i == 0)
      number = text[i] - '0';
    else
      number = number * 10 + (text[i] - '0');

    i++;
  }

  return number;
}
#include "debug.h"
#include "parseUtils.h"
#include "set.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int decimalToOctal(int s);
int replaceNumber(int source, int match, int replacement);
int execute(const struct Operation *op, int value);


int executeAllAtMost3ButtonPrograms(struct Set *knownValues,
                                    const struct ProgramInput *input,
                                    struct Operation **program,
                                    int programLength);

int main(int argc, char *argv[]) {
  const char *filePath = argv[1];

  DEBUG_1("hello %d\n",123);
  return 0;
  const struct ProgramInput *input = parseInput(filePath);

  struct Operation *program[3];

  struct Set *knownValues = createSet(10000);

  int value = executeAllAtMost3ButtonPrograms(knownValues, input, program, 0);

  printf("\n\n\n %d \n\n\n", value);

  freeSet(knownValues);
  freeInput(input);

  return 0;
}

int executeAllAtMost3ButtonPrograms(struct Set *knownValues,
                                    const struct ProgramInput *input,
                                    struct Operation **program,
                                    int programLength) {

  int globalValue = 0;

  if (programLength > 0) {
    int value = 0;

    printf("--------------------------\n");
    for (int i = 0; i < programLength; i++) {
      const struct Operation *op = program[i];
      value = execute(op, value);
    }

    printf("\n\n");
    printOperations(program, programLength);
    printf(" = %d\n\n", value);
    if (tryAdd(knownValues, value)) {
      globalValue += value;
    }
  }

  if (programLength < 3) {

    for (int x = 0; x < input->Count; x++) {
      const struct Operation *pos = input->Operations[x];
      program[programLength] = pos;
      int value = executeAllAtMost3ButtonPrograms(knownValues, input, program,
                                                  programLength + 1);

      globalValue += value;
    }
  }

  return globalValue;
}

int execute(const struct Operation *op, int value) {
  printf("value: %d ==> ", value);
  printOperation(op);

  switch (op->Operator) {
  case OP_APPEND:
    value = value * 10 + op->NumberA;
    break;
  case OP_BACKSPACE:
    value /= 10;
    break;
  case OP_DIV:
    value /= op->NumberA;
    break;
  case OP_MULT:
    value *= op->NumberA;
    break;
  case OP_OCT:
    value = decimalToOctal(value);
    break;
  case OP_REPACE:
    value = replaceNumber(value, op->NumberA, op->NumberB);
    break;
  default:
    printf("invalid operator\n\n");
    exit(EXIT_FAILURE);
  }
  printf(" ==> value: %d\n", value);
  return value;
}

int replaceNumber(int source, int match, int replacement) {
  char buffer[100];
  sprintf(buffer, "%d", source);

  char chMatch = match + '0';
  char chReplacement = replacement + '0';

  char *pointer;

  while ((pointer = strchr(buffer, chMatch)) != NULL) {
    *pointer = chReplacement;
  }

  return parseNumber(buffer, strlen(buffer));
}

int decimalToOctal(int s) {
  char buffer[100];
  sprintf(buffer, "%o", s);
  int n = strlen(buffer);
  return parseNumber(buffer, n);
}
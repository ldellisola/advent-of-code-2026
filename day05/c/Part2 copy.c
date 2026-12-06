#include "parseUtils.h"
#include "set.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEBUG_1_OFF
#define DEBUG_2_ON

#include "debug.h"

long hashProgram(struct Operation **program, int n);
long hashOperation(struct Operation *op);
void sortProgram(struct Operation **program, int n) ;

int decimalToOctal(int s);
int replaceNumber(int source, int match, int replacement);
int execute(const struct Operation *op, int value);

int executeAllButtonPrograms(struct Set *knownValues, struct Set *knownPrograms,
                             const struct ProgramInput *input,
                             struct Operation **program, int programLength);

int main(int argc, char *argv[]) {
  const char *filePath = argv[1];

  const struct ProgramInput *input = parseInput(filePath);

  struct Operation *program[input->Count];



  struct Set *knownValues = createSet(100000);
  struct Set *knownPrograms = createSet(10000000);

  int value =
      executeAllButtonPrograms(knownValues, knownPrograms, input, program, 0);

  printf("\n\n\n %d \n\n\n", value);

  freeSet(knownValues);
  freeSet(knownPrograms);

  freeInput(input);

  return 0;
}

bool removeProgramForOptimizations(struct Operation **program,
                                   int programLength) {
  if (programLength == 0)
    return false;
}

int executeAllButtonPrograms(struct Set *knownValues, struct Set *knownPrograms,
                             const struct ProgramInput *input,
                             struct Operation **program, int programLength) {

  int globalValue = 0;

  if (programLength > 0) {
    int value = 0;

    DEBUG_1("---------------------%s----\n", "");
    for (int i = 0; i < programLength; i++) {
      const struct Operation *op = program[i];
      value = execute(op, value);
    }

    if (value != 0) {
      DEBUG_1("\n\n%s", "");
      printOperations(program, programLength);
      DEBUG_2(" = %d\n\n", value);
      if (tryAdd(knownValues, value)) {
        globalValue += value;
      }
    }
  }

  if (programLength < input->Count) {

    for (int x = 0; x < input->Count; x++) {
      const struct Operation *pos = input->Operations[x];

      // optimizations
      // [*8] [1] = 1
      // [1] = 1
      if (programLength == 0 && pos->Operator != OP_APPEND)
        continue;


      program[programLength] = (struct Operation *)pos;

      // optimization: remove equivalente programs (* , /)
      // [1] [*2] [*3]
      // [1] [*3] [*2]
      if (!tryAdd(knownPrograms, hashProgram(program, programLength + 1)))
        continue;

      // optimization: remove backspaces
      // [1] [bksp] -> 0
      if (programLength + 1 == 2 && program[1]->Operator == OP_BACKSPACE)
        continue;

      // [1] [/] or [->] [bksp] -> 0
      if (programLength + 1 == 3 && (program[1]->Operator == OP_DIV || program[1]->Operator == OP_REPACE ) && program[2]->Operator == OP_BACKSPACE)
        continue;

      // [x] [oct] -> x if x <8
      if (programLength +1 ==2 && program[0]->NumberA < 8 && program[1]->Operator == OP_OCT)
        continue;

      // [x] [y->z] -> 0
      if (programLength +1 ==2 && program[1]->Operator == OP_REPACE && program[0]->NumberA != program[1]->NumberA)
        continue;

      // [x] [/y] -> 0 if x < y
      if (programLength +1 ==2 && program[1]->Operator == OP_DIV && program[0]->NumberA < program[1]->NumberA)
        continue;

      // ... [x->y] [x->z] -> [x] [x->y]
      if (programLength+1 >2 && program[programLength+1 -1]->Operator == OP_REPACE &&program[programLength+1 -2]->Operator == OP_REPACE && program[programLength+1 -1]->NumberA == program[programLength+1 -2]->NumberA)
        continue;

      int value = executeAllButtonPrograms(knownValues, knownPrograms, input,
                                           program, programLength + 1);

      globalValue += value;
    }
  }

  return globalValue;
}

int execute(const struct Operation *op, int oldValue) {
  int value = oldValue;
  DEBUG_1("value: %d ==> ", oldValue);

#ifdef DEBUG_1_ON
  printOperation(op);
#endif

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

  if (value / 10000 > 0) {
    value = oldValue;
  }

  DEBUG_1(" ==> value: %d\n", value);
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

long hashProgram(struct Operation **program, int n) {
  long h = 13;

  struct Operation **copy = malloc(sizeof(struct Operation *) * n);

  memcpy(copy, program, sizeof(struct Operation*) * n);
  sortProgram(copy, n);

  for (int i = 0; i < n; i++) {
    h = h * 739 + hashOperation(copy[i]);
  }

  free(copy);
  return h;
}

void sortProgram(struct Operation **program, int n) {

  for (int i = 0; i < n; i++) {
    if (!(program[i]->Operator == OP_MULT || program[i]->Operator == OP_DIV))
      continue;

    int multN = i;
    for (; multN < n && (program[i]->Operator == OP_MULT || program[i]->Operator == OP_DIV); multN++) {}

    if (multN - i <= 1)
      continue;

    for (int a = i; a < multN; a++){
      for (int b = i; b < multN-1; b++) {

        int numA = (program[a]->Operator == OP_MULT ? 0 :  10000) + program[a]->NumberA;
        int numB = (program[b]->Operator == OP_MULT ? 0 :  10000) + program[b]->NumberA;

        if ( numB > numA)
        {
          struct Operation * temp = program[a];
          program[a] = program[b];
          program[b] = temp;
        }

      }
    }
    
    
  }
}

long hashOperation(struct Operation *op) {

  long h = 7;

  h = h * 419 + op->Operator;
  h = h * 419 + op->NumberA;
  if (op->Operator == OP_REPACE)
    h = h * 419 + op->NumberB;

  return h;
}
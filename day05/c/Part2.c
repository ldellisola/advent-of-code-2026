#include "parseUtils.h"
#include "queue.h"
#include "set.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DEBUG_1_OFF
#define DEBUG_2_ON

#include "debug.h"

struct Node;

// struct Edge {
//   const struct Operation *operation;
//   struct Node *node;
// };

struct Node {
  bool visited;
  int value;
  // struct Edge edges[6];
  // int edgeCount;
};

void buildTree(struct ProgramInput *input);

int decimalToOctal(int s);
int replaceNumber(int source, int match, int replacement);
int execute(const struct Operation *op, int value);

int main(int argc, char *argv[]) {
  const char *filePath = argv[1];

  struct ProgramInput *input = parseInput(filePath);

  buildTree(input);

  freeInput(input);

  return 0;
}



struct Node * findOrCreate(int value, struct Node ** nodes, int n){
  
  for (int i = 0; i < n; i++) {
    if (nodes[i]->value == value)
      return nodes[i];
  }

  struct Node * newNode = malloc(sizeof(struct Node));
  // newNode->edgeCount = 6;
  newNode->value = value;
  newNode->visited = false;
  return newNode;
}

void buildTree(struct ProgramInput *input) {

  struct Node *base = malloc(sizeof(struct Node));
  base ->visited = false;
  base->value = 0;

  struct Node ** allNodes = malloc(sizeof(struct Node*) * 100000);
  int allNodesIndex = 0;


  void *queue = createQueue(1000000);
  push(queue, base);

  while (!isQueueEmpty(queue)) {
    struct Node * node = pop(queue);
    node->visited = true;

    for (int i = 0; i < input->Count; i++) {
      const struct Operation *op = input->Operations[i];

      int nextValue = execute(op, node->value);
      struct Node * nextNode = findOrCreate(nextValue, allNodes, allNodesIndex);
      
      // node->edges[i].operation = op;
      // node->edges[i].node= nextNode;

      if (nextNode->visited == false){
          allNodes[allNodesIndex++] = nextNode;
          push(queue, nextNode);
      }
    }
  }


  int total = 0;

  for (int i = 0 ; i < allNodesIndex; i++) {
    total += allNodes[i]->value;
    free(allNodes[i]);
  }

   free(allNodes);

   freeQueue(queue);
  printf("%d\n\n", total);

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

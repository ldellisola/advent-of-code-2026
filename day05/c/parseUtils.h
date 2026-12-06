#ifndef PARSE_UTILS_H
#define PARSE_UTILS_H

#define OP_OCT 'o'
#define OP_BACKSPACE 'b'
#define OP_MULT '*'
#define OP_DIV '/'
#define OP_REPACE '}'
#define OP_APPEND '+'


struct ProgramInput {
    const struct Operation ** Operations;
    int Count;
};

struct Operation {
    char Operator;
    int NumberA;
    int NumberB;
};

int parseNumber(char *text, int n);


// Parses the file, returns the map, heigth and witdh
const struct ProgramInput * parseInput(const char* filename);

void printOperation(struct Operation * op);
void printOperations(struct Operation ** op, int n);


void freeInput(const struct ProgramInput * input);



// Print Input
void printInput(const struct ProgramInput * input);





















#endif // PARSE_UTILS_H
#ifndef PARSE_UTILS_H
#define PARSE_UTILS_H



struct ProgramInput {
    const char ** patterns;
    int patternCount;
};


// Parses the file, returns the map, heigth and witdh
struct ProgramInput * parseInput(const char* filename);


// Print Input
void freeInput(struct ProgramInput * input);





















#endif // PARSE_UTILS_H
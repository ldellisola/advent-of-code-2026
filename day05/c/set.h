#ifndef SET_H
#define SET_H

#include <stdbool.h>



struct Set {
    int capacity;
    int i;
    int* values;
};


struct Set * createSet(int capacity);

bool contains( struct Set * set, int value);

bool tryAdd( struct Set * set, int value);

void add( struct Set * set, int value);

void freeSet( struct Set * set);


#endif
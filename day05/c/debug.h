#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>


#ifdef DEBUG_1_ON
#define DEBUG_1(str,...) printf(str,__VA_ARGS__);

#else
#define DEBUG_1(str,...) 
#endif


#ifdef DEBUG_2_ON
#define DEBUG_2(str,...) printf(str,__VA_ARGS__);
#else
#define DEBUG_2(str,...) 
#endif

#endif
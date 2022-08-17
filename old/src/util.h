#ifndef __UTIL_HEADER__
#define __UTIL_HEADER__


#include "stdint.h"




uint64_t rng        ();
uint64_t rngseed    (uint64_t, uint64_t);
int      loadFile   (char*, char**, int64_t*);
uint64_t hashString (char*);
uint64_t hashStrSize(char*, int);
void     leftpad    (int);


#endif

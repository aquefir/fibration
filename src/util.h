#ifndef __UTIL_HEADER__
#define __UTIL_HEADER__


#include "stdint.h"
#include "stdlib.h"


typedef struct{
	uint64_t	key;
	int			l, r;
	int			ix;
}SortNode;

typedef struct{
	SortNode*	nodes;
	void*		buffer;
	size_t		stride;
	
	int			root, size, fill;
}SortTab;


SortTab		makeSortTab(size_t, int);




typedef struct{
	int*	xs;
	int		len, cap;
}IntList;

IntList makeIntList  (int);
int     growIntList  (IntList*, int);
int     appendIntList(IntList*, int);


typedef struct{
	uint64_t	x, y;
}Bloom128;

int      checkBloom128 (Bloom128 , uint64_t);
void     insertBloom128(Bloom128*, uint64_t);
int      bloom128Fill  (Bloom128);


typedef struct{
	uint64_t	bits[4];
}LSH256;

int		matchLSH	(LSH256, LSH256);






uint64_t rng        ();
uint64_t rngseed    (uint64_t, uint64_t);
int      loadFile   (char*, char**, int64_t*);
uint64_t hashString (char*);
uint64_t hashStrSize(char*, int);
void     leftpad    (int);


#endif

#ifndef __ANALYSIS_HEADER__
#define __ANALYSIS_HEADER__


#include "stdint.h"

#include "struct.h"



typedef struct{
	uint64_t	bits[8];
}Semant;

typedef struct{
	uint8_t*	text;
	uint64_t*	hashes;
	int*		indices;
	int*		counts;
	
	int			tableSize, tableFill, fsize;
}WordTable;





int 		nextLine		(TextFile, int);
int 		getLineTable	(TextFile*);
void		preprocessText	(TextFile*);
int			highlightPos	(TextFile*, int, int);

int			similarity		(Semant, Semant);

uint64_t	hashWord		(uint8_t*, int*, int);
WordTable	makeWordTable	(uint8_t*, int);
int			insertWord		(WordTable*, uint64_t, int);
void		printWordTable	(WordTable);


#endif

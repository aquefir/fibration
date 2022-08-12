#ifndef __TEXT_HEADER__
#define __TEXT_HEADER__


#include "stdint.h"


static const int FRAGSIZE = 1024;

typedef struct{
	char  text[FRAGSIZE];
	int   fill;
	void *next, *last;
}Frag;

typedef struct{
	Frag* f;
	int   ix;
}FragIndex;



FragIndex	getNextLine		(FragIndex);
Frag*		lastFrag		(Frag*);
Frag*		headFrag		(Frag*);
void		freeFrag		(Frag*);
int			sizeFrag		(Frag*);
int			linectFrag		(Frag*);
Frag*		findFrag		(Frag*, int*);
Frag*		breakFrag		(Frag*, int);
Frag*		splitFrag		(Frag*, int);
Frag*		concatFrag		(Frag*, Frag*);
Frag*		copyFrag		(Frag*);
Frag*		removeFrag		(Frag*, int, int);
Frag*		insertFrag		(Frag*, Frag*, int);
int			toText			(Frag*, char**);
int			sliceToText		(Frag*, char**, int, int);
Frag*		toFrag			(char*, int, int);
void		printFrag		(Frag*);
void		printFragStats	(Frag*);



typedef struct{
	uint64_t*	hashes;
	int*		words;
	char*		text;
	
	int			textFill, textSize, fill, tabSize;
}WordTable;

WordTable initWordTable(int, int);




#endif

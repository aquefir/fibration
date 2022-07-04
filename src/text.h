#ifndef __TEXT_HEADER__
#define __TEXT_HEADER__


#include "stdint.h"

#include "textbox.h"


static const int FRAGSIZE = 32;

typedef struct{
	char	text[32];
	int16_t	fill;
}Frag;

typedef struct{
	void	*l, *r;
	int		ls, rs, ll, rl, level, fragct;
}Rope;

typedef struct{
	Rope*		stk[32];
	uint32_t	path;
	int			depth, index, line;
}RopeIterator;


void  ropeIterMake  (RopeIterator*);
int   ropeIterFind  (Rope*, RopeIterator*, int);
int   ropeIterNext  (Rope*, RopeIterator*);
Frag* getIterFrag   (RopeIterator*);

Rope* textToRope	(char*, int, int);
void  printRope		(Rope*);
void  printFrag     (Frag*);
int   ropeLineCount	(Rope*);
int   ropeGetSize   (Rope*);
Rope* rebalanceRope (Rope*);
int   ropeLineIndex (Rope*, int);
char* ropeFlatRange (Rope*, int, int);
int   ropeCopyLine  (Rope*, int, char**);
void  ropeCutRange  (Rope*, int, int);		// Cut
Rope* ropeCopyRange (Rope*, int, int);		// Copy
void  ropePasteRange(Rope*, Rope*, int);	// Paste
void  ropeAddChar   (Rope*, int, char);
void  freeRope      (Rope*);
void  printRopeNode (Rope*, int);



typedef struct{
	uint64_t*	hashes;
	int*		words;
	char*		text;
	
	int			textFill, textSize, fill, tabSize;
}WordTable;

WordTable initWordTable(int, int);




#endif

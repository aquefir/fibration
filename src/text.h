#ifndef __TEXT_HEADER__
#define __TEXT_HEADER__


#include "stdint.h"

#include "textbox.h"


static const int FRAGSIZE = 1024;

typedef struct{
	char	text[1024];
	int16_t	fill;
}Frag;

typedef struct{
	void	*l, *r;
	int		ls, rs, ll, rl, level;
}Rope;






typedef struct{
	uint64_t*	hashes;
	int*		words;
	char*		text;
	
	int			textFill, textSize, fill, tabSize;
}WordTable;

WordTable initWordTable(int, int);




#endif

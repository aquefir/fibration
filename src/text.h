#ifndef __TEXT_HEADER__
#define __TEXT_HEADER__


#include "textbox.h"

typedef struct{
	char*	text;
	int		len, cap;
}Line;

typedef struct{
	Line*	lines;
	int		size, fill;
}Document;

typedef struct{
	Document	doc;
	int			scroll;
}Editor;




Document makeDocument	(int);
Editor   makeEditor  	(Document);
void     drawEditor  	(TextBuilder*, TextBox*, Editor*);
void	 growDocument	(Document*, int);
void	 textToDocument	(Document*, char*, int);


typedef struct{
	uint64_t*	hashes;
	int*		words;
	char*		text;
	
	int			textFill, textSize, fill, tabSize;
}WordTable;

WordTable initWordTable(int, int);




#endif

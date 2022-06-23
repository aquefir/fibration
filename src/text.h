#ifndef __TEXT_HEADER__
#define __TEXT_HEADER__


#include "textbox.h"

typedef enum{
	LF_NO_FLAGS		= 0x0000,
	LF_READ_ONLY	= 0x0001,
	LF_QUOTE		= 0x0002
}LineFlags;

typedef struct{
	char*		text;
	int			len, cap;
	LineFlags	flags;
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

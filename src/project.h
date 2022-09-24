#ifndef __PROJECT_HEADER__
#define __PROJECT_HEADER__


#include "stdint.h"

#include "struct.h"



typedef struct{
	char*	text;
	int		len;
}TextBlock;

typedef struct{
	TextBlock*	files;
	TextBlock*	annots;
	
	int			filect, annotct;
}Project;


int compressText(char*, int);


#endif

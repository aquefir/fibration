#ifndef __PROJECT_HEADER__
#define __PROJECT_HEADER__


#include "stdint.h"

#include "struct.h"


typedef enum{
	BF_NIL		= 0x0000,
	
	BF_DOC_MASK	= 0x1000,
	BF_TXT		= 0x1001,
	BF_CMP_TXT	= 0x1002,
	BF_EPUB		= 0x1003,
	BF_PDF		= 0x1004,
	
	BF_ANT_MASK	= 0x2000,
	BF_ANT		= 0x2001,
	BF_CMP_ANT	= 0x2002
}BlockFlags;

typedef struct{
	BlockFlags	flags;
	char*		text;
	int			len;
}TextBlock;

typedef struct{
	TextBlock*	blocks;
	
	int			filect, annotct;
}Project;


int		compressText	(char*, int);

Project	makeProject		(FibreTable*);
int		writeProject	(Project*, uint8_t*);
Project readProject		(uint8_t*, int);



#endif

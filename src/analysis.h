#ifndef __ANALYSIS_HEADER__
#define __ANALYSIS_HEADER__


#include "stdint.h"

#include "struct.h"





int 		nextLine		(TextFile, int);
int 		getLineTable	(TextFile*);
void		preprocessText	(TextFile*);
int			highlightPos	(TextFile*, int, int);

#endif

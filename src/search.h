#ifndef __SEARCH_HEADER__
#define __SEARCH_HEADER__


#include "stdint.h"

#include "struct.h"




/*
	TODO:
	* text match search in viewed text file
	* text similarity search in viewed text file
	* text match search in viewed annotations
	* text similarity search in viewed annotations
	* tag match search in viewed annotations
	
	
	Tags will just be #tag
*/

void		resetFilter			(FibreTable*);
void		filterAnnotMatch	(FibreTable*);





#endif

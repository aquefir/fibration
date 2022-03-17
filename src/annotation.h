/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#ifndef __ANNOTATION_HEADER__
#define __ANNOTATION_HEADER__

#include <uni/types/int.h>


struct{
	s32 opnLin, opnCol, endLin, endCol;
	u32 color;
	
	/*
	 * TODO: add other useful stuff here
	 */
}annotation;

/*
 * This annotation table should eventually be a more efficient data structure.
 * We'll probably have to have some kind of interval tree, though there's
 * probably some room to just iterate over arrays.
 */
struct{
	struct annotation* anns;
	int                annct, anncap;
}annotation_table;


struct annotation_table make_annotation_table(int);



#endif

/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#ifndef INC__FIBRATION_ANNOTATION_H
#define INC__FIBRATION_ANNOTATION_H

#include <uni/types/int.h>

struct annotation
{
	s32 opnLin, opnCol, endLin, endCol;
	u32 color;

	/*
	 * TODO: add other useful stuff here
	 */
};

/**
 * This annotation table should eventually be a more efficient data structure.
 * We'll probably have to have some kind of interval tree, though there's
 * probably some room to just iterate over arrays.
 *
 * One idea is to use some kind of hybrid data structure. Large highlighted
 * regions could be managed with some kind of interval B-tree, while smaller
 * intervals could be handled with something simpler. For example, if we assume
 * that most (though not all) intervals will be <10 lines long, we can create
 * a list associated with each line, with references to the lists in an array
 * of lines. We would just need to iterate over lines in view, plus another 20
 * lines just outside of the view.
 *
 * Bloom filters could maybe make their way in here too.
 *
 * Of course, this all depends on how efficient it really needs to be.
 */
struct annotation_table
{
	struct annotation * anns;
	ptri annct, anncap;
};

struct annotation_table make_annotation_table( ptri );

#endif /* INC__FIBRATION_ANNOTATION_H */

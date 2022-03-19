/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#include "annotation.h"

#include <stdlib.h>
#include <uni/types/int.h>

void grow_annotation_table( struct annotation_table * tab, ptri size )
{
	struct annotation * tmp = tab->anns;
	ptri i;

	if( size <= tab->anncap )
	{
		return;
	}

	tab->anns = malloc( sizeof( struct annotation ) * size );

	for( i = 0; i < tab->annct; i++ )
	{
		tab->anns[i] = tmp[i];
	}

	free( tmp );
}

struct annotation_table make_annotation_table( ptri size )
{
	struct annotation_table ret;

	ret.anns   = malloc( sizeof( struct annotation ) * size );
	ret.anncap = size;
	ret.annct  = 0;

	return ret;
}

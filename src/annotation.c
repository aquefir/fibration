/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#include <uni/types/int.h>
#include "stdlib.h"

#include "annotation.h"



void grow_annotation_table(struct annotation_table* tab, int size){
	if(size > tab->anncap){
		struct annotation* tmp = tab->anns;
		tab->anns = malloc(sizeof(struct annotation) * size);
		int i;
		for(i = 0; i < tab->annct; i++) tab->anns[i] = tmp[i];
		free(tmp);
	}
}


struct annotation_table make_annotation_table(int size){
	struct annotation_table ret;
	ret.anns   = malloc(sizeof(struct annotation) * size);
	ret.anncap = size;
	ret.annct  = 0;
	return ret;
}

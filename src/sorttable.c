#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "util.h"



/*
	Sorted table
	
	typedef struct{
		uint64_t	key;
		int			l, r;
		int			ix;
	}SortNode;

	typedef struct{
		SortNode*	nodes;
		void*		buffer;
		size_t		stride;
	
		int			root, size, fill;
	}SortTab;

	
	
	SortTab is an array with a binary tree structure layered on top
*/


SortTab	makeSortTab(size_t stride, int size){
	SortTab ret;
	ret.nodes	= malloc(sizeof(SortTab) * size);
	ret.buffer  = malloc(stride          * size);
	ret.stride  = stride;
	ret.root    = -1;
	ret.size    = size;
	ret.fill    = 0;
	return ret;
}






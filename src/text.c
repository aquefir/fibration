#include "stdlib.h"
#include "stdint.h"

#include "text.h"





WordTable initWordTable(int size, int bufferSize){
	WordTable ret;
	ret.text 	 = malloc(sizeof(char    ) * bufferSize);
	ret.hashes	 = malloc(sizeof(uint64_t) *       size);
	ret.words    = malloc(sizeof(int     ) *       size);
	
	for(int i = 0; i < size; i++) ret.hashes[i] = 0;
	
	ret.textFill = 0;
	ret.textSize = bufferSize;
	ret.fill     = 0;
	
	return ret;
}

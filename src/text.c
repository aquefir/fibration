#include "stdlib.h"
#include "stdint.h"

#include "text.h"
#include "util.h"





WordTable initWordTable(int size, int bufferSize){
	WordTable ret;
	ret.text 	 = malloc(sizeof(char    ) * bufferSize);
	ret.hashes	 = malloc(sizeof(uint64_t) *       size);
	ret.words    = malloc(sizeof(int     ) *       size);
	
	for(int i = 0; i < size; i++) ret.hashes[i] = 0;
	
	ret.textFill = 0;
	ret.textSize = bufferSize;
	ret.fill     = 0;
	ret.tabSize  = size;
	
	return ret;
}


int getWordLen(char* word){
	int i = 0;
	while(word[i]){
		if(word[i] <= ' ') return i;
		i++;
	}
	return i;
}


int lookupWord(WordTable* tab, char* word){
	int    len = getWordLen (word);
	uint64_t h = hashStrSize(word, len);
	
	int ix = h % tab->tabSize;
	for(int i = 0; i < tab->tabSize; i++){
		if(tab->hashes[ix] == h){
			return ix;
		}
		ix = (ix+1 >= tab->tabSize)? 0 : ix+1;
	}
	return len;
}

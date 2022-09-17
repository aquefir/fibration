#include "stdio.h"
#include "stdint.h"
#include "stdlib.h"


int loadFile(char* fname, uint8_t** buffer, int* fsize){
	FILE* pFile = fopen(fname, "r");
	size_t result;

	if(pFile == NULL){
		printf("Cannot locate file %s.\n", fname);
		return 1;
	}

	fseek(pFile, 0, SEEK_END);
	*fsize = ftell(pFile);
	rewind(pFile);

	/* allocate memory to contain the whole file: */
	*buffer = malloc(sizeof(uint8_t) * (*fsize));
	if(buffer == NULL){
		printf("Memory error\n", stderr);
		return 2;
	}

	/* copy the file into the buffer: */
	result = fread(*buffer, 1, (*fsize), pFile);
	if(result != (*fsize)){
		printf("Reading error\n", stderr);
		return 3;
	}

	fclose(pFile);

	return 0;
}


int wordchar(char c){
	return ((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z'));
}


uint64_t hashWord(uint8_t* text, int* index, int size){
	int        ix = *index;
	uint64_t hash = 3815701897501;
	for(int     i = ix; i < size; i++){
		uint8_t c = text[i];
		c = ((c >= 'a') && (c <= 'z'))? c : c-('A'-'a');
		if((c >= 'a') && (c <= 'z')){
			hash    = (hash * c * 35789177751299) + 751518860731081;
			int rot = (hash >>  17) % 64;
			hash    = (hash >> rot) | (hash << (64-rot));
			hash   ^= 1837018971089777;
		}else{
			*index = i;
			if(hash == 0) return 7;
			return hash;
		}
	}
	if(hash == 0) return 7;
	return hash;
}


typedef struct{
	uint8_t*	text;
	uint64_t*	hashes;
	int*		indices;
	int*		counts;
	
	int			tableSize, tableFill, fsize;
}WordTable;

WordTable makeWordTable(uint8_t* text, int fsize){
	WordTable ret;
	ret.text      = text;
	ret.fsize     = fsize;
	ret.hashes    = malloc(sizeof(uint64_t) * fsize);
	ret.indices   = malloc(sizeof(int)      * fsize);
	ret.counts    = malloc(sizeof(int)      * fsize);
	ret.tableSize = fsize;
	ret.tableFill = 0;
	for(int i = 0; i < fsize; i++){
		ret.hashes [i] = 0;
		ret.indices[i] = -1;
		ret.counts [i] = 0;
	}
	return ret;
}

int insertWord(WordTable* tab, uint64_t hash, int index){
	int ix = hash % tab->tableSize;
	for(int i = 0; i < tab->tableSize; i++){
		if(!tab->hashes [ix]){
			tab->hashes [ix] = hash;
			tab->indices[ix] = index;
			tab->counts [ix]++;
			tab->tableFill++;
			return ix;
		}else if(tab->hashes[ix] == hash){
			tab->counts[ix]++;
			return ix;
		}
		ix = (ix+1 > tab->tableSize)? 0 : ix+1;
	}
	return 0;
}

void printWordTable(WordTable tab){
	for(int i = 0; i < tab.tableSize; i++){
		if(tab.hashes[i]){
			printf("%16lx [%6i] | ", tab.hashes[i], tab.counts[i]);
			int n = tab.indices[i];
			while(wordchar(tab.text[n])){
				printf("%c", tab.text[n]);
				n++;
			}
			printf("\n");
		}
	}
	printf("Fill: %i\n", tab.tableFill);
}


int main(int argc, char** args){
	for(int i = 1; i < argc; i++){
		uint8_t* text;
		int      size;
		loadFile(args[i], &text, &size);
		
		WordTable tab = makeWordTable(text, size);
		
		for(int j = 0; j < size; j++){
			uint8_t c = text[j];
			if(wordchar(c)){
				int     index = j;
				uint64_t hash = hashWord(text, &j, size);
				insertWord(&tab, hash, index);
			}
		}
		printWordTable(tab);
	}
}

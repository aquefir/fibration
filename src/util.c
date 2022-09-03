#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "util.h"



IntList makeIntList(int size){
	IntList ret;
	ret.xs  = malloc(sizeof(int) * size);
	ret.len = 0;
	ret.cap = size;
	return ret;
}

int growIntList(IntList* lst, int size){
	if(lst->cap < size){
		int* xs = lst->xs;
		lst->xs = malloc(sizeof(int) * size);
		for(int i = 0; i < lst->len; i++) lst->xs[i] = xs[i];
		lst->cap  = size;
		free(xs);
	}
	return lst->cap;
}

int appendIntList(IntList* lst, int x){
	if(lst->len+5 >= lst->cap) growIntList(lst, lst->cap * 2);
	lst->xs[lst->len] = x;
	lst->len++;
	return lst->len-1;
}


uint64_t hashU64(uint64_t val){
	uint64_t hash = val;
	hash  = (hash * 5159830179831) - 3511938889975819;
	hash ^= (hash >> 37) ^ (hash << 11);
	return hash;
}


int checkBloom128(Bloom128 b, uint64_t hash){
	hash = hashU64(hash);
	uint64_t x = 1l << ((hash >>  5) % 64);
	uint64_t y = 1l << ((hash >> 17) % 64);
	return (b.x & x) | (b.y & y);
}


void insertBloom128(Bloom128* b, uint64_t hash){
	hash = hashU64(hash);
	uint64_t x = 1l << ((hash >>  5) % 64);
	uint64_t y = 1l << ((hash >> 17) % 64);
	b->x  |= x;
	b->y  |= y;
}


int bloom128Fill(Bloom128 b){
	return __builtin_popcountl(b.x) + __builtin_popcount(b.y);
}


int		matchLSH(LSH256 a, LSH256 b){
	int ret = 0;
	for(int i = 0; i < 4; i++)
		ret += __builtin_popcountl(a.bits[i] ^ b.bits[i]);
	return ret;
}


uint64_t RNGSTATEA = 839157918718971;
uint64_t RNGSTATEB = 999380912389113;

uint64_t rng(){
	int rot;
	RNGSTATEA = (RNGSTATEA * 735189719777) - 38591739817981;
	RNGSTATEB = (RNGSTATEB * 993851971897) ^ 83878838831753;
	
	rot       =  RNGSTATEA % 64;
	RNGSTATEA = (RNGSTATEA >> rot) | (RNGSTATEA << (64-rot));
	RNGSTATEB = (RNGSTATEB >>  17) ^ (RNGSTATEB <<  41);
	
	RNGSTATEB = (RNGSTATEA & 0x8f91)? RNGSTATEB : RNGSTATEB - RNGSTATEA;
	return RNGSTATEA ^ RNGSTATEB;
}

uint64_t rngseed(uint64_t a, uint64_t b){
	uint64_t x = rng();
	RNGSTATEB ^= b;
	x         += rng();
	RNGSTATEA ^= a;
	return x + rng();
}



int loadFile(char* fname, char** buffer, int64_t* fsize){
	FILE*  pFile = fopen (fname,"r");
	size_t result;
	if (pFile == NULL){ printf("Cannot locate file %s.\n", fname); return 0; }
	fseek (pFile , 0 , SEEK_END);
	*fsize = ftell (pFile);
	rewind (pFile);

	/* allocate memory to contain the whole file: */
	*buffer = malloc((sizeof(char)*(*fsize)) + 4);
	if (buffer == NULL) { printf("Memory error\n"); exit(2); }

	/* copy the file into the buffer: */
	result = fread (*buffer,1,(*fsize),pFile);
	if (result != (*fsize)) { printf("Reading error\n"); exit(3); }
	
	fclose(pFile);
	return 1;
}




uint64_t hashString(char* text){
	uint8_t* txt = (uint8_t*)text;
	int        i = 0;
	uint64_t ret = 93798170789;
	while(txt[i]){
		int rot = (txt[i] ^ ret) % 64;
		ret     = (ret >> rot) | (ret << (64-rot));
		ret    -= (txt[i] * 356189466161110287) + (517846210013319283 ^ i);
        i++;
	}
	ret = ret? ret : i;
	return ret;
}


uint64_t hashStrSize(char* text, int len){
	uint8_t* txt = (uint8_t*)text;
	uint64_t ret = 93798170789;
	int i;
	for(i = 0; i < len; i++){
		int rot = (txt[i] ^ ret) % 64;
		ret     = (ret >> rot) | (ret << (64-rot));
		ret    -= (txt[i] * 356189466161110287) + (517846210013319283 ^ i);
	}
	ret = ret? ret : len;
	return ret;
}


void leftpad(int pad){
	for(int i = 0; i < pad; i++) printf("  ");
}

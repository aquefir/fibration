#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "util.h"
#include "struct.h"
#include "project.h"




int compressText(char* text, int len){
	int counts[256];
	for(int i = 0; i < 256; i++) counts[i] = 0;
	for(int i = 0; i < len; i++){
		uint8_t c = text[i];
		counts [c]++;
	}
	
	printf("========\n");
	for(int i = 0; i < 256; i++){
		if(counts[i]) printf("  %3x : %8i\n", i, counts[i]);
	}
	
	return 0;
}

int decompressText(char* text, int len){
	
	
	return 0;
}


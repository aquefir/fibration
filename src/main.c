#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"
#include "util.h"

#include "SDL2/SDL.h"



int main(int ac, char** av){
	/*
		LOAD FILEs
	*/
	if(ac < 2){
		printf("No files to load\n");
		return 0;
	}
	
	char** 		files = alloca(sizeof(char*  ) * ac);
	int64_t*	sizes = alloca(sizeof(int64_t) * ac);
	
	int loaded = 0;
	for(int i = 1; i < ac; i++){
		if(loadFile   (av[i], &files[i-1], &sizes[i])){
			loaded++;
		}else{
			printf("File %s could not be loaded\n", av[i]);
		}
	}
	
	
}

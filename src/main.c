#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"
#include "util.h"

#include "SDL2/SDL.h"


typedef struct{
	SDL_Window*  window;
	SDL_Surface* screen;
	SDL_Surface* font;

	int h, w;
}Gfx;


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
	
	/*
		INIT SDL
	*/
	Gfx g;
	SDL_Init(SDL_INIT_EVERYTHING);
	g.w      = 1280;
	g.h      =  720;
	g.window = SDL_CreateWindow("Fibration",
				SDL_WINDOWPOS_UNDEFINED,
				SDL_WINDOWPOS_UNDEFINED,
				g.w,
				g.h,
				SDL_WINDOW_SHOWN);
	g.screen = SDL_GetWindowSurface(g.window);
	g.font   = SDL_LoadBMP("font.bmp");



	int cont = 1;
	while(cont){
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			if(e.type == SDL_QUIT) cont = 0;
		}
		
		
		SDL_Delay(16);
	}
	SDL_Quit();
}

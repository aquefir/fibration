#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"
#include "textbox.h"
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
	
	FibreTable ftab = makeFibreTable(ac + 8);
	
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
	
	TextBuilder bd;
	TextBox b = makeTextBox(g.h/12, g.w/8, 0, 0);

	int cont = 1;
	while(cont){
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			if(e.type == SDL_QUIT) cont = 0;
		}
		
		flushTextBox(&b);
		resetTextBuilder(&bd);
		
		resetLineColor  (&bd, &b, 0x7f7f7f, 0       ,  0, -1, -1);
		resetColumnColor(&bd, &b, 0x7f7f7f, 0       , 80, -1, -1);
		
		drawTextBox(&g, &b);
		
		
		SDL_UpdateWindowSurface(g.window);
		SDL_Delay(16);
	}
	SDL_Quit();
}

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
	
	FibreTable ftab = makeFibreTable(ac + 8);
	loadFibreTabFiles(&ftab, &av[1], ac-1);
	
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
	
	g.b = makeTextBox(g.h/12, g.w/8, 0, 0);

	int cont = 1;
	while(cont){
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			if(e.type == SDL_QUIT) cont = 0;
		}
		
		
		drawFibration(&g, &ftab);
		drawTextBox(&g);
		
		
		SDL_UpdateWindowSurface(g.window);
		SDL_Delay(16);
	}
	SDL_Quit();
}

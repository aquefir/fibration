#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"
#include "textbox.h"
#include "project.h"
#include "util.h"

#include "SDL2/SDL.h"




/*
	TODO:
	x load text files
	
	TEXT
	x draw text
	x scroll text
	x scroll bar draw
	* interactive scroll bar
	* highlight text
	* add bookmark
	* text search
	
	NOTE
	* add annotation
	* text entry
	* scroll annotations
	* links
	* text search
	* sequences
	
	HEAT
	x word density heatmap
	x hilbert/zigzag modes
	* entropy
	* text similarity
	* text match
	* annotation density
	
	TIME
	* add timestamps
	* add timeline drawing
	* add multiple timelines
	* zoom in/out
	
	FILE
	* file map
	* project map
	* file lookup
	* add files
	* remove files
	* save project
	* load project
*/


int main(int ac, char** av){
	/*
		LOAD FILEs
	*/
	/*
	if(ac < 2){
		printf("No files to load\n");
		return 0;
	}*/
	
	FibreTable ftab = makeFibreTable(ac + 8);
	loadFibreTabFiles(&ftab, &av[1], ac-1);
	
	/*
	for(int i = 0; i < ac-1; i++){
		printf("%s\n", av[i+1]);
		compressText(ftab.files[i].text, ftab.files[i].len);
	}*/
	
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

	while(ftab.cont){
		updateFibration(&g, &ftab);
		
		
		drawFibration(&g, &ftab);
		drawTextBox(&g);
		
		
		SDL_UpdateWindowSurface(g.window);
		SDL_Delay(16);
	}
	SDL_Quit();
}

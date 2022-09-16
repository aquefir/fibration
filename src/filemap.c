#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"

#include "SDL2/SDL.h"



/*
	The filemap is going to need to be able to read through the files on the
	harddrive, list files in the local project, and add files to the project.

	It should only list directories, .txt, .html, and other supported files.
*/

void updateFilemapTab(FibreTable* ftab, SDL_Event e){

}

void drawFilemapTab(Gfx* g, FibreTable* ftab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	bd->bg   = 0x3f3f3f;
	bd->fg   = 0xffffff;
	bd->line = 2; bd->column = 84;
	printButton(bd, b, "[+ FILE]", 0, 0, 10);
	
	bd->line   = 4;
	bd->column = 84;
	int line   = 0;
	for(int i  = ftab->ftab.scroll; i < ftab->flct; i++){
		printText(bd, b, ftab->files[i].title, 0, 0);
		line++;
		bd->line   = 4 + line;
		bd->column = 84;
	}
}

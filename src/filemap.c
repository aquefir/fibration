#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"
#include "unistd.h"
#include "sys/stat.h"
#include "sys/types.h"
#include "dirent.h"

#include "struct.h"

#include "SDL2/SDL.h"



/*
	The filemap is going to need to be able to read through the files on the
	harddrive, list files in the local project, and add files to the project.

	It should only list directories, .txt, .html, and other supported files.
*/

void updateFilemapTab(FibreTable* ftab, SDL_Event e){
	switch(e.type){
		case SDL_MOUSEWHEEL: {
			if((ftab->mx > 82) && (ftab->mx < 149) && (ftab->my >= 4) && (ftab->my < 26)){
				int line = ftab->ftab.scroll;
				line -= e.wheel.y;
				line = ( line < 0 ) ? 0 : line;
				line = ( line >= ftab->flct )
					? ftab->flct-1
					: line;
				ftab->ftab.scroll = line;
			}
		} break;
		
		case SDL_MOUSEBUTTONDOWN: {
			if( e.button.button == SDL_BUTTON_LEFT ){
				if((ftab->mx > 82) && (ftab->mx < 149) && (ftab->my >= 4) && (ftab->my < 26)){
					int line = ftab->ftab.scroll;
					int ix   = line + ftab->my-5;
					if(ix < ftab->flct) ftab->viewFile = ix;
				}
			}
		} break;
	}
}

void drawFilemapTab(Gfx* g, FibreTable* ftab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	bd->bg   = 0x3f3f3f;
	bd->fg   = 0xffffff;
	bd->line = 2; bd->column = 84;
	printButton(bd, b, "[+ FILE]", 0, 0, 10);
	
	fillColorBox(b, 0x5f5f5f, 83, 4, 22, 66);
	fillColorBox(b, 0       , 84, 5, 20, 64);
	bd->line   = 4;
	bd->column = 84;
	char title[64];
	sprintf(title, "Project files: [%i]\n", ftab->flct);
	printText(bd, b, title, 0, 0);
	
	bd->line   = 5;
	bd->column = 84;
	int line   = 0;
	bd->bg     = 0;
	for(int i  = ftab->ftab.scroll; (i < ftab->flct) && (line < 20); i++){
		bd->fg = (ftab->viewFile == i)? 0xff0000 : 0xffffff;
		printText(bd, b, ftab->files[i].title, 0, 0);
		line++;
		bd->line   = 5 + line;
		bd->column = 84;
	}
}

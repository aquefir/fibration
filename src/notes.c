#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"

#include "SDL2/SDL.h"



/*
	This is going to require a simple text editor with:
	* text entry
	* backspace
	* cut/copy/paste
	* undo/redo
	* highlighting
	* link insertion
	* navigation
	
	Rather than a single large file, this is based on many smaller notes.
*/


void updateNotesTab(FibreTable* ftab, SDL_Event e){

}

void drawNotesTab(Gfx* g, FibreTable* ftab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	bd->bg   = 0x3f3f3f;
	bd->fg   = 0xffffff;
	bd->line = 2; bd->column = 84;
	printButton(bd, b, "[+ NOTE]", 0, 0, 7);
}

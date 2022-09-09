#include "string.h"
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

int drawAnnotation(Gfx* g, int line, Annotation anot){
	if(anot.text == NULL) return 0;
	
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	int x = 82;
	int y = line;
	int h = 2;
	int w = 76;
	fillColorBox(b, 0x3f3f3f, x, y, h, w);
	Rect r = (Rect){.h=2, .w=74, .x=83, .y=y};
	char text[256];
	strcpy(text, anot.text);
	printTextRect(bd, b, text, 0, 0, r);
	return 3;
}



void newAnnotation(Notes* nt){
	if(nt->anct+5 >= nt->ancap){
		Annotation* tmp = nt->annots;
		nt->annots      = malloc(sizeof(Annotation) * nt->ancap * 2);
		for(int i = 0; i < nt->anct; i++) nt->annots[i] = tmp[i];
		free(tmp);
		nt->ancap *= 2;
	}
	nt->annots[nt->anct] = (Annotation){.text=malloc(sizeof(char)*256), 0, 256, 0};
	nt->anct++;
}


void updateNotesTab(FibreTable* ftab, SDL_Event e){
	int anct  = ftab->note.anct;
	int andem = ftab->note.andem;
	if(anct < andem){
		for(int i = anct; i < andem; i++){
			newAnnotation(&ftab->note);
			sprintf(ftab->note.annots[anct].text, ">>== %i ====", i);
		}
	}
	
	switch(e.type){
		case SDL_MOUSEWHEEL: {
			if(ftab->mx > 81){
				int line = ftab->note.scroll;
				line -= e.wheel.y;
				line = ( line < 0 ) ? 0 : line;
				//line = ( line >= tab->files[tab->viewFile].linect )
				//	? tab->files[tab->viewFile].linect-1
				//	: line;
				ftab->note.scroll = line;
			}
		} break;
	}
}

void drawNotesTab(Gfx* g, FibreTable* ftab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	bd->bg   = 0x3f3f3f;
	bd->fg   = 0xffffff;
	bd->line = 2; bd->column = 84;
	printButton(bd, b, "[+ NOTE]", 0, 0, 7);
	
	bd->line   = 4; bd->column = 83;
	int scroll = ftab->note.scroll;
	for(int i  = scroll; i < ftab->note.anct; i++){
		int  y = bd->line;
		bd->line  += drawAnnotation(g, y, ftab->note.annots[i]);
		bd->column = 83;
	}
}




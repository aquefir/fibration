#include "string.h"
#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"

#include "SDL2/SDL.h"





int drawAnnotation(Gfx* g, int line, Notes* nt, int anix, int cursorTime){
	Annotation anot = nt->annots[anix];
	if(anot.entry.text == NULL) return 0;
	
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	int x = 82;
	int y = line;
	Rect r = (Rect){.h=80, .w=74, .x=83, .y=y+1};
	char text[4128];
	text[0]     = '>';
	int len     = dumpEntry(&anot.entry, &text[1], cursorTime);
	text[len+2] = 0; 
	printTextRect(bd, b, text, 0, 0, r);
	
	int h = 2 + (bd->line-y);
	int w = 76;
	fillColorBox(b, 0x3f3f3f, x, y, h, w);
	
	if(nt->select == anix){
		fillTextBox(b, '\xDF', x+1  , y    , 1  , w-2);	// top
		fillTextBox(b, '\xDC', x+1  , y+h-1, 1  , w-2);	// bottom
		fillTextBox(b, '\xDE', x    , y    , h  , 1  );	// left
		fillTextBox(b, '\xDD', x+w-1, y    , h  , 1  );	// right
	}
	
	{
		int l = bd->line, c = bd->column;
		bd->line = y; bd->column = x+w-3;
		bd->fg   = 0xff0000;
		printButton(bd, b, "[x]", 0, 0, 0x307);
		bd->line = l, bd->column = c;
		bd->fg   = 0xffffff;
	}
	
	// PARANOIA: there might be bugs here, though I think I might have fixed them all
	for(int i = 0; i < h; i++){
		if((y+i) < 64)
			nt->anotPos[y+i] = anix;
	}
	
	return 3;
}



void newAnnotation(Notes* nt){
	if(nt->anct+5 >= nt->ancap){
		Annotation* tmp = nt->annots;
		int*		flt = nt->filter;
		nt->annots      = malloc(sizeof(Annotation) * nt->ancap * 2);
		nt->filter		= malloc(sizeof(int       ) * nt->ancap * 2);
		for(int i = 0; i < nt->anct; i++) nt->annots[i] = tmp[i];
		for(int i = 0; i < nt->ftct; i++) nt->filter[i] = flt[i];
		free(tmp);
		free(flt);
		nt->ancap *= 2;
	}
	nt->annots[nt->anct].entry = (Entry){.text=malloc(sizeof(char)*2048), 0, 0, 0, 0, 0, 0, 0, 2048, 32, 68};
	for(int i = 0; i < 2048; i++) nt->annots[nt->anct].entry.text[i] = 0;
	nt->annots[nt->anct].entry.text[0] = 0;
	nt->anct++;
	nt->filter[nt->ftct] = nt->anct-1;
	nt->ftct++;
}


void updateNotesTab(FibreTable* ftab, SDL_Event e){
	int anct  = ftab->note.anct;
	int andem = ftab->note.andem;
	if(anct < andem)
		for(int i = anct; i < andem; i++)
			newAnnotation(&ftab->note);
	
	switch(e.type){
		case SDL_MOUSEWHEEL: {
			if(ftab->mx > 81){
				int line = ftab->note.scroll;
				line -= e.wheel.y;
				line = ( line < 0 ) ? 0 : line;
				line = ( line >= ftab->note.ftct )
					? ftab->note.ftct-1
					: line;
				ftab->note.scroll = line;
			}
		} break;
		
		case SDL_MOUSEBUTTONDOWN: {
			if( e.button.button == SDL_BUTTON_LEFT ){
				int x  = (e.button.x-4) /  8;
				int y  =  e.button.y    / 12;
				
				if(ftab->ctrl && (x >= 82) && (x < 158) && (y > 4)){
					if(ftab->note.anotPos[y] == ftab->note.select){
						// Text highlighting and other functions
					}else if(ftab->note.anotPos[y] != -1){
						ftab->note.scroll = ftab->note.anotPos[y];
						ftab->note.select = ftab->note.anotPos[y];
						ftab->entrymode   = ETM_ANOT;
					}
				}else if(ftab->ctrl && (x >= 82) && (y < 4)){
					ftab->entrymode   = ETM_NBAR;
					ftab->note.select = -1;
				}
			}
		}break;
	}
}

void drawNotesTab(Gfx* g, FibreTable* ftab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	int cursorTime  = (ftab->timer / 32) & 1;
	
	{
		fillColorBox(b, 0x5f5f5f, 81, 1, 4, 79);
		fillColorBox(b, 0x3f3f3f, 82, 2, 2, 77);
		Rect r = (Rect){.h=2, .w=75, .x=82, .y=2};
		char text[512];
		text[0]     = '>';
		int len     = dumpEntry(&ftab->note.textbar, &text[1], cursorTime && (ftab->entrymode == ETM_NBAR));
		text[len+2] = 0; 
		printTextRect(bd, b, text, 0, 0, r);
		
		bd->fg   = (ftab->note.noteMode == NM_TAG_MATCH)? 0x00ffff : 0x007f7f;
		bd->line = 4; bd->column = 83;
		printButton(bd, b, "[? TAG]", 0, 0, 0x300);
		
		bd->fg   = (ftab->note.noteMode == NM_TXT_MATCH)? 0xff00ff : 0x7f007f;
		bd->column =  93;
		printButton(bd, b, "[? TXT]", 0, 0, 0x301);
		
		bd->fg   = (ftab->note.noteMode == NM_TXT_SIMIL)? 0xffff00 : 0x7f7f00;
		bd->column = 103;
		printButton(bd, b, "[? SIM]", 0, 0, 0x302);
		
		bd->fg   = (ftab->note.noteMode == NM_TAG_INSRT)? 0x5f5fff : 0x3f3f7f;
		bd->line = 4; bd->column = 113;
		printButton(bd, b, "[+ TAG]", 0, 0, 0x303);
		
		bd->fg   = (ftab->note.noteMode == NM_SEQ_INSRT)? 0x5fff5f : 0x3f7f3f;
		bd->column = 123;
		printButton(bd, b, "[+ SEQ]", 0, 0, 0x304);
		
		bd->fg   = (ftab->note.noteMode == NM_LNK_INSRT)? 0xff5f5f : 0x7f3f3f;
		bd->column = 133;
		printButton(bd, b, "[+ LNK]", 0, 0, 0x305);
		
		bd->fg   = 0xffffff;
		bd->column = 155;
		printButton(bd, b, "[>>]", 0, 0, 0x306);
	}
	
	bd->bg   = 0x3f3f3f;
	bd->fg   = 0xffffff;
	bd->line = 6; bd->column = 84;
	printButton(bd, b, "[+ NOTE]", 0, 0, 7);
	
	bd->line = 6; bd->column = 94;
	printButton(bd, b, "[+ SEQ]" , 0, 0, 0x310);
	
	bd->column = 140;
	char num[256];
	sprintf(num, ">%i  @%i  =%i", ftab->note.select, ftab->note.scroll, ftab->note.anct);
	printText(bd, b, num, 0, 0);
	
	bd->line   = 8; bd->column = 83;
	int scroll = ftab->note.scroll;
	for(int i  = 0;      i < 64; i++) ftab->note.anotPos[i] = -1;
	for(int i  = scroll; i < ftab->note.ftct; i++){
		int  y = bd->line;
		bd->line  += drawAnnotation(g, y, &ftab->note, ftab->note.filter[i], cursorTime && (ftab->note.annots[i].entry.activemarker == ftab->activemarker));
		bd->column = 83;
	}
	
}




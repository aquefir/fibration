#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"
#include "textbox.h"

#include "SDL2/SDL.h"





void drawHighlightFile(Gfx* g, TextFile* f, Highlight* hs, int hct, Bookmark* bs, int bct){
	/*
		Draw text from textfile, at scroll position, with highlights and bookmarks.
		
		Highlights with color 0 should be ignored, we'll use those as gaps to
		make random insertion easier while maintaining sorting property.
		
		Bookmarks are just a colored symbol on the side next to the textline.
		Clicking it should filter annotations to just those at the bookmark.
	*/
	
	int line    = 1;
	int column  = 1;
	int initpos = f->drawlines[f->scroll];
	for(int i   = initpos; (i < f->len) && (line < 60); i++){
		uint8_t c = f->text[i];
		int    ix = (line * 160) + column;
		if((ix < (60 * 160)) && (ix > 160)){
			if(c == '\n'){
				column = 1;
				line++;
			}else if(c <= ' ') {
				column++;
			}else if(c >  127){
				g->b.text[ix] = 254;
				g->b.fg  [ix] = 0xffffff;
				g->b.bg  [ix] = 0;
				column++;
			}else{
				g->b.text[ix] = c;
				g->b.fg  [ix] = 0xffffff;
				g->b.bg  [ix] = 0;
				column++;
			}
			if(column > 79){
				column = 1;
				line++;
			}
		}
	}
	
	for(int i = 0; i < bct; i++){
		int scroll = f->scroll;
		if(bs[i].line >= scroll){
			if(bs[i].line-scroll < 59){
				int ix = (bs[i].line+1-scroll) * 160;
				if((ix < (60 * 160)) && (ix > 160)){
					g->b.text[ix] = 15;
					g->b.fg  [ix] = 0xcf0000;
				}
			}
		}
	}
}



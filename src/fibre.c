#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "util.h"
#include "struct.h"
#include "textbox.h"
#include "analysis.h"






FibreTable makeFibreTable(int filect){
	FibreTable ret;
	// Data structures
	ret.files			= malloc(sizeof(TextFile	) * filect);
	ret.annotations		= malloc(sizeof(Annotation	) * filect * 1024);
	ret.highlights		= malloc(sizeof(Highlight	) * filect * 1024);
	ret.links			= malloc(sizeof(Link		) * filect *  512);
	ret.sequences		= malloc(sizeof(Sequence	) * filect *  256);
	ret.timestamps		= malloc(sizeof(Timestamp	) * filect *  256);
	ret.timelines		= malloc(sizeof(Timeline	) * filect *    4);
	
	ret.flct = 0;	ret.flcap = filect;
	ret.anct = 0;	ret.ancap = filect * 1024;
	ret.hict = 0;	ret.hicap = filect * 1024;
	ret.lkct = 0;	ret.lkcap = filect *  512;
	ret.sqct = 0;	ret.sqcap = filect *  256;
	ret.tsct = 0;	ret.tscap = filect *  256;
	ret.tlct = 0;	ret.tlcap = filect *    4;
	
	// Interface
	ret.viewFile		=  0;
	ret.viewAnnotation	=  0;
	
	ret.hl_opn			= -1;
	ret.hl_end			= -1;
	ret.cont			=  1;
	
	return ret;
}


void growFibreTable(FibreTable* tab, int fl, int an, int hi, int lk, int sq, int ts, int tl){
	if(fl > tab->flcap){
		TextFile* tmp = tab->files;
		tab->files    = malloc(sizeof(TextFile	) * fl);
		for(int i = 0; i < tab->flct; i++) tab->files[i] = tmp[i];
		free(tmp);
		tab->flcap = fl;
	}
	
	if(an > tab->ancap){
		Annotation* tmp 	= tab->annotations;
		tab->annotations    = malloc(sizeof(Annotation) * an);
		for(int i = 0; i < tab->anct; i++) tab->annotations[i] = tmp[i];
		free(tmp);
		tab->ancap = an;
	}
	
	if(hi > tab->hicap){
		Highlight* tmp 	= tab->highlights;
		tab->highlights = malloc(sizeof(Highlight) * hi);
		for(int i = 0; i < tab->hict; i++) tab->highlights[i] = tmp[i];
		free(tmp);
		tab->hicap = hi;
	}
	
	if(lk > tab->lkcap){
		Link* tmp 	= tab->links;
		tab->links  = malloc(sizeof(Link	) * lk);
		for(int i = 0; i < tab->lkct; i++) tab->links[i] = tmp[i];
		free(tmp);
		tab->lkcap = lk;
	}
	
	if(sq > tab->sqcap){
		Sequence* tmp  = tab->sequences;
		tab->sequences = malloc(sizeof(Sequence	) * sq);
		for(int i = 0; i < tab->sqct; i++) tab->sequences[i] = tmp[i];
		free(tmp);
		tab->sqcap = sq;
	}
	
	if(ts > tab->tscap){
		Timestamp* tmp  = tab->timestamps;
		tab->timestamps = malloc(sizeof(Timestamp	) * ts);
		for(int i = 0; i < tab->tsct; i++) tab->timestamps[i] = tmp[i];
		free(tmp);
		tab->tscap = ts;
	}
	
	if(tl > tab->tlcap){
		Timeline* tmp  = tab->timelines;
		tab->timelines = malloc(sizeof(Timeline	) * tl);
		for(int i = 0; i < tab->tlct; i++) tab->timelines[i] = tmp[i];
		free(tmp);
		tab->tlcap = tl;
	}
}


int loadFibreTabFiles(FibreTable* tab, char** filepaths, int filect){
	growFibreTable(tab, filect, 0, 0, 0, 0, 0, 0);
	
	int loaded = 0;
	for(int i = 0; i < filect; i++){
		if(loadFile(filepaths[i], &tab->files[i].text, &tab->files[i].len)){
			tab->files[i].scroll = 0;
			getLineTable  (&tab->files[i]);
			preprocessText(&tab->files[i]);
			loaded++;
		}else{
			printf("File %s could not be loaded\n", filepaths[i]);
		}
	}
	
	tab->flct = filect;
	
	return loaded;
}



void drawFibration(Gfx* g, FibreTable* tab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	flushTextBox(b);
	resetTextBuilder(bd);
		
	resetLineColor  (bd, b, 0x7f7f7f, 0       ,  0, -1, -1);
	resetColumnColor(bd, b, 0x7f7f7f, 0       , 80, -1, -1);
	
	bd->bg   = 0x3f3f3f;
	if(tab->viewFile <= 0) bd->fg = 0x7f7f7f;
	bd->line = 0; bd->column = 1;
	printButton(bd, b, "[\x11]", 0, 0, 1);
	bd->fg = 0xffffff;
	
	if(tab->viewFile+1 >= tab->flct) bd->fg = 0x7f7f7f;
	bd->line = 0; bd->column = 76;
	printButton(bd, b, "[\x10]", 0, 0, 2);
	bd->bg   = 0;
	bd->fg = 0xffffff;
	
	bd->line   = 0;
	bd->column = 0;
	int vf     = tab->viewFile;
	int lnix   = tab->files[vf].drawlines[tab->files[vf].scroll];
	
	Rect r = (Rect){.x=1, .y=1, .h=b->h-1, .w=(b->w/2)-1, .opn=tab->hl_opn, .end=tab->hl_end};
	if(tab->hl_on && (tab->hl_opn > tab->hl_end) && (tab->hl_end != -1) && (tab->hl_opn != -1)){
		int tmp = r.opn;
		r.opn   = r.end;
		r.end   = tmp;
	}
	printTextRect(bd, b, &tab->files[vf].text[lnix], 1, 1, r);
}


void updateFibration(Gfx* g, FibreTable* tab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;

	SDL_Event e;
	while(SDL_PollEvent(&e)){
		switch(e.type){
			case SDL_QUIT : tab->cont = 0; break;
		
			case SDL_MOUSEWHEEL: {
				int line = tab->files[tab->viewFile].scroll;
				line -= e.wheel.y;
				line = ( line < 0 ) ? 0 : line;
				line = ( line >= tab->files[tab->viewFile].linect )
					? tab->files[tab->viewFile].linect-1
					: line;
				tab->files[tab->viewFile].scroll = line;
				//printf("SCROLL=%i\n", tab->files[tab->viewFile].scroll);
			} break;
			
			case SDL_MOUSEBUTTONDOWN: {
				if( e.button.button == SDL_BUTTON_LEFT ){
					int x  = e.button.x /  8;
					int y  = e.button.y / 12;
					
					printf("v %i %i\n", x, y);
					
					int ix = (y * g->w) + x;
					if(b->icon[ix] == ICON_BUTTON){
						int fn = b->func[ix];
						
						switch(fn){
							case 1 : {
								tab->viewFile--;
								if(tab->viewFile < 0) tab->viewFile = 0;
							} break;
							case 2 : {
								tab->viewFile++;
								if(tab->viewFile >= tab->flct) tab->viewFile = tab->flct-1;
							} break;
						}
					}else if((x < 80) && (y >= 1)){
						int ny    = y-1;
						int line  = ny + tab->files[tab->viewFile].scroll;
						int pos   = highlightPos(&tab->files[tab->viewFile], line, x);
						tab->hl_opn = pos;
						tab->hl_end = -1;
						tab->hl_on  =  1;
					}
				}
			} break;
			
			case SDL_MOUSEMOTION:{
				int x  = e.button.x /  8;
				int y  = e.button.y / 12;
				
				if(tab->hl_on){
					int ny   = y-1;
					int nx   = (x >= 80)? 79 : x;
					int line = ny + tab->files[tab->viewFile].scroll;
					int pos  = highlightPos(&tab->files[tab->viewFile], line, nx);
				
					tab->hl_end = pos;
				}
			
			} break;
			
			case SDL_MOUSEBUTTONUP: {
				if( e.button.button == SDL_BUTTON_LEFT ) {
					int x  = e.button.x /  8;
					int y  = e.button.y / 12;
					
					printf("^ %i %i\n", x, y);
					
					int ix = (y * g->w) + x;
					if((x < 80) && (y >= 1)){
						int ny   = y-1;
						int nx   = (x >= 80)? 79 : x;
						int line = ny + tab->files[tab->viewFile].scroll;
						int pos  = highlightPos(&tab->files[tab->viewFile], line, nx);
						
						if(tab->hl_on){
							tab->hl_end = pos;
							if(tab->hl_end < tab->hl_opn){
								int tmp     = tab->hl_opn;
								tab->hl_opn = tab->hl_end;
								tab->hl_end = tmp;
							}
							tab->hl_on = 0;
						}
					}
				}
			} break;
		}
	}
}




/*
	TODO:
	x load text files
	x draw text
	+ scroll/highlight text
	* add annotation
	* annotation text entry
	* add link
	* add sequence
	* add timeline
	* add timestamp
	* follow link/sequence
	* search string in file
	* search string in annotations
	* write annotations to file
	* load annotations
	* MVP
*/















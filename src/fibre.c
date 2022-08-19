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
	ret.viewFile		= 0;
	ret.viewAnnotation	= 0;
	
	ret.cont			= 1;
	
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
			loaded++;
		}else{
			printf("File %s could not be loaded\n", filepaths[i]);
		}
	}
	
	return loaded;
}



void drawFibration(Gfx* g, FibreTable* tab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	flushTextBox(b);
	resetTextBuilder(bd);
		
	resetLineColor  (bd, b, 0x7f7f7f, 0       ,  0, -1, -1);
	resetColumnColor(bd, b, 0x7f7f7f, 0       , 80, -1, -1);
	
	bd->line = 1;
	int vf   = tab->viewFile;
	int lnix = nextLine(tab->files[vf], tab->files[vf].scroll);
	
	printText(bd, b, &tab->files[vf].text[lnix], 1, 1);
}


void updateFibration(FibreTable* tab){
	SDL_Event e;
	while(SDL_PollEvent(&e)){
		switch(e.type){
			case SDL_QUIT : tab->cont = 0; break;
		
			case SDL_MOUSEWHEEL: {
				// This is definitely not correct, but is close enough for now
				int line = 0;
				line -= e.wheel.y;
				line = ( line < 0 ) ? 0 : line;
				line = ( line > tab->files[tab->viewFile].len )
					? tab->files[tab->viewFile].len
					: line;
				tab->files[tab->viewFile].scroll += line;
				printf("SCROLL=%i\n", tab->files[tab->viewFile].scroll);
			}
			break;
		}
	}
}




/*
	TODO:
	* load text files
	* draw text
	* scroll/highlight text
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















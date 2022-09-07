#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"
#include "analysis.h"

#include "SDL2/SDL.h"



/*
	This is meant for visualizations of text files and their annotations.
	
	Some ideas
	* annotation density
	* word density
	* word length
	* entropy
	* similarity to input text
	* match on input text
	* color categorization (LSH)
	
	Drawing modes
	* zigzag
	* hilbert
*/


void updateHeatmapView(FibreTable* ftab){
	if((ftab->viewFile  != ftab->hmap.file)
	|| (ftab->hmap.view != ftab->hmap.mode)){
		ftab->hmap.file = ftab->viewFile;
		ftab->hmap.mode = ftab->hmap.view;
		
		switch(ftab->hmap.mode){
			case HMM_ANOT_DENS : {} break;
			case HMM_WORD_DENS : {} break;
			case HMM_WORD_LNGT : {} break;
			case HMM_ENTROP_TX : {} break;
			case HMM_SIM_SAMPL : {} break;
			case HMM_MTX_SAMPL : {} break;
			case HMM_LSH_CATEG : {} break;
		}
	}
}


void updateHeatmapTab(FibreTable* ftab, SDL_Event e){
	
}

void drawHeatmapTab(Gfx* g, FibreTable* ftab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	bd->bg   = 0x3f3f3f;
	bd->fg   = 0xffffff;
	bd->line = 2; bd->column = 84;
	printButton(bd, b, "[+ HEAT]", 0, 0, 8);
	
	fillOverlayBox(b, 96, 20, 22, 32);
}

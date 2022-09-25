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

void hilbertRot(int n, int *x, int* y, int rx, int ry){
	if(ry == 0){
		if(rx == 1){
			*x = (n-1) - *x;
			*y = (n-1) - *y;
		}
		int tmp = *x;
		*x = *y;
		*y = tmp;
	}
}

void hilbert(int n, int d, int* x, int* y){
	int rx, ry, t=d;
	*x = 0;
	*y = 0;
	for(int i = 1; i < n; i *= 2){
		rx = 1 & (t/2);
		ry = 1 & (t ^ rx);
		hilbertRot(i, x, y, rx, ry);
		*x += i * rx;
		*y += i * ry;
		t  /= 4;
	}
}




void annotDensityHmap(FibreTable* ftab){
	TextFile* txt = &ftab->files[ftab->hmap.file];
	
	
}

void wordDensityHmap(FibreTable* ftab){
	TextFile* txt = &ftab->files[ftab->hmap.file];
	ftab->hmap.drawmode++;

	int ws[65536];

	int mx     = 0;
	int ix     = 0;
	int stride = txt->len / 65536;
	stride     = (stride > 32)? stride : 32;
	int skip   = 65536 / (txt->len / stride);
	
	for(int i  = 0; i < 65536; i++){
		ws[i] = 0;
		for(int j = 0; j < stride; j++){
			if((ix > 0) && (ix < txt->len))
				if((txt->text[ix-1] <= 32) && (txt->text[ix] > 32)) ws[i]++;
			ix++;
		}
		mx = (mx > ws[i])? mx : ws[i];
	}
	
	mx = (mx < 1)? 1 : mx;
	int scale = 0xff00 / mx;
	
	if(skip > 0){
		ix = 0;
		for(int i = 0; i < 65536; i++){
			for(int j = 0; j < skip; j++)
				ftab->hmap.map[ix+j] = (((ws[i] * scale) & 0xff00) >> 8) * 0x010101;
			ix += skip;
			if(ix > 65536) i = 65536;
		}
	}else{
		for(int i = 0; i < 65536; i++)
			ftab->hmap.map[i] = (((ws[i] * scale) & 0xff00) >> 8) * 0x010101;
	}
	
	// This is kinda broken
	int lnix = txt->drawlines[txt->scroll];
	ftab->hmap.map[(lnix / stride)-1] = 0xff00ff;
	ftab->hmap.map[(lnix / stride)  ] = 0xff00ff;
	ftab->hmap.map[(lnix / stride)+1] = 0xff00ff;
}



void updateHeatmapView(FibreTable* ftab){
	if((ftab->viewFile  != ftab->hmap.file)
	|| (ftab->hmap.view != ftab->hmap.mode)){
		ftab->hmap.file = ftab->viewFile;
		ftab->hmap.mode = ftab->hmap.view;
		
		switch(ftab->hmap.mode){
			case HMM_ANOT_DENS : {annotDensityHmap(ftab);} break;
			case HMM_WORD_DENS : {wordDensityHmap (ftab);} break;
			case HMM_WORD_LNGT : {} break;
			case HMM_ENTROP_TX : {} break;
			case HMM_SIM_SAMPL : {} break;
			case HMM_MTX_SAMPL : {} break;
			case HMM_LSH_CATEG : {} break;
		}
	}
}


void updateHeatmapTab(FibreTable* ftab, SDL_Event e){
	updateHeatmapView(ftab);
	
	switch(e.type){
		case SDL_MOUSEBUTTONDOWN: {
			if( e.button.button == SDL_BUTTON_LEFT ){
				int x  = (e.button.x-4) /  8;
				int y  =  e.button.y    / 12;
				
				if(ftab->ctrl && (x >= 82) && (y < 4)){
					ftab->entrymode   = ETM_HBAR;
					ftab->note.select = -1;
				}
			}
		}break;
	}
}

void drawHeatmapTab(Gfx* g, FibreTable* ftab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	int cursorTime  = (ftab->timer / 32) & 1;
	
	bd->bg   = 0x3f3f3f;
	bd->fg   = 0xffffff;
	//bd->line = 2; bd->column = 84;
	//printButton(bd, b, "[+ HEAT]", 0, 0, 8);
	{
		fillColorBox(b, 0x5f5f5f, 81, 1, 4, 79);
		fillColorBox(b, 0x3f3f3f, 82, 2, 2, 77);
		Rect r = (Rect){.h=2, .w=75, .x=82, .y=2};
		char text[512];
		text[0]     = '>';
		int len     = dumpEntry(&ftab->hmap.textbar, &text[1], cursorTime && (ftab->entrymode == ETM_HBAR));
		text[len+2] = 0; 
		printTextRect(bd, b, text, 0, 0, r);
		
		
		bd->fg   = 0xffffff;
		bd->column = 155; bd->line = 4;
		printButton(bd, b, "[>>]", 0, 0, 0x101);
	}
	
	int hx = 96;
	int hy = 20;
	fillOverlayBox(b, hx, hy, 22, 32);
	bd->line = hy-2; bd->column = hx;
	if(ftab->hmap.hilbert)
		printButton(bd, b, "[HILBERT]", 0, 0, 0x100);
	else
		printButton(bd, b, "[ZIG ZAG]", 0, 0, 0x100);
	
	if(ftab->drawmode != ftab->hmap.drawmode){
		int ix = (hy * 12 * g->w) + (hx * 8);
		for(int i = 0; i < 256; i++){
			for(int j = 0; j < 256; j++){
				int x = j, y = i;
				if(ftab->hmap.hilbert) hilbert(256, (i*256)+j, &x, &y);
				b->overlay[ix+(y * g->w)+x] = ftab->hmap.map[(i*256)+j];
			}
		}
		ftab->drawmode = ftab->hmap.drawmode;
	}
	
	
	
}

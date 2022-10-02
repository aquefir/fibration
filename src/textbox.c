#include "stdint.h"
#include "string.h"
#include "stdio.h"
#include "assert.h"

#include "SDL2/SDL.h"

#include "textbox.h"









TextBox makeTextBox(int h, int w, int x, int y){
	TextBox ret;
	int i;
	
	ret.h = h;
	ret.w = w;
	ret.x = x;
	ret.y = y;
	ret.textA = malloc(sizeof(uint8_t ) * h * w);
	ret.bgA   = malloc(sizeof(uint32_t) * h * w);
	ret.fgA   = malloc(sizeof(uint32_t) * h * w);
	ret.funcA = malloc(sizeof(uint32_t) * h * w);
	ret.iconA = malloc(sizeof(Icon    ) * h * w);
	
	ret.textB = malloc(sizeof(uint8_t ) * h * w);
	ret.bgB   = malloc(sizeof(uint32_t) * h * w);
	ret.fgB   = malloc(sizeof(uint32_t) * h * w);
	ret.funcB = malloc(sizeof(uint32_t) * h * w);
	ret.iconB = malloc(sizeof(Icon    ) * h * w);
	
	ret.overlay = malloc(sizeof(uint32_t) * h * 12 * w * 8);
	for(int i = 0; i < (h*12*w*8); i++) ret.overlay[i] = 0;//((i / 8) % 3)? 0xff00ff : 0x00ff00;
	
	ret.text  = ret.textA;
	ret.bg    = ret.bgA;
	ret.fg    = ret.fgA;
	ret.func  = ret.funcA;
	ret.icon  = ret.iconA;
	ret.flip  = 0;
	
	for(i = 0; i < (h * w); i++){
		ret.textA[i] = 0;
		ret.bgA  [i] = 0;
		ret.fgA  [i] = 0xffffff;
		ret.funcA[i] = 0;
		ret.iconA[i] = ICON_VOID;
		
		ret.textB[i] = 0;
		ret.bgB  [i] = 0;
		ret.fgB  [i] = 0xffffff;
		ret.funcB[i] = 0;
		ret.iconB[i] = ICON_VOID;
	}
	return ret;
}


int printText(TextBuilder* bd, TextBox* b, char* txt, int lineWrap, int colWrap){
	int i = 0;
	while(txt[i]){
		if(txt[i] == '\n'){
			bd->line++;
			bd->column = 0;
		}else if(txt[i] == '\t'){
			bd->column += 2;
			if(bd->column >= b->w){
				if(!colWrap) return 0;
				bd->column = 0;
				bd->line++;
				if(bd->line >= b->h){
					if(!lineWrap) return 0;
					bd->line = 0;
				}
			}
		}else{
			int ix = (bd->line * b->w) + bd->column;
			if( ix < (b ->h    * b->w)){
				b->text[ix] = txt[i];
				b->bg  [ix] = bd->bg;
				b->fg  [ix] = bd->fg;
				b->icon[ix] = ICON_TEXT;
			}else{
				return 1;
			}
		}
		bd->column++;
		if(bd->column >= b->w){
			if(!colWrap) return 0;
			bd->column = 0;
			bd->line++;
			if(bd->line >= b->h){
				if(!lineWrap) return 0;
				bd->line = 0;
			}
		}
		i++;
	}
	return 1;
}


int printTextRect(TextBuilder* bd, TextBox* b, char* txt, int lineWrap, int colWrap, Rect r){
	int i = 0;
	bd->line   = r.y;
	bd->column = r.x;
	
	int cstop  = r.x + r.w;
	int lstop  = r.y + r.h;
	while(txt[i]){
		if(txt[i] == '\n'){
			bd->line++;
			bd->column = r.x;
		}else if(txt[i] == '\t'){
			bd->column += 2;
			if(bd->column >= cstop){
				if(!colWrap) return 0;
				bd->column = r.x;
				bd->line++;
				if(bd->line >= lstop){
					if(!lineWrap) return 0;
					bd->line = r.y;
				}
			}
		}else{
			int ix = (bd->line * b->w) + bd->column;
			if( ix < (b ->h    * b->w)){
				b->text[ix] = txt[i];
				b->bg  [ix] = bd->bg;
				b->fg  [ix] = bd->fg;
				b->icon[ix] = ICON_TEXT;
			}else{
				return 1;
			}
		}
		bd->column++;
		if(bd->column >= cstop){
			if(!colWrap) return 0;
			bd->column = r.x;
			bd->line++;
			if(bd->line >= lstop){
				if(!lineWrap) return 0;
				bd->line = r.y;
			}
		}
		i++;
	}
	return 1;
}


int printSpace(TextBuilder* bd, TextBox* b, int len, int lineWrap, int colWrap){
	for(int i = 0; i < len; i++){
		int ix = (bd->line * b->w) + bd->column;
		if( ix < (b ->h    * b->w)){
			b->text[ix] = ' ';
			b->bg  [ix] = bd->bg;
			b->fg  [ix] = bd->fg;
			b->icon[ix] = ICON_VOID;
		}
		
		bd->column++;
		if(bd->column >= b->w){
			if(!colWrap) return 0;
			bd->column = 0;
			bd->line++;
			if(bd->line >= b->h){
				if(!lineWrap) return 0;
				bd->line = 0;
			}
		}
	}
	return 1;
}

int printTextSize(TextBuilder* bd, TextBox* b, char* txt, int len, int lineWrap, int colWrap){
	char* text = alloca(sizeof(char) * (len+1));
	for(int  i = 0; i < len; i++) text[i] = txt[i];
	text[len]  = 0;
	return printText(bd, b, text, lineWrap, colWrap);
}

int printNumber(TextBuilder* bd, TextBox* b, int n, int len, int lineWrap, int colWrap){
	char* txt = alloca(sizeof(char) * (len+1));
	txt[len]  = 0;
	for(int i = 0;     i < len; i++) txt[i] = ' ';
	for(int i = len-1; i >=  0; i--){
		if(n == 0){
			txt[i] = (i == len-1)? '0' : ' ';
		}else{
			txt[i] = '0' + (n % 10);
			n      = n / 10;
		}
	}
	return printText(bd, b, txt, lineWrap, colWrap);
}


void setTextColor(TextBuilder* bd, uint32_t bg, uint32_t fg){
	bd->bg = bg;
	bd->fg = fg;
}


void fillOverlayBox(TextBox* b, int x, int y, int h, int w){
	for(int i = 0; i < h; i++){
		for(int j = 0; j < w; j++){
			int ax = x + j;
			int ay = y + i;
			int ai = (ay * b->w) + ax;
			b->icon[ai] = ICON_OVERLAY;
		}
	}
}


void fillColorBox(TextBox* b, uint32_t bg, int x, int y, int h, int w){
	for(int i = 0; i < h; i++){
		for(int j = 0; j < w; j++){
			int ax = x + j;
			int ay = y + i;
			int ai = (ay * b->w) + ax;
			if((ay < b->h) && (ax < b->w))
				b->bg[ai] = bg;
		}
	}
}


void fillTextBox(TextBox* b, char c, int x, int y, int h, int w){
	for(int i = 0; i < h; i++){
		for(int j = 0; j < w; j++){
			int ax = x + j;
			int ay = y + i;
			int ai = (ay * b->w) + ax;
			if((ay < b->h) && (ax < b->w))
				b->text[ai] = c;
		}
	}
}


void setTextPos(TextBox* b, char c, int x, int y){
	int ax = x;
	int ay = y;
	int ai = (ay * b->w) + ax;
	if((ay < b->h) && (ax < b->w))
		b->text[ai] = c;
}


void resetLineColor(TextBuilder* bd, TextBox* b, uint32_t bg, uint32_t fg, int line, int max, int min){
	int ix = line * b->w;
	int i;
	if(max >= 0)
		max   = (max > b->w)? b->w : max;
	else
		max   = b->w;
	if(min >= 0)
		min   = (min <    0)?    0 : min;
	else
		min   = 0;
	for(i = min; i < max; i++){
		if( ix < (b ->h    * b->w)){
			b->bg  [ix+i] = bg;
			b->fg  [ix+i] = fg;
			b->icon[ix+i] = ICON_VOID;
			b->func[ix+i] = 0;
		}
	}
}

void resetColumnColor(TextBuilder* bd, TextBox* b, uint32_t bg, uint32_t fg, int column, int max, int min){
	int ix = column;
	int i;
	if(max >= 0)
		max   = (max > b->w)? b->w : max;
	else
		max   = b->h;
	if(min >= 0)
		min   = (min <    0)?    0 : min;
	else
		min   = 0;
	for(i = min; i < max; i++){
		if( ix < (b ->h    * b->w)){
			b->bg  [ix] = bg;
			b->fg  [ix] = fg;
			b->icon[ix] = ICON_VOID;
			b->func[ix] = 0;
			ix       += b->w;
		}
	}
}

void resetTextBuilder(TextBuilder* bd){
	bd->bg    = 0;
	bd->fg    = 0xffffff;
	bd->line  = 0;
	bd->column= 0;
}


int printButton(TextBuilder* bd, TextBox* b, char* txt, int lineWrap, int colWrap, uint32_t fn){
	int i = 0;
	while(txt[i]){
		if(txt[i] == '\n'){
			bd->line++;
			bd->column = 0;
		}else{
			int ix = (bd->line * b->w) + bd->column;
			if( ix < (b ->h    * b->w)){
				b->text[ix] = txt[i];
				b->bg  [ix] = bd->bg;
				b->fg  [ix] = bd->fg;
				b->icon[ix] = ICON_BUTTON;
				b->func[ix] = fn;
			}
		}
		bd->column++;
		if(bd->column >= b->w){
			if(!colWrap) return 0;
			bd->column = 0;
			bd->line++;
			if(bd->line >= b->h){
				if(!lineWrap) return 0;
				bd->line = 0;
			}
		}
		i++;
	}
	return 1;
}



void drawTextBox(Gfx* g){
	uint32_t* pix  = g->screen->pixels;
	uint32_t* font = g->font  ->pixels;

	TextBox* b = &g->b;

	for(int i = 0; i < b->h; i++){
		for(int j = 0; j < b->w; j++){
			int      ix = (i * b->w) + j;
			uint8_t   c = b->text[ix];
			uint32_t bg = b->bg  [ix];
			uint32_t fg = b->fg  [ix];
			uint32_t fn = b->func[ix];
			Icon   icon = b->icon[ix];
			
			if((b->textA[ix] != b->textB[ix])
			|| (b->bgA  [ix] != b->bgB  [ix])
			|| (b->fgA  [ix] != b->fgB  [ix])
			|| (b->funcA[ix] != b->funcB[ix])
			|| (b->iconA[ix] != b->iconB[ix])){
			
				for(int yi = 0; yi < 12; yi++){
					for(int xi = 0; xi < 8; xi++){
						int x, y, px, cx, cy, ci;
						x = xi + b->x + (j *  8);
						y = yi + b->y + (i * 12);
						px= (y * g->w) + x;
					
						cx= ((c % 16) *  8) + xi;
						cy= ((c / 16) * 12) + yi;
						ci= (cy * 128) + cx;
						
						if((x < 1280) && (x >= 0) && (y < 720) && (y >= 0))
							pix[px] = (font[ci / 4] & (1l << ((ci % 4) * 8)))? bg : fg;
					}
				}
			}else if(icon == ICON_OVERLAY){
				for(int yi = 0; yi < 12; yi++){
					for(int xi = 0; xi < 8; xi++){
						int x, y, px, cx, cy, ci;
						x = xi + b->x + (j *  8);
						y = yi + b->y + (i * 12);
						px= (y * g->w) + x;
						if((x < 1280) && (x >= 0) && (y < 720) && (y >= 0)) pix[px] = b->overlay[px];
					}
				}
			}
		}
	}
	
	b->flip = ~b->flip;
	if(!b->flip){
		b->text = b->textA;
		b->bg   = b->bgA;
		b->fg   = b->fgA;
		b->func = b->funcA;
		b->icon = b->iconA;
	}else{
		b->text = b->textB;
		b->bg   = b->bgB;
		b->fg   = b->fgB;
		b->func = b->funcB;
		b->icon = b->iconB;
	}
}

void flushTextBox(TextBox* b){
	for(int i = 0; i < (b->h * b->w); i++){
		b->text[i] = 0;
		b->bg  [i] = 0;
		b->fg  [i] = 0xffffff;
		b->func[i] = 0;
		b->icon[i] = ICON_VOID;
	}
}

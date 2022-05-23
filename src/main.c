#include "SDL/SDL.h"
#include "stdint.h"
#include "stdio.h"
#include "assert.h"


typedef struct{
	SDL_Surface* screen;
	SDL_Surface* font;

	int h, w;
}Gfx;

typedef enum{
	ICON_VOID,
	ICON_TEXT,
	ICON_BUTTON,	/* Inactive button */
	ICON_ACTIVE,	/* Active button   */
	ICON_LINK		/* Hyperlink; like button when clicked, can be highlighted like text */
}Icon;


typedef struct{
	uint8_t*	text;
	uint32_t	*bg, *fg, *func;
	Icon		*icon;
	
	int			h, w, x, y;
	
	int			hll_opn, hll_end, hlc_opn, hlc_end;
}TextBox;


typedef struct{
	uint32_t	bg, fg;

	int			line, column;
}TextBuilder;


TextBox makeTextBox(int h, int w, int x, int y){
	TextBox ret;
	int i;
	
	ret.h = h;
	ret.w = w;
	ret.x = x;
	ret.y = y;
	ret.text = malloc(sizeof(uint8_t ) * h * w);
	ret.bg   = malloc(sizeof(uint32_t) * h * w);
	ret.fg   = malloc(sizeof(uint32_t) * h * w);
	ret.func = malloc(sizeof(uint32_t) * h * w);
	ret.icon = malloc(sizeof(Icon    ) * h * w);
	ret.hll_opn = -1;
	ret.hll_end = -1;
	ret.hlc_opn = -1;
	ret.hlc_end = -1;
	for(i = 0; i < (h * w); i++){
		ret.text[i] = 0;
		ret.bg  [i] = 0;
		ret.fg  [i] = 0xffffff;
		ret.func[i] = 0;
		ret.icon[i] = ICON_VOID;
	}
	return ret;
}


int printText(TextBuilder* bd, TextBox* b, char* txt, int lineWrap, int colWrap){
	int i = 0;
	while(txt[i]){
		if(txt[i] == '\n'){
			bd->line++;
			bd->column = 0;
		}else{
			int ix = (bd->line * b->w) + bd->column;
			b->text[ix] = txt[i];
			b->bg  [ix] = bd->bg;
			b->fg  [ix] = bd->fg;
			b->icon[ix] = ICON_TEXT;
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


void setTextColor(TextBuilder* bd, uint32_t bg, uint32_t fg){
	bd->bg = bg;
	bd->fg = fg;
}


void setLineColor(TextBuilder* bd, TextBox* b, uint32_t bg, uint32_t fg, int line){
	int ix = line * b->w;
	int i;
	for(i = 0; i < b->w; i++){
		b->bg[line+i] = bg;
		b->fg[line+i] = fg;
	}
}


int printButton(TextBuilder* bd, TextBox* b, char* txt, int lineWrap, int colWrap, uint32_t fn){
	int i = 0;
	while(txt[i]){
		if(txt[i] == '\n'){
			bd->line++;
			bd->column = 0;
		}else{
			int ix = (bd->line * b->w) + bd->column;
			b->text[ix] = txt[i];
			b->bg  [ix] = bd->bg;
			b->fg  [ix] = bd->fg;
			b->icon[ix] = ICON_BUTTON;
			b->func[ix] = fn;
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



void drawTextBox(Gfx* g, TextBox* b){
	int i, j;
	uint32_t* pix  = g->screen->pixels;
	uint32_t* font = g->font  ->pixels;

	for(i = 0; i < b->h; i++){
		for(j = 0; j < b->w; j++){
			int      ix = (i * b->w) + j;
			uint8_t   c = b->text[ix];
			uint32_t bg = b->bg  [ix];
			uint32_t fg = b->fg  [ix];
			uint32_t fn = b->func[ix];
			Icon   icon = b->icon[ix];
		
			int isHighlight = (i >= b->hll_opn) && (i <= b->hll_end) && (j >= b->hlc_opn) && (j <= b->hlc_end);
			
			int xi, yi;
			for(yi = 0; yi < 12; yi++){
				for(xi = 0; xi < 8; xi++){
					int x, y, px, cx, cy, ci;
					x = xi + b->x + (j *  8);
					y = yi + b->y + (i * 12);
					px= (y * g->w) + x;
					
					cx= ((c % 16) *  8) + xi;
					cy= ((c / 16) * 12) + yi;
					ci= (cy * 128) + cx;
					
					pix[px] = (font[ci / 4] & (1l << ((ci % 4) * 8)))? bg : fg;
				}
			}
		}
	}
}


int main(){
	Gfx g;
	int cont = 1;
	TextBox b;
	TextBuilder bd;

	SDL_Init(SDL_INIT_EVERYTHING);
	g.screen = SDL_SetVideoMode(1280, 720, 32, 0);
	g.font   = SDL_LoadBMP( "font.bmp" );
	g.w      = 1280;
	g.h      =  720;
	b        = makeTextBox(720/12, 1280/8, 0, 0);

	bd.bg    = 0;
	bd.fg    = 0xffffff;
	bd.line  = 0;
	bd.column= 0;

	setLineColor(&bd, &b, 0x7f7f7f, 0, 0);
	bd.line = 1;
	printText   (&bd, &b, "["         , 0, 0);
	setTextColor(&bd, 0x7f0000, 0x7f7f7f);
	printButton (&bd, &b, "x"         , 0, 0, 1);
	setTextColor(&bd, 0, 0xffffff);
	printText   (&bd, &b, " tab name]", 0, 0);
	
	while(cont){
		int i;
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			if(e.type == SDL_QUIT) cont = 0;
			
			if(e.type == SDL_MOUSEBUTTONDOWN){
				int mx = e.motion.x /  8;
				int my = e.motion.y / 12;
				int ix = (my * 160) + mx;
				
				if(b.icon[ix] == ICON_BUTTON){
					printf("BUTTON %i\n", b.func[ix]);
				}
			}
		}
		
		drawTextBox(&g, &b);
		
		
		SDL_Flip(g.screen);
		SDL_Delay(15);
	}
	SDL_Quit();
	return 0;
}

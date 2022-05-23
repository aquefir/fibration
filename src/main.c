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
	ICON_ACTIVE		/* Active button   */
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
		ret.fg  [i] = 0;
		ret.func[i] = 0;
		ret.icon[i] = ICON_VOID;
	}
	return ret;
}



void drawTextBox(Gfx* g, TextBox* b){
	int i, j;
	uint32_t* pix = g->screen->pixels;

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
					int x, y, px;
					x = xi + b->x + (j *  8);
					y = yi + b->y + (i * 12);
					px= (y * g->w) + x;
					
					pix[px] = isHighlight? 0 : 0x7f7f;
				}
			}
			
		}
	}
}


int main(){
	Gfx g;
	int cont = 1;
	TextBox b;

	SDL_Init(SDL_INIT_EVERYTHING);
	g.screen = SDL_SetVideoMode(1280, 720, 32, 0);
	g.font   = SDL_LoadBMP( "font.bmp" );
	g.w      = 1280;
	g.h      =  720;
	b        = makeTextBox(720/12, 1280/8, 0, 0);


	
	while(cont){
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			if(e.type == SDL_QUIT) cont = 0;
		}
		
		drawTextBox(&g, &b);
		
		SDL_Flip(g.screen);
		SDL_Delay(15);
	}
	SDL_Quit();
	return 0;
}

#ifndef __TEXT_BOX_HEADER__
#define __TEXT_BOX_HEADER__

#include "stdint.h"
#include "string.h"
#include "stdio.h"
#include "assert.h"

#include "SDL2/SDL.h"


typedef struct{
	SDL_Window*  window;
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


typedef struct{
	char	text[256];
	int		shift, ctrl, alt, held, cursor;
	char	latest, delta;
}TextEntry;



TextBox 	makeTextBox		(int, int, int, int);
int 		printText		(TextBuilder*, TextBox*, char*, int, int);
int			printTextSize	(TextBuilder*, TextBox*, char*, int, int, int);
int			printNumber		(TextBuilder*, TextBox*, int, int, int, int);
void		setTextColor	(TextBuilder*, uint32_t, uint32_t);
void		resetLineColor	(TextBuilder*, TextBox*, uint32_t, uint32_t, int, int, int);
void		resetColumnColor(TextBuilder*, TextBox*, uint32_t, uint32_t, int, int, int);
void		resetTextBuilder(TextBuilder*);
int 		printButton		(TextBuilder*, TextBox*, char*, int, int, uint32_t);
void		drawTextBox		(Gfx*, TextBox*);
void		flushTextBox	(TextBox*);

TextEntry   makeTextEntry   ();
void		updateTextEntry (TextEntry*, SDL_Event);


#endif

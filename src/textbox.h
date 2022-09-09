#ifndef __TEXT_BOX_HEADER__
#define __TEXT_BOX_HEADER__

#include "stdint.h"
#include "string.h"
#include "stdio.h"
#include "assert.h"

#include "SDL2/SDL.h"


typedef enum{
	ICON_VOID,
	ICON_TEXT,
	ICON_BUTTON,	/* Inactive button */
	ICON_ACTIVE,	/* Active button   */
	ICON_LINK,		/* Hyperlink; like button when clicked, can be highlighted like text */
	ICON_OVERLAY
}Icon;

typedef struct{
	uint8_t		*textA, *textB, *text;
	uint32_t	*bgA, *bgB, *bg, *fgA, *fgB, *fg, *funcA, *funcB, *func;
	Icon		*iconA, *iconB, *icon;
	
	int			h, w, x, y;
	
	uint32_t*	overlay;
	
	char		flip;
}TextBox;


typedef struct{
	uint32_t	bg, fg;

	int			line, column;
}TextBuilder;

typedef struct{
	int			h, w, x, y;
}Rect;


typedef struct{
	SDL_Window*  window;
	SDL_Surface* screen;
	SDL_Surface* font;
	
	TextBox		 b;
	TextBuilder	 bd;

	int h, w;
}Gfx;


TextBox 	makeTextBox		(int, int, int, int);
int 		printText		(TextBuilder*, TextBox*, char*, int, int);
int			printTextRect	(TextBuilder*, TextBox*, char*, int, int, Rect);
int			printSpace		(TextBuilder*, TextBox*, int, int, int);
int			printTextSize	(TextBuilder*, TextBox*, char*, int, int, int);
int			printNumber		(TextBuilder*, TextBox*, int, int, int, int);
void		setTextColor	(TextBuilder*, uint32_t, uint32_t);
void		resetLineColor	(TextBuilder*, TextBox*, uint32_t, uint32_t, int, int, int);
void		resetColumnColor(TextBuilder*, TextBox*, uint32_t, uint32_t, int, int, int);
void		resetTextBuilder(TextBuilder*);
int 		printButton		(TextBuilder*, TextBox*, char*, int, int, uint32_t);
void		drawTextBox		(Gfx*);
void		flushTextBox	(TextBox*);
void		fillColorBox	(TextBox*, uint32_t, int, int, int, int);
void		fillTextBox		(TextBox*, char,     int, int, int, int);
void		fillOverlayBox	(TextBox*,           int, int, int, int);
void		setTextPos		(TextBox*, char,     int, int);



#endif

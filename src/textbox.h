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
	uint8_t		*textA, *textB, *text;
	uint32_t	*bgA, *bgB, *bg, *fgA, *fgB, *fg, *funcA, *funcB, *func;
	Icon		*iconA, *iconB, *icon;
	
	int			h, w, x, y;
	
	int			hll_opn, hll_end, hlc_opn, hlc_end;
	char		flip;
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



typedef enum{
	LF_NO_FLAGS		= 0x0000,
	LF_READ_ONLY	= 0x0001,
	LF_QUOTE		= 0x0002
}LineFlags;

typedef struct{
	char*		text;
	int			len, cap;
	LineFlags	flags;
}Line;

/*
	This eventually needs to be made into a much more efficient data structure,
	but the priority right now is building out features. We can add optimizations
	later.
*/
typedef struct{
	Line*	lines;
	int		size, fill;
}Document;

typedef struct{
	Document	doc;
	int			scroll, cursorLine, cursorColumn, timer;
	char		alt, shift, ctrl;
}Editor;




Document makeDocument		(int);
Document makeBlankDocument	(int);
Editor   makeEditor  		(Document);
void     drawEditor  		(TextBuilder*, TextBox*, Editor*);
void	 growDocument		(Document*, int);
void	 textToDocument		(Document*, char*, int);
void	 updateEditor   	(Editor*, SDL_Event);



TextBox 	makeTextBox		(int, int, int, int);
int 		printText		(TextBuilder*, TextBox*, char*, int, int);
int			printSpace		(TextBuilder*, TextBox*, int, int, int);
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

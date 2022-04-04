/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#ifndef INC__FIBRATION_DISPLAY_H
#define INC__FIBRATION_DISPLAY_H

#include <SDL2/SDL.h>
#include <uni/types/int.h>

struct gfx
{
	SDL_Window * window;
	SDL_Surface * screen;
	SDL_Surface * font;
	ptri h, w;
};

struct text_view
{
	u8 * text;
	ptri * lines;
	/* some of these values have to be signed, or else stuff will break */
	u64 len, linect;
	s64 line;
	s32 x, y, w, h;
	u64 opnCol, opnLin, endCol, endLin, select;

	u8 * density;
};

void get_density( struct text_view * );
void draw_scrollbar( struct gfx *, struct text_view * );
void draw_text( struct gfx *, struct text_view * );
void draw_text_flat( struct gfx *, int, int, char * );
void highlight_text( struct gfx *, struct text_view *, u32 );

#endif /* INC__FIBRATION_DISPLAY_H */

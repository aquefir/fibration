/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#include "display.h"

#include <stdio.h>
#include <stdlib.h>
#include <uni/types/int.h>

#include <SDL2/SDL.h>

void draw_text( struct gfx * g, struct text_view * v )
{
	int penX    = v->x;
	int penY    = v->y;
	int i       = 0;
	char * text = (char *)&v->text[v->lines[v->line]];

	int w = ( v->w * 8 ) + v->x;
	int h = ( v->h * 12 ) + v->y;

	while( text[i] )
	{
		if( text[i] != '\n' )
		{
			if( ( penX < w ) && ( penY < h ) )
			{
				int ix = ( text[i] % 16 ) * 8;
				int iy = ( text[i] / 16 ) * 12;
				SDL_Rect src, dst;

				src.x = ix;
				src.y = iy;
				src.h = 12;
				src.w = 8;
				dst.x = penX;
				dst.y = penY;
				dst.h = 12;
				dst.w = 8;

				SDL_BlitSurface( g->font,
					(const SDL_Rect *)&src,
					g->screen,
					&dst );
			}
			else if( penY > h )
			{
				return;
			}
			else if( penX > w )
			{
				/* wrap text */
				i--;
				penX = v->x - 8;
				penY += 12;
			}

			penX += 8;
		}
		else
		{
			penX = v->x;
			penY += 12;
		}

		i++;
	}
}

void highlight_text( struct gfx * g, struct text_view * v, u32 color )
{
	int opnLin = ( v->opnLin - v->y ) / 12;
	int opnCol = ( v->opnCol - v->x ) / 8;
	int endLin = ( v->endLin - v->y ) / 12;
	int endCol = ( v->endCol - v->x ) / 8;

	int i;
	if( opnLin > endLin )
	{
		int tmp = opnLin;
		opnLin  = endLin;
		endLin  = tmp;

		tmp    = opnCol;
		opnCol = endCol;
		endCol = tmp;
	}
	opnLin += v->line;
	endLin += v->line;

	for( i = opnLin; i <= endLin; i++ )
	{
		if( ( i >= v->line ) && ( i < v->line + v->h ) )
		{
			SDL_Rect r;
			int start;
			int end;

			start = 0;
			end   = ( v->lines[i + 1] - v->lines[i] );
			start = ( i != opnLin )
				? start
				: ( start < opnCol ) ? opnCol : start;
			end = ( i != endLin )
				? end
				: ( end < endCol ) ? end : endCol;

			r.x = ( start * 8 ) + v->x;
			r.y = ( ( i - v->line ) * 12 ) + v->y;
			r.h = 12;
			r.w = ( end - start ) * 8;
			SDL_FillRect( g->screen, &r, color );
		}
	}
}

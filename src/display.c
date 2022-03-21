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

				if( text[i] < 32 )
				{
					ix = 0;
					iy = 0;
				}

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

			penX += ( text[i] == '\t' ) ? 32 : 8;
		}
		else
		{
			penX = v->x;
			penY += 12;
		}

		i++;
	}
}

void draw_text_flat( struct gfx * g, int x, int y, char * text )
{
	int i    = 0;
	int penX = x;
	int penY = y;

	while( text[i] )
	{
		if( text[i] != '\n' )
		{
			int ix = ( text[i] % 16 ) * 8;
			int iy = ( text[i] / 16 ) * 12;
			SDL_Rect src, dst;

			if( text[i] < 32 )
			{
				ix = 0;
				iy = 0;
			}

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

			penX += ( text[i] == '\t' ) ? 32 : 8;
		}
		else
		{
			penX = x;
			penY += 12;
		}

		i++;
	}
}

void highlight_text( struct gfx * g, struct text_view * v, u32 color )
{
	int opnLin = v->opnLin;
	int opnCol = v->opnCol;
	int endLin = v->endLin;
	int endCol = v->endCol;

	int i;
	if( ( opnLin > endLin ) ||
		( ( opnLin == endLin ) && ( opnCol > endCol ) ) )
	{
		int tmp = opnLin;
		opnLin  = endLin;
		endLin  = tmp;

		tmp    = opnCol;
		opnCol = endCol;
		endCol = tmp;
	}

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

/*
 * For now, this assumes there are more lines of text than pixels
 * of height in the view.
 */
void get_density( struct text_view * v )
{
	int dlen    = v->h * 12;
	int perByte = 0;
	int i, di, li;
	int sum, total;

	if( v->density != NULL )
		free( v->density );
	v->density = malloc( sizeof( u8 ) * dlen );

	if( v->linect < dlen )
	{
		/* less than ideal hack for now */
		for( i = 0; i < dlen; i++ )
			v->density[i] = 64;
		return;
	}
	else
	{
		perByte = v->linect / dlen;
	}

	di    = 0;
	li    = 0;
	sum   = 0;
	total = 0;
	for( i = 0; i < v->linect; i++ )
	{
		int j;
		for( j = v->lines[i]; j < v->lines[i + 1]; j++ )
		{
			/*
			 * We should probably find a different way of doing
			 * this that creates higher contrast for whitespace.
			 * Otherwise everything just looks too regular. There
			 * should be more entropy here, that's the point of the
			 * visualization.
			 */
			total += 255;
			sum += ( v->text[j] < 32 ) ? 0 : 255;
		}

		li++;
		if( li > perByte )
		{
			sum            = ( sum * 127 ) / total;
			v->density[di] = sum;
			sum            = 0;
			total          = 0;
			li             = 0;
			di++;
		}
	}
}

void draw_scrollbar( struct gfx * g, struct text_view * v )
{
	u8 * pixels  = g->screen->pixels;
	int i        = 0;
	int max_line = v->linect - v->h;
	int pos      = ( ( v->y * g->w ) + v->x + ( v->w * 8 ) ) * 4;
	int bar      = ( ( v->line * v->h * 12 ) / max_line );

	for( i = 0; i < ( v->h * 12 ); i++ )
	{
		int j;

		for( j = 0; j < 16; j++ )
		{
			pixels[pos + j] = v->density[i];
		}

		pos += g->w * 4;
	}

	pos = ( ( v->y * g->w ) + v->x + ( v->w * 8 ) ) * 4;
	pos += ( bar * g->w * 4 ) - 8;

	for( i = 0; i < 8; i++ )
	{
		int j;

		for( j = 0; j < 32; j++ )
		{
			pixels[pos + j] = 255;
		}

		pos += g->w * 4;
	}
}

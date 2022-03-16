/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#include "textrast.h"

#include <SDL2/SDL.h>
#include <stdlib.h>
#include <uni/types/int.h>

struct pcfont load_pcfont( const char * fname, u16 ch_w, u16 ch_h, u16 rowsz )
{
	struct pcfont ret;

	memset( &ret, sizeof( struct pcfont ), 0 );

	if( fname == NULL || ch_w > 4096 || ch_h > 4096 || rowsz > 256 )
	{
		return ret;
	}

	ret.ch_w   = ch_w - 1;
	ret.ch_h   = ch_h - 1;
	ret.rowsz  = rowsz - 1;
	ret.bitmap = SDL_LoadBMP( fname );

	return ret;
}

ptri glyph_rast_bufsz( const u8 * in, ptri in_sz, ptri rowsz )
{
	ptri cur_sz = 0, extra = 0;
	ptri i;

	for( i = 0; i < in_sz; ++i, ++cur_sz )
	{
		/* new physical line, with a full line of text before it */
		if( cur_sz == rowsz )
		{
			cur_sz = 0;

			/* this is for the physical newline in the out buffer
			 */
			extra++;
		}

		if( in[i] == '\n' )
		{
			extra += rowsz - cur_sz;
		}
	}

	/* we include the last extra from EOF to buffer after that, too */
	return in_sz + extra + ( rowsz - cur_sz );
}

void glyph_rast( const u8 * in, ptri in_sz, ptri rowsz, u8 * out )
{
	/* current physical line size */
	ptri cur_sz = 0;
	/* input counter */
	ptri i;
	/* output counter */
	ptri j;

	for( i = 0, j = 0; i < in_sz; ++i, ++cur_sz )
	{
		/* new physical line, with a full line of text before it */
		if( cur_sz == rowsz )
		{
			cur_sz   = 0;
			out[j++] = '\n';
		}

		if( in[i] == '\n' )
		{
			ptri extra = rowsz - cur_sz;

			while( extra-- )
			{
				out[j++] = ' ';
			}

			cur_sz   = 0;
			out[j++] = '\n';
		}
		else
		{
			out[j++] = in[i];
		}
	}
}

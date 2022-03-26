/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#include "textrast.h"

#include "string.h"
#include <SDL2/SDL.h>
#include <stdlib.h>
#include <uni/types/int.h>

struct pcfont load_pcfont( const char * fname, u16 ch_w, u16 ch_h, u16 rowsz )
{
	struct pcfont ret;

	memset( &ret, 0, sizeof( struct pcfont ) );

	if( fname == NULL || ch_w > 4096 || ch_h > 4096 || rowsz > 256 )
	{
		/* CONSIDER: uni_die( ); */
		return ret;
	}

	ret.ch_w   = ch_w - 1;
	ret.ch_h   = ch_h - 1;
	ret.rowsz  = rowsz - 1;
	ret.bitmap = SDL_LoadBMP( fname );

	return ret;
}

ptri glyph_rast_bufsz( const u8 * in, ptri in_sz, u16 rowsz )
{
	ptri cur_sz = 0, extra = 0;
	ptri i;

	if( in == NULL || in_sz == 0 || rowsz == 0 || rowsz > 256 )
	{
		/* CONSIDER: uni_die( ); */
		return 0;
	}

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

#define MIN( A, B ) ( ( ( A ) < ( B ) ? ( A ) : ( B ) ) )
#define MAX( A, B ) ( ( ( A ) > ( B ) ? ( A ) : ( B ) ) )

static get_linect( const u8 * in, ptri in_sz )
{
	ptri i;

	/* ASSUME: line size is always the same due to glyph rasterisation */
	for( i = 0; in[i] != '\n'; ++i )
	{
	}

	return ( in_sz / i ) + 1;
}

b32d2 pixel_rast_surfsz( const u8 * in,
	ptri in_sz,
	ptri rowsz,
	u32 line_ofs,
	struct pcfont font,
	u32 out_h )
{
	b32d2 ret = { 0, 0 };
	b32d2 dim;

	dim.x = rowsz;
	dim.y = get_linect( in, in_sz );

	if( in == NULL || dim.x == 0 || dim.y == 0 || line_ofs >= dim.y ||
		font.bitmap == NULL )
	{
		/* CONSIDER: uni_die( ); */
		return ret;
	}

	ret.x = ( font.ch_w + 1 ) * dim.x;

	{
		/* be nice to feeble C compiler */
		const u32 a = dim.y - line_ofs;

		ret.y = ( font.ch_h + 1 ) * MIN( out_h, a );
	}

	return ret;
}

static ptri get_modified_i( const u8 * in, u32 line_ofs )
{
	ptri i;

	if( line_ofs == 0 )
	{
		return 0;
	}

	for( i = 0; in[i] != '\n'; ++i )
	{
	}

	return i * line_ofs;
}

void pixel_rast( const u8 * in,
	ptri in_sz,
	u32 line_ofs,
	struct pcfont font,
	u32 out_h,
	SDL_Color fg,
	SDL_Color bg,
	SDL_Surface * out )
{
	ptri i = get_modified_i( in, line_ofs );
	u32 x = 0, y = 0;
	const u32 w = font.ch_w + 1;
	const u32 h = font.ch_h + 1;

	for( ; i < in_sz; ++i )
	{
		const u8 ch = in[i];
		SDL_Rect src, dst;

		src.x = ( ch & 0xF ) * w;
		src.y = ( ( ch >> 4 ) & 0xF ) * h;
		src.w = w;
		src.h = h;
		dst.x = x * w;
		dst.y = y * h;
		dst.w = w;
		dst.h = h;

		if( ch == '\n' )
		{
			x = 0;
			y++;

			continue;
		}

		SDL_BlitSurface( font.bitmap, &src, out, &dst );

		x++;
	}
}

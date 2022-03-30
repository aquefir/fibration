/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#ifndef INC__FIBRATION_TEXTVIEW_H
#define INC__FIBRATION_TEXTVIEW_H

#include <SDL2/SDL.h>
#include <uni/types/bound.h>
#include <uni/types/int.h>

/**
 * Broadly speaking, there are two steps to taking a text buffer and turning
 * it into a bitmap on the screen. The first involves "glyph rasterisation",
 * and the second involves "pixel rasterisation".
 *
 * We turn the text input into a new array of CP437 characters of a given width
 * and height, then we rasterise that array into a new 2D array of pixels
 * that can then be blitted onto the screen.
 */

struct pcfont
{
	/* actual width = ch_w + 1 */
	u32 ch_w : 12;
	/* actual height = ch_h + 1 */
	u32 ch_h : 12;
	/* rowsz is denominated in multiples of ch_w */
	/* actual row size = rowsz + 1 */
	/* ASSUME: 256 chars, always */
	u32 rowsz : 8;
	/* this bitmap is 8 bits/pixel for convenience, but it is treated as
	 * 1 bit/pixel by simply checking whether a byte is nonzero */
	/* It is stored row-by-row with no padding */
	SDL_Surface * bitmap;
};

/*
 * TITLE: Load "PC" font
 * DESCRIPTION: Load a bitmap from file and place it into a struct pcfont for
 *              use in text rasterisation.
 *
 * PARAMETER: Input PC font bitmap file. Must end in .bmp, for now.
 * PARAMETER: Glyph width, in pixels. Must be <= 4096.
 * PARAMETER: Glyph height, in pixels. Must be <= 4096.
 * PARAMETER: Row size, in glyphs. Must be <= 256.
 */

struct pcfont load_pcfont( const char *, u16, u16, u16 );

/*
 * TITLE: Glyph Rasterisation Step Buffer Size
 * DESCRIPTION: Calculates the minimum buffer size needed to hold the array
 *              of glyphs created by the glyph_rast( ) function.
 *
 * PARAMETER: Input text. Not necessarily NUL-terminated.
 * PARAMETER: Length of input text in bytes.
 * PARAMETER: Width of glyph array in bytes.
 *
 * RETURNS: the minimum allocation size needed to hold the output in that
 * buffer.
 *
 * NOTES: We do not care about the glyph array's height, as viewport slicing
 *        in that dimension cannot be done with logical line numbers.
 */

ptri glyph_rast_bufsz( const u8 *, ptri, u16 );

/*
 * TITLE: Glyph Rasterisation Step
 * DESCRIPTION: Take text input, assume it is encoded in CP437, and transform
 *              it into a glyph array of glyphs of a given width and height.
 *              This flattens logical lines into physical ones, and it is done
 *              using newlines so that indexing is one-dimensional.
 *
 * PARAMETER: Input text. Not NUL-terminated.
 * PARAMETER: Length of input text in bytes.
 * PARAMETER: Width of glyph array in bytes.
 * PARAMETER: Pointer to buffer into which the bytes will be output.
 *
 * NOTES: We do not care about the glyph array's height, as viewport slicing
 *        in that dimension cannot be done with logical line numbers.
 */

void glyph_rast( const u8 *, ptri, ptri, u8 * );

/*
 * TITLE: Pixel Rasterisation Step Surface Size
 * DESCRIPTION: Calculates the minimum dimensions necessary for the output
 *              SDL_Surface given a glyph array input and a particular font.
 *
 * PARAMETER: The array of glyphs.
 * PARAMETER: Length of the glyph array.
 * PARAMETER: Row size of the glyph array.
 * PARAMETER: Physical line offset of the glyph array.
 * PARAMETER: CP437 bitmap font in use.
 *
 * RETURNS: a 32-bit 2D bound dictating the minimum dimensions needed of the
 *          SDL_Surface.
 *
 * NOTES: The SDL_Surface may be larger than needed.
 */

b32d2 pixel_rast_surfsz( const u8 *, ptri, ptri, u32, struct pcfont, u32 );

/*
 * TITLE: Pixel Rasterisation Step
 * DESCRIPTION: Take an array of glyphs, assume it is encoded in CP437, and
 *              rasterise a view of those glyphs into an SDL_Surface.
 *
 * PARAMETER: The array of glyphs.
 * PARAMETER: Length of the glyph array.
 * PARAMETER: Row size of the glyph array.
 * PARAMETER: Physical line offset of the glyph array.
 * PARAMETER: CP437 bitmap font in use.
 * PARAMETER: Output height, denominated in glyphs.
 * PARAMETER: Foreground colour.
 * PARAMETER: Background colour.
 * PARAMETER: Output surface.
 *
 * NOTES: The SDL_Surface may be larger than needed.
 */

void pixel_rast( const u8 *,
	ptri,
	u32,
	struct pcfont,
	u32,
	SDL_Color,
	SDL_Color,
	SDL_Surface * );

#endif /* INC__FIBRATION_TEXTVIEW_H */

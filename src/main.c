/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <uni/types/int.h>

#include <SDL2/SDL.h>

#include "annotation.h"
#include "display.h"
#include "util.h"

#define HEIGHT 720
#define WIDTH 1280

int main( int argc, char ** args )
{
	int mx = 0;
	int my = 0;
	char line_text[32];
	int max_line;

	SDL_Rect tmprect;

	struct gfx gfx;
	struct text_view view;
	struct annotation_table antab = make_annotation_table( 2048 );

	if( argc < 2 )
	{
		return 0;
	}

	SDL_Init( SDL_INIT_EVERYTHING );

	gfx.window = SDL_CreateWindow( "Fibration",
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		WIDTH,
		HEIGHT,
		SDL_WINDOW_SHOWN );

	gfx.font   = SDL_LoadBMP( "font.bmp" );
	gfx.screen = SDL_GetWindowSurface( gfx.window );
	gfx.h      = HEIGHT;
	gfx.w      = WIDTH;

	SDL_SetColorKey( gfx.font, 1, 0xff00ff );

	/*
	 * This is a representation of the grid of symbols in the text
	 * renderer, for use with text display and highlighting. view.h is
	 * divided by 12 because symbols are 12 pixels tall view.w is divided
	 * by 16 because symbols are  8 pixels wide, and the editor takes up
	 * the left half of the screen.
	 */
	view.x       = 32;
	view.y       = 12;
	view.h       = ( HEIGHT - 12 ) / 12;
	view.w       = ( WIDTH - 32 ) / 16;
	view.line    = 0;
	view.opnCol  = -1;
	view.opnLin  = -1;
	view.endCol  = -1;
	view.endLin  = -1;
	view.select  = 0;
	view.density = NULL;

	load_file( args[1], (u8 **)&view.text, &view.len );
	view.linect = get_lines(
		view.text, &view.lines, view.len, ( WIDTH - 32 ) / 16 );

	get_density( &view );
	max_line = view.linect - view.h;
	max_line = ( max_line < 0 ) ? 0 : max_line;

	for( ;; )
	{
		SDL_Event e;
		int quit = 0;

		while( SDL_PollEvent( &e ) )
		{
			switch( e.type )
			{
			case SDL_QUIT:
				quit = 1;
				break;

			case SDL_MOUSEWHEEL: {
				view.line -= e.wheel.y;
				view.line = ( view.line < 0 ) ? 0 : view.line;
				view.line = ( view.line > max_line )
					? max_line
					: view.line;
			}
			break;

			case SDL_MOUSEBUTTONDOWN: {
				if( e.button.button == SDL_BUTTON_LEFT )
				{
					view.opnCol =
						( ( e.button.x + 2 - view.x ) /
							8 );
					view.opnLin =
						( ( e.button.y + 3 - view.y ) /
							12 ) +
						view.line;
					view.endCol =
						( ( e.button.x + 2 - view.x ) /
							8 );
					view.endLin =
						( ( e.button.y + 3 - view.y ) /
							12 ) +
						view.line;
					view.select = 1;
				}
			}
			break;

			case SDL_MOUSEMOTION: {
				mx = e.motion.x;
				my = e.motion.y;

				if( view.select )
				{
					view.endCol =
						( ( e.motion.x + 2 - view.x ) /
							8 );
					view.endLin =
						( ( e.motion.y + 3 - view.y ) /
							12 ) +
						view.line;
				}
			}
			break;

			case SDL_MOUSEBUTTONUP: {
				if( e.button.button == SDL_BUTTON_LEFT )
				{
					view.select = 0;
				}
			}
			break;
			case SDL_KEYDOWN: {
				if( ( e.key.keysym.sym == SDLK_RETURN ) &&
					( ( view.opnLin != view.endLin ) ||
						( view.opnCol !=
							view.endCol ) ) )
				{
					struct annotation annot;
					annot.opnLin = view.opnLin;
					annot.endLin = view.endLin;
					annot.opnCol = view.opnCol;
					annot.endCol = view.endCol;
					annot.color  = 0;

					antab.anns[antab.annct] = annot;
					antab.annct++;
				}
			}
			break;
			}
		}
		/*
		 * We want to be able to highlight large amounts of text, even
		 * if it doesn't all fit into the view. This is the start of
		 * that code, but it's going to require more substantial
		 * changes for it to work.
		 */
		if( view.select )
		{
			if( my <= ( view.y + 48 ) )
			{
				view.line -= 2;
				view.line = ( view.line < 0 ) ? 0 : view.line;
			}
			else if( my >= ( view.y + ( view.h * 12 ) - 48 ) )
			{
				view.line += 2;
				view.line = ( view.line > max_line )
					? max_line
					: view.line;
			}
		}

		SDL_FillRect( gfx.screen, 0, 0 );

#define COL_CYAN ( 0x3F7F7F )
#define COL_GOLD ( 0X7F7F3F )
#define COL_VIOL ( 0x7F3F7F )
#define COL_BLUE ( 0x3F3F7F )
#define COL_RED ( 0x7F3F3F )
#define COL_GREN ( 0x3F7F3F )

		{
			int i;
			for( i = 0; i < antab.annct; i++ )
			{
				struct text_view altview = view;
				struct annotation annot  = antab.anns[i];
				altview.opnCol           = annot.opnCol;
				altview.endCol           = annot.endCol;
				altview.opnLin           = annot.opnLin;
				altview.endLin           = annot.endLin;
				highlight_text( &gfx, &altview, COL_BLUE );
			}
		}
		if( view.opnCol >= 0 )
		{
			highlight_text( &gfx, &view, COL_VIOL );
		}

		/*
		 * These first two SDL_FillRect( ) calls draw the gray
		 * rectangles on the top and right borders of the text box. We
		 * can eventually put some UI buttons on there or something.
		 *
		 * drawText( ) displays the text.
		 *
		 * The next SDL_FillRect( ) draws a line down the middle.
		 * We probably want to put some visualizations or annotations
		 * on the other side. Not sure yet.
		 *
		 * Alexander, feel free to try whatever with the UI if you
		 * get to this before I do.
		 * - Charles
		 */

		tmprect.x = 0;
		tmprect.y = 0;
		tmprect.h = 12;
		tmprect.w = WIDTH;

		SDL_FillRect(
			gfx.screen, (const SDL_Rect *)&tmprect, 0x3f3f3f );

		tmprect.x = 0;
		tmprect.y = 12;
		tmprect.h = HEIGHT;
		tmprect.w = 32;

		SDL_FillRect(
			gfx.screen, (const SDL_Rect *)&tmprect, 0x3f3f3f );

		draw_text( &gfx, &view );

		tmprect.x = ( ( WIDTH - 32 ) / 2 ) + 32;
		tmprect.y = 12;
		tmprect.h = HEIGHT - 12;
		tmprect.w = 1;

		SDL_FillRect(
			gfx.screen, (const SDL_Rect *)&tmprect, 0xffffff );

		sprintf(
			line_text, "Line: %7lu/%7lu", view.line, view.linect );
		draw_text_flat( &gfx, WIDTH - ( 21 * 8 ), 12, line_text );
		sprintf( line_text, "Annotations:  %7lu", antab.annct );
		draw_text_flat( &gfx, WIDTH - ( 21 * 8 ), 24, line_text );
		if( ( view.opnLin != view.endLin ) &&
			( view.opnCol != view.endCol ) )
		{
			sprintf(
				line_text, "Line Start:   %7lu", view.opnLin );
			draw_text_flat(
				&gfx, WIDTH - ( 21 * 8 ), 36, line_text );
			sprintf(
				line_text, "Column Start: %7lu", view.opnCol );
			draw_text_flat(
				&gfx, WIDTH - ( 21 * 8 ), 48, line_text );
			sprintf(
				line_text, "Line End:     %7lu", view.endLin );
			draw_text_flat(
				&gfx, WIDTH - ( 21 * 8 ), 60, line_text );
			sprintf(
				line_text, "Column End:   %7lu", view.endCol );
			draw_text_flat(
				&gfx, WIDTH - ( 21 * 8 ), 72, line_text );
		}

		draw_scrollbar( &gfx, &view );
		SDL_UpdateWindowSurface( gfx.window );
		SDL_Delay( 60 );

		if( quit )
		{
			break;
		}
	}

	SDL_Quit( );

	return 0;
}

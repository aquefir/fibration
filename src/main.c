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

#include "display.h"
#include "util.h"

#define HEIGHT 720
#define WIDTH 1280

int main( int argc, char ** args )
{
	int hlOpnX = -1;
	int hlOpnY = -1;
	int hlEndX = -1;
	int hlEndY = -1;

	int mx = 0;
	int my = 0;

	SDL_Rect tmprect;

	struct gfx gfx;
	struct text_view view;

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
	view.x    = 32;
	view.y    = 12;
	view.h    = ( HEIGHT - 12 ) / 12;
	view.w    = ( WIDTH - 32 ) / 16;
	view.line = 0;

	load_file( args[1], (u8 **)&view.text, &view.len );
	view.linect = get_lines(
		view.text, &view.lines, view.len, ( WIDTH - 32 ) / 16 );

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
				view.line = ( view.line > view.linect )
					? view.linect
					: view.line;
			}
			break;

			case SDL_MOUSEBUTTONDOWN: {
				if( e.button.button == SDL_BUTTON_LEFT )
				{
					hlOpnX =
						( ( e.button.x + 2 ) / 8 ) * 8;
					hlOpnY = ( ( e.button.y + 3 ) / 12 ) *
						12;
					hlEndX =
						( ( e.button.x + 2 ) / 8 ) * 8;
					hlEndY = ( ( e.button.y + 3 ) / 12 ) *
						12;
				}
			}
			break;

			case SDL_MOUSEMOTION: {
				mx = e.motion.x;
				my = e.motion.y;

				if( hlOpnX >= 0 )
				{
					hlEndX =
						( ( e.motion.x + 2 ) / 8 ) * 8;
					hlEndY = ( ( e.motion.y + 3 ) / 12 ) *
						12;
				}
			}
			break;

			case SDL_MOUSEBUTTONUP: {
				if( e.button.button == SDL_BUTTON_LEFT )
				{
					hlOpnX = -1;
					hlOpnY = -1;
					hlEndX = -1;
					hlEndY = -1;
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

#if 0
		if(hlOpnX >= 0)
		{
			if(my >= (view.y + view.h - 24))
			{
				view.line += 2;
				view.line  = (view.line > view.linect)?
		view.linect : view.line;
			}
			else if(my <= (view.y + 24))
			{
				view.line -= 2;
				view.line  = (view.line <           0)? 0 :
		view.line;
			}
		}
#endif /* 0 */

		SDL_FillRect( gfx.screen, 0, 0 );
		if( hlOpnX >= 0 )
		{
			/*
			 * This lets us highlight rectangles based on
			 * above mouse events. This probably is going to have
			 * to get a fair bit more complex to handle text
			 * highlighting.
			 */
			int x = hlOpnX;
			int y = hlOpnY;
			int w = hlEndX - hlOpnX;
			int h = hlEndY - hlOpnY;
			if( h < 0 )
			{
				y += h;
				h = -h;
			}

			if( w < 0 )
			{
				x += w;
				w = -w;
			}

			tmprect.x = x;
			tmprect.y = y;
			tmprect.h = h;
			tmprect.w = w;

			highlight_text( &gfx,
				&view,
				( hlOpnY - view.y ) / 12,
				( hlOpnX - view.x ) / 8,
				( hlEndY - view.y ) / 12,
				( hlEndX - view.x ) / 8,
				0x3f7f7f );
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

/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#include "gui.h"

#include <stdio.h>
#include <stdlib.h>
#include <uni/types/int.h>

#include <SDL2/SDL.h>





void handle_gui_events(struct gui_array* gui){
	SDL_Event e;
	while(SDL_PollEvent(&e)){
		/*
		 *	Switch on event type.
		 *	If mouse click, check if is inside current active box.
		 *	If not, switch active box.
		 *	Otherwise, forward all events to relevant gui elements.
		 */
		if      (e.type == SDL_MOUSEMOTION){
		
		}else if(e.type == SDL_MOUSEBUTTONDOWN){
		
		}else{
		
		}
	}
}

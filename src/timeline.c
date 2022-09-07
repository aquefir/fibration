#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"

#include "SDL2/SDL.h"



/*
	This is meant for user-created visualizations.
	
	At first this should just support points and intervals on a line, but
	eventually I want to support a much wider diversity of features:
	* points and intervals on a line
	* points, lines, and polygons on a png/jpeg map (2D)
	* time-scrollable map with optional text timestamp insertion
	* some method for mapping time intervals/points to a timeline
	
	There should be multiple timelines/maps supported as an MVP.
*/

void updateTimelineTab(FibreTable* ftab, SDL_Event e){

}

void drawTimelineTab(Gfx* g, FibreTable* ftab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	bd->bg   = 0x3f3f3f;
	bd->fg   = 0xffffff;
	bd->line = 2; bd->column = 84;
	printButton(bd, b, "[+ TIME]", 0, 0, 9);
}

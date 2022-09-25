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
	
	bd->bg   = 0;
	bd->fg   = 0xffffff;
	bd->line = 2; bd->column = 84;
	
	char* text = "\
The features for this tab aren't implemented yet, so for now this is just a\n\
tab for basic information about the application.\n\n\n\
Some planned features:\n\
* Undo/Redo\n\
* Cut/Copy/Paste\n\
* Timeline tab (here) :\n\
    * tools for user-created visualizations of text\n\
    * timeline with points/intervals associated with annotations\n\
    * maps with point/regions\n\
* Semantic similarity visualizations (locality sensitive hashing)\n\
* Formats:\n\
    * epub\n\
    * pdf?\n\
    * html\n\
    * embedded images\n\
* Social functionality:\n\
    * share your fibration projects\n\
    * explore other people's projects\n\
    * collaboration\n\
    * comments / follow / curation / etc.\n\
    * entirely p2p\n\
";
	printTextRect(bd, b, text, 1, 1, (Rect){.h=40, .w=76, .x=84, .y=2});
}

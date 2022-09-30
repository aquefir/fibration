#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"
#include "textbox.h"

#include "SDL2/SDL.h"





void drawHighlightFile(Gfx* g, TextFile* f, Highlight* hs, int hct, Bookmark* bs, int bct){
	/*
		Draw text from textfile, at scroll position, with highlights and bookmarks.
		
		Highlights with color 0 should be ignored, we'll use those as gaps to
		make random insertion easier while maintaining sorting property.
		
		Bookmarks are just a colored symbol on the side next to the textline.
		Clicking it should filter annotations to just those at the bookmark.
	*/
}



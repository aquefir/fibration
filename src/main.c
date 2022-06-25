#include "stdint.h"
#include "string.h"
#include "stdio.h"
#include "assert.h"

#include "SDL2/SDL.h"

#include "gui.h"
#include "textbox.h"
#include "util.h"
#include "text.h"




/*
	TODO:
	x load and print files
	x switch to SDL2
	* build out editor
		x text printing
		x text wrapping
		x scroll wheel
		* quotes
		* highlighting
		* cursor
		x text entry
		* text edit
		* undo/redo
		* save/load
		* hyperlinks
	* visualization
		* entropy
		* semantic map
		* stylistic map
		* link distribution
*/


int main(int ac, char** as){
	Gfx g;
	int cont = 1;
	TextBox b;
	TextBuilder bd;
	

	SDL_Init(SDL_INIT_EVERYTHING);
	g.w      = 1280;
	g.h      =  720;
	g.window = SDL_CreateWindow("Fibration",
				SDL_WINDOWPOS_UNDEFINED,
				SDL_WINDOWPOS_UNDEFINED,
				g.w,
				g.h,
				SDL_WINDOW_SHOWN);
	g.screen = SDL_GetWindowSurface(g.window);
	g.font   = SDL_LoadBMP("font.bmp");
	b        = makeTextBox(g.h/12, g.w/8, 0, 0);
	
	TextEntry entry = makeTextEntry();
	Document    doc = makeDocument (1024);
	textToDocument(&doc, "\n", 1);
	Editor   editor = makeEditor   (doc);
	
	while(cont){
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			if(e.type == SDL_QUIT) cont = 0;
			
			/*
			if(e.type == SDL_MOUSEBUTTONDOWN){
				int mx = e.motion.x /  8;
				int my = e.motion.y / 12;
				int ix = (my * 160) + mx;
				
				if(b.icon[ix] == ICON_BUTTON){
					printf("BUTTON %i %i %i\n", b.func[ix], mx, my);
					if(b.func[ix] == 1){
						strcpy(tabs[tabct].tabname, "");
						tabct++;
					}else if(b.func[ix] == 3){
						tabct--;
					}
				}
			}*/
			
			if(e.type == SDL_KEYDOWN){
				switch(e.key.keysym.sym){
					case SDLK_UP   : {
						editor.scroll -= (editor.scroll >               0)? 1 : 0;
					} break;
					case SDLK_DOWN : {
						editor.scroll += (editor.scroll < editor.doc.fill)? 1 : 0;
					} break;
				}
			}else if(e.type == SDL_MOUSEWHEEL){
				editor.scroll -= e.wheel.y;
				editor.scroll = (editor.scroll <               0)
					? 0
					: editor.scroll;
				editor.scroll = (editor.scroll > editor.doc.fill)
					? editor.doc.fill
					: editor.scroll;
			}
			
			//updateTextEntry(&entry, e);
		}
		
		flushTextBox(&b);
		resetTextBuilder(&bd);

		//resetLineColor  (&bd, &b, 0x7f7f7f, 0       ,  0, -1, -1);
		//resetColumnColor(&bd, &b, 0x7f7f7f, 0       , 80, -1, -1);
		//printTabs       (&bd, &b, tabs, tabct);
		
		//printText(&bd, &b, entry.text, 1, 1);
		drawEditor(&bd, &b, &editor);
		drawTextBox (&g, &b);
		
		
		SDL_UpdateWindowSurface(g.window);
		SDL_Delay(30);
		editor.timer++;
	}
	SDL_Quit();
	return 0;
}

#include "stdint.h"
#include "string.h"
#include "stdio.h"
#include "assert.h"

#include "SDL/SDL.h"

#include "gui.h"
#include "textbox.h"
#include "util.h"
#include "text.h"




/*
	TODO:
	x load and print files
	* switch to SDL2
	* build out editor
		x text printing
		* text wrapping
		* scroll wheel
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
	
	/* rough prototyping code, though should eventually be shoved into tabs */
	char* 		text;
	int64_t	fsize;
	
	Tab tabs[32];
	int tabct = ac-1;
	{
		int i;
		for(i = 0; i < 32; i++){
			strcpy(tabs[i].tabname, "new tab");
			tabs[i].kind    = i % 3;
		}
	}
	
	
	
	if(ac > 1) loadFile(as[1], &text, &fsize);
	printf("%s\n", text);
	
	

	SDL_Init(SDL_INIT_EVERYTHING);
	g.screen = SDL_SetVideoMode(1280, 720, 32, 0);
	g.font   = SDL_LoadBMP( "font.bmp" );
	g.w      = 1280;
	g.h      =  720;
	b        = makeTextBox(g.h/12, g.w/8, 0, 0);
	
	TextEntry entry = makeTextEntry();
	Document    doc = makeDocument (1024);
	textToDocument(&doc, text, fsize);
	Editor   editor = makeEditor   (doc);
	
	while(cont){
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			if(e.type == SDL_QUIT) cont = 0;
			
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
			}
			
			if(e.type == SDL_KEYDOWN){
				switch(e.key.keysym.sym){
					case SDLK_UP   : { editor.scroll--; } break;
					case SDLK_DOWN : { editor.scroll++; } break;
				}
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
		
		
		SDL_Flip(g.screen);
		SDL_Delay(30);
	}
	SDL_Quit();
	return 0;
}

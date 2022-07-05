#include "stdint.h"
#include "string.h"
#include "stdio.h"
#include "assert.h"
#include "string.h"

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
	char* tx =
"all the snow has turned to water.\n\
christmas days have come and gone.\n\
broken toys and faded colors\n\
are all that's left to linger on.\n\
i hate graveyards and old pawn shops\n\
for they always bring me tears\n\
i can't forgive the way they robbed me\n\
of my childhood souvenirs.";
	Rope* rp;
	{
		
		rp = textToRope(tx, strlen(tx), 1);
		printf("%i, %i, %lu\n", ropeLineCount(rp), ropeGetSize(rp), strlen(tx));
		printRopeNode(rp, 0);
		printf("\n");
		
		int ln = 0;
		for(int i = 0; i < strlen(tx); i++){
			if(tx[i] == '\n'){ ln++; printf("%i %i\n", ln, i); }
		}
		
		for(int i = 0; i < 8; i++)
			printf("%i ", ropeLineIndex(rp, i));
		printf("\n");
		
		RopeIterator iter; ropeIterMake(&iter);
		ropeIterFind(rp, &iter, 0);
		for(int i = 0; i < 16; i++){
			if(ropeIterNext(rp, &iter)){
				printf("@ %i: ", i);
				printFrag(getIterFrag(&iter));
				printf(" [@%i]\n", iter.index);
			}else{
				printf("ITER ERROR\n");
			}
		}
		
		char* txt = ropeFlatRange(rp, 33, 97);
		printf("%s\n", txt);
	}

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
	
	Document    doc = makeBlankDocument(1024);
	Editor   editor = makeEditor(rp);
	
	while(cont){
		int docSize = ropeLineCount(editor.doc);
	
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
			
			if(e.type == SDL_MOUSEWHEEL){
				editor.scroll -= e.wheel.y;
				editor.scroll = (editor.scroll < 0)
					? 0
					: editor.scroll;
				editor.scroll = (editor.scroll > docSize)
					? docSize
					: editor.scroll;
			}
			
			updateEditor(&editor, e);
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

#include "stdint.h"
#include "string.h"
#include "stdio.h"
#include "assert.h"

#include "SDL/SDL.h"

#include "gui.h"
#include "textbox.h"
#include "util.h"




/*
	TODO:
	* load and print files
	* switch to SDL2
	* build out editor
		* text printing
		* text wrapping
		* scroll wheel
		* quotes
		* highlighting
		* cursor
		* text entry
		* text edit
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
	b        = makeTextBox(720/12, 1280/8, 0, 0);
	
	char textline[128];
	int  cursor = 0;
	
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
				char c = 0;
				switch(e.key.keysym.sym){
					case SDLK_a         : c = 'a' ; break;
					case SDLK_b         : c = 'b' ; break;
					case SDLK_c         : c = 'c' ; break;
					case SDLK_d         : c = 'd' ; break;
					case SDLK_e         : c = 'e' ; break;
					case SDLK_f         : c = 'f' ; break;
					case SDLK_g         : c = 'g' ; break;
					case SDLK_h         : c = 'h' ; break;
					case SDLK_i         : c = 'i' ; break;
					case SDLK_j         : c = 'j' ; break;
					case SDLK_k         : c = 'k' ; break;
					case SDLK_l         : c = 'l' ; break;
					case SDLK_m         : c = 'm' ; break;
					case SDLK_n         : c = 'n' ; break;
					case SDLK_o         : c = 'o' ; break;
					case SDLK_p         : c = 'p' ; break;
					case SDLK_q         : c = 'q' ; break;
					case SDLK_r         : c = 'r' ; break;
					case SDLK_s         : c = 's' ; break;
					case SDLK_t         : c = 't' ; break;
					case SDLK_u         : c = 'u' ; break;
					case SDLK_v         : c = 'v' ; break;
					case SDLK_w         : c = 'w' ; break;
					case SDLK_x         : c = 'x' ; break;
					case SDLK_y         : c = 'y' ; break;
					case SDLK_z         : c = 'z' ; break;
					case SDLK_0         : c = '0' ; break;
					case SDLK_1         : c = '1' ; break;
					case SDLK_2         : c = '2' ; break;
					case SDLK_3         : c = '3' ; break;
					case SDLK_4         : c = '4' ; break;
					case SDLK_5         : c = '5' ; break;
					case SDLK_6         : c = '6' ; break;
					case SDLK_7         : c = '7' ; break;
					case SDLK_8         : c = '8' ; break;
					case SDLK_9         : c = '9' ; break;
					case SDLK_EXCLAIM   : c = '!' ; break;
					case SDLK_QUESTION  : c = '?' ; break;
					case SDLK_MINUS     : c = '-' ; break;
					case SDLK_PLUS      : c = '+' ; break;
					case SDLK_PERIOD    : c = '.' ; break;
					case SDLK_COMMA     : c = ',' ; break;
					case SDLK_SPACE     : c = ' ' ; break;
					case SDLK_BACKSPACE : cursor--; break;
				}
				if(c){
					textline[cursor] = c;
					cursor++;
				}
				for(int i = cursor; i < 128; i++) textline[i] = 0;
			}
		}
		
		flushTextBox(&b);
		resetTextBuilder(&bd);

		//resetLineColor  (&bd, &b, 0x7f7f7f, 0       ,  0, -1, -1);
		//resetColumnColor(&bd, &b, 0x7f7f7f, 0       , 80, -1, -1);
		//printTabs       (&bd, &b, tabs, tabct);
		
		printText(&bd, &b, textline, 1, 1);
		
		drawTextBox (&g, &b);
		
		
		SDL_Flip(g.screen);
		SDL_Delay(15);
	}
	SDL_Quit();
	return 0;
}

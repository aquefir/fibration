#include "string.h"
#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"

#include "SDL2/SDL.h"



/*
	This is going to require a simple text editor with:
	* text entry
	* backspace
	* cut/copy/paste
	* undo/redo
	* highlighting
	* link insertion
	* navigation
	
	Rather than a single large file, this is based on many smaller notes.
*/



int insertChar(Annotation* an, char c){
	if(an->len >= 4096){ an->len = 4096; return -1; }
	an->text[an->cursor] = c;
	an->cursor++;
	an->len++;
	
	return an->cursor;
}

int removeChar(Annotation* an){
	if(an->len    <= 0){ an->len    = 0; return -1; }
	if(an->cursor <= 0){ an->cursor = 0; return -1; }
	if(an->text[an->cursor] == '\n') an->linect--;
	an->cursor--;
	an->len--;
	
	return an->cursor;
}

int incCursor (Annotation* an){
	if(an->cursor >= an->len) return 0;
	int anticursor = (4096 - an->len) + an->cursor;
	an->text[an->cursor] = an->text[anticursor];
	an->cursor++;
	return 1;
}

int decCursor (Annotation* an){
	if(an->cursor <= 0) return 0;
	int anticursor = (4096 - an->len) + an->cursor;
	an->text[anticursor-1] = an->text[an->cursor-1];
	an->cursor--;
	return 1;
}

int moveCursor(Annotation* an, int pos){
	if(pos <        0) pos = 0;
	if(pos >= an->len) pos = an->len;
	
	if      (pos < an->cursor){
		for(int i = 0; i < an->cursor-pos; i++) decCursor(an);
	}else if(pos > an->cursor){
		for(int i = 0; i < pos-an->cursor; i++) incCursor(an);
	}
	
	return 0;
}

int cpySegment(Annotation* an, int start, int end, char* segment){
	if(start >     end) return  0;
	if(start <       0) start = 0;
	if(end   > an->len) end = an->len;

	return 0;
}

int cutSegment(Annotation* an, int start, int end, char* segment){
	if(start >     end) return  0;
	if(start <       0) start = 0;
	if(end   > an->len) end = an->len;

	return 0;
}

int pstSegment(Annotation* an, int start, int end, char* segment){
	if(start >     end) return  0;
	if(start <       0) start = 0;
	if(end   > an->len) end = an->len;

	return 0;
}



int drawAnnotation(Gfx* g, int line, Notes* nt, int anix){
	Annotation anot = nt->annots[anix];
	if(anot.text == NULL) return 0;
	
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	int x = 82;
	int y = line;
	Rect r = (Rect){.h=80, .w=74, .x=83, .y=y+1};
	char text[4096];
	text[0] = '>';
	strcpy(&text[1], anot.text);
	printTextRect(bd, b, text, 0, 0, r);
	
	int h = 2 + (bd->line-y);
	int w = 76;
	fillColorBox(b, 0x3f3f3f, x, y, h, w);
	
	if(nt->select == anix){
		fillTextBox(b, '\xDF', x+1  , y    , 1  , w-2);	// top
		fillTextBox(b, '\xDC', x+1  , y+h-1, 1  , w-2);	// bottom
		fillTextBox(b, '\xDE', x    , y    , h  , 1  );	// left
		fillTextBox(b, '\xDD', x+w-1, y    , h  , 1  );	// right
	}
	
	{
		int l = bd->line, c = bd->column;
		bd->line = y; bd->column = x+w-3;
		bd->fg   = 0xff0000;
		printButton(bd, b, "[x]", 0, 0, 0x307);
		bd->line = l, bd->column = c;
		bd->fg   = 0xffffff;
	}
	for(int i = 0; i < h; i++) nt->anotPos[y+i] = anix;
	
	return 3;
}



void newAnnotation(Notes* nt){
	if(nt->anct+5 >= nt->ancap){
		Annotation* tmp = nt->annots;
		nt->annots      = malloc(sizeof(Annotation) * nt->ancap * 2);
		for(int i = 0; i < nt->anct; i++) nt->annots[i] = tmp[i];
		free(tmp);
		nt->ancap *= 2;
	}
	nt->annots[nt->anct] = (Annotation){.text=malloc(sizeof(char)*4096), 0, 0, 0};
	nt->annots[nt->anct].text[0] = 0;
	nt->anct++;
}


void updateNotesTab(FibreTable* ftab, SDL_Event e){
	int anct  = ftab->note.anct;
	int andem = ftab->note.andem;
	if(anct < andem)
		for(int i = anct; i < andem; i++)
			newAnnotation(&ftab->note);
	
	switch(e.type){
		case SDL_MOUSEWHEEL: {
			if(ftab->mx > 81){
				int line = ftab->note.scroll;
				line -= e.wheel.y;
				line = ( line < 0 ) ? 0 : line;
				line = ( line >= ftab->note.anct )
					? ftab->note.anct-1
					: line;
				ftab->note.scroll = line;
			}
		} break;
		
		case SDL_MOUSEBUTTONDOWN: {
			if( e.button.button == SDL_BUTTON_LEFT ){
				int x  = (e.button.x-4) /  8;
				int y  =  e.button.y    / 12;
				
				if(ftab->ctrl && (x >= 82) && (x < 158) && (y > 4)){
					if(ftab->note.anotPos[y] == ftab->note.select){
						// Text highlighting and other functions
					}else if(ftab->note.anotPos[y] != -1){
						ftab->note.scroll = ftab->note.anotPos[y];
						ftab->note.select = ftab->note.anotPos[y];
					}
				}
			}
		}break;
		
		case SDL_KEYDOWN : {
			char c = 0, C = 0;
			switch(e.key.keysym.sym){
				case SDLK_a           : { c = 'a' ; C = 'A'; } break;
				case SDLK_b           : { c = 'b' ; C = 'B'; } break;
				case SDLK_c           : { c = 'c' ; C = 'C'; } break;
				case SDLK_d           : { c = 'd' ; C = 'D'; } break;
				case SDLK_e           : { c = 'e' ; C = 'E'; } break;
				case SDLK_f           : { c = 'f' ; C = 'F'; } break;
				case SDLK_g           : { c = 'g' ; C = 'G'; } break;
				case SDLK_h           : { c = 'h' ; C = 'H'; } break;
				case SDLK_i           : { c = 'i' ; C = 'I'; } break;
				case SDLK_j           : { c = 'j' ; C = 'J'; } break;
				case SDLK_k           : { c = 'k' ; C = 'K'; } break;
				case SDLK_l           : { c = 'l' ; C = 'L'; } break;
				case SDLK_m           : { c = 'm' ; C = 'M'; } break;
				case SDLK_n           : { c = 'n' ; C = 'N'; } break;
				case SDLK_o           : { c = 'o' ; C = 'O'; } break;
				case SDLK_p           : { c = 'p' ; C = 'P'; } break;
				case SDLK_q           : { c = 'q' ; C = 'Q'; } break;
				case SDLK_r           : { c = 'r' ; C = 'R'; } break;
				case SDLK_s           : { c = 's' ; C = 'S'; } break;
				case SDLK_t           : { c = 't' ; C = 'T'; } break;
				case SDLK_u           : { c = 'u' ; C = 'U'; } break;
				case SDLK_v           : { c = 'v' ; C = 'V'; } break;
				case SDLK_w           : { c = 'w' ; C = 'W'; } break;
				case SDLK_x           : { c = 'x' ; C = 'X'; } break;
				case SDLK_y           : { c = 'y' ; C = 'Y'; } break;
				case SDLK_z           : { c = 'z' ; C = 'Z'; } break;
				case SDLK_1           : { c = '1' ; C = '!'; } break;
				case SDLK_2           : { c = '2' ; C = '@'; } break;
				case SDLK_3           : { c = '3' ; C = '#'; } break;
				case SDLK_4           : { c = '4' ; C = '$'; } break;
				case SDLK_5           : { c = '5' ; C = '%'; } break;
				case SDLK_6           : { c = '6' ; C = '^'; } break;
				case SDLK_7           : { c = '7' ; C = '&'; } break;
				case SDLK_8           : { c = '8' ; C = '*'; } break;
				case SDLK_9           : { c = '9' ; C = '('; } break;
				case SDLK_0           : { c = '0' ; C = ')'; } break;
				case SDLK_MINUS       : { c = '-' ; C = '_'; } break;
				case SDLK_EQUALS      : { c = '=' ; C = '+'; } break;
				case SDLK_PERIOD      : { c = '.' ; C = '>'; } break;
				case SDLK_COMMA       : { c = ',' ; C = '<'; } break;
				case SDLK_LEFTBRACKET : { c = '[' ; C = '{'; } break;
				case SDLK_RIGHTBRACKET: { c = ']' ; C = '}'; } break;
				case SDLK_SEMICOLON   : { c = ';' ; C = ':'; } break;
				case SDLK_QUOTE       : { c = '\''; C = '"'; } break;
				case SDLK_SLASH       : { c = '/' ; C = '?'; } break;
				case SDLK_BACKSLASH   : { c = '\\'; C = '|'; } break;
				case SDLK_BACKQUOTE   : { c = '`' ; C = '~'; } break;
				case SDLK_SPACE       : { c = ' ' ; C = ' '; } break;
				case SDLK_RETURN      : {
					// insert line
					//insertLine(&ed->doc, ed->cursorLine);
					//ed->cursorLine;
				}break;
				case SDLK_LEFT        : {
					/*
					ed->cursorColumn--;
					if(ed->cursorColumn < 0){
						ed->cursorLine--;
						if(ed->cursorLine < 0){
							ed->cursorLine   = 0;
							ed->cursorColumn = 0;
						}else{
						//ed->cursorColumn = ed->doc.lines[ed->cursorLine].len-1;
						}
					}*/
				} break;
				case SDLK_RIGHT       : {
					/*
					ed->cursorColumn++;
					if(ed->cursorColumn >= ed->doc.lines[ed->cursorLine].len){
						ed->cursorLine++;
						if(ed->cursorLine >= ed->doc.fill){
							//ed->cursorLine   = ed->doc.fill-1;
							//ed->cursorColumn = ed->doc.lines[ed->doc.fill-1].len;
						}
					}*/
				} break;
				case SDLK_UP          : {
					//ed->cursorLine--;
					//if(ed->cursorLine < 0){
					//	ed->cursorLine   = 0;
					//	ed->cursorColumn = 0;
					//}
				}break;
				case SDLK_DOWN        : {
					//ed->cursorLine++;
					/*
					if(ed->cursorLine >= ed->doc.fill){
						ed->cursorLine   = ed->doc.fill-1;
						ed->cursorColumn = ed->doc.lines[ed->doc.fill-1].len;
					}*/
				}break;
				case SDLK_LSHIFT      :
				case SDLK_RSHIFT      : {
					ftab->shift++;
				}break;
				case SDLK_LALT        :
				case SDLK_RALT        : {
					ftab->alt++;
				}break;
				case SDLK_LCTRL       :
				case SDLK_RCTRL       : {
					ftab->ctrl++;
				}break;
				case SDLK_BACKSPACE   : {
					// backspace
				}break;
			}
			if(c){
				if(ftab->shift){
					// insert C
				}else{
					// insert c
				}
				//ed->cursorColumn++;
			}
		}break;
		
		case SDL_KEYUP : {
			switch(e.key.keysym.sym){
				case SDLK_LSHIFT :
				case SDLK_RSHIFT : {
					ftab->shift--;
				}break;
				case SDLK_LALT   :
				case SDLK_RALT   : {
					ftab->alt--;
				}break;
				case SDLK_LCTRL  :
				case SDLK_RCTRL  : {
					ftab->ctrl--;
				}break;
			}
		}break;
	}
}

void drawNotesTab(Gfx* g, FibreTable* ftab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	{
		fillColorBox(b, 0x5f5f5f, 81, 1, 4, 79);
		fillColorBox(b, 0x3f3f3f, 82, 2, 2, 77);
		Rect r = (Rect){.h=2, .w=75, .x=82, .y=2};
		char text[256];
		text[0] = '>';
		strcpy(&text[1], ftab->note.textBar);
		printTextRect(bd, b, text, 0, 0, r);
		
		bd->fg   = (ftab->note.noteMode == NM_TAG_MATCH)? 0x00ffff : 0x007f7f;
		bd->line = 4; bd->column = 83;
		printButton(bd, b, "[? TAG]", 0, 0, 0x300);
		
		bd->fg   = (ftab->note.noteMode == NM_TXT_MATCH)? 0xff00ff : 0x7f007f;
		bd->column =  93;
		printButton(bd, b, "[? TXT]", 0, 0, 0x301);
		
		bd->fg   = (ftab->note.noteMode == NM_TXT_SIMIL)? 0xffff00 : 0x7f7f00;
		bd->column = 103;
		printButton(bd, b, "[? SIM]", 0, 0, 0x302);
		
		bd->fg   = (ftab->note.noteMode == NM_TAG_INSRT)? 0x5f5fff : 0x3f3f7f;
		bd->line = 4; bd->column = 113;
		printButton(bd, b, "[+ TAG]", 0, 0, 0x303);
		
		bd->fg   = (ftab->note.noteMode == NM_SEQ_INSRT)? 0x5fff5f : 0x3f7f3f;
		bd->column = 123;
		printButton(bd, b, "[+ SEQ]", 0, 0, 0x304);
		
		bd->fg   = (ftab->note.noteMode == NM_LNK_INSRT)? 0xff5f5f : 0x7f3f3f;
		bd->column = 133;
		printButton(bd, b, "[+ LNK]", 0, 0, 0x305);
		
		bd->fg   = 0xffffff;
		bd->column = 155;
		printButton(bd, b, "[>>]", 0, 0, 0x306);
	}
	
	bd->bg   = 0x3f3f3f;
	bd->fg   = 0xffffff;
	bd->line = 6; bd->column = 84;
	printButton(bd, b, "[+ NOTE]", 0, 0, 7);
	
	bd->line = 6; bd->column = 94;
	printButton(bd, b, "[+ SEQ]" , 0, 0, 0x310);
	
	bd->column = 140;
	char num[256];
	sprintf(num, ">%i  @%i  =%i", ftab->note.select, ftab->note.scroll, ftab->note.anct);
	printText(bd, b, num, 0, 0);
	
	bd->line   = 8; bd->column = 83;
	int scroll = ftab->note.scroll;
	for(int i  = 0;      i < 64; i++) ftab->note.anotPos[i] = -1;
	for(int i  = scroll; i < ftab->note.anct; i++){
		int  y = bd->line;
		bd->line  += drawAnnotation(g, y, &ftab->note, i);
		bd->column = 83;
	}
	
	
	
}




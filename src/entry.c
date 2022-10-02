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
int dumpEntry(Entry* e, char* text, int markCursor){
	int    ix = 0;
	for(int i = 0; i < e->cursor; i++){ text[ix] = e->text[i]; ix++; }
	int lim   = e->sizelimit;
	int  anti = (lim - e->len) + e->cursor;
	if(markCursor){
		text[ix]  = '\xb0';
		ix++;
		if(e->text[anti] != '\n') anti++;
	}
	for(int i = anti; i <    lim; i++){ text[ix] = e->text[i]; ix++; }
	
	if(markCursor) ix++;
	text[ix]  = 0;
	return e->len;
}


int cursorCol(Entry* e){
	int c = 0;
	for(int i = e->cursor; i >= 0; i--){
		if(e->text[i] == '\n') return c;
		c++;
	}
	return c;
}


int cursorLin(Entry* e){
	int l = 1;
	for(int i = e->cursor; i >= 0; i--)
		if(e->text[i] == '\n') l++;
	return l;
}


int insertChar(Entry* e, char c){
	if(e == NULL) return -1;
	int lim = e->sizelimit;
	if(e->len >= lim){              e->len = lim;  return -1; }
	if((c == '\n') && (e->linect >= e->linelimit)) return -1;
	e->text[e->cursor] = c;
	e->cursor++;
	e->len++;
	if(c == '\n'){
		e->linect++;
		e->line++;
		e->column = 0;
	}else{
		e->column++;
	}
	if(e->moving){
		e->line   = cursorLin(e);
		e->column = cursorCol(e);
		e->moving = 0;
	}
	
	if(e->column > e->colmlimit) return insertChar(e, '\n');
	
	return e->cursor;
}

int removeChar(Entry* e){
	if(e == NULL) return -1;
	if(e->len    <= 0){ e->len    = 0; return -1; }
	if(e->cursor <= 0){ e->cursor = 0; return -1; }
	if(e->text[e->cursor] == '\n'){
		e->linect--;
		e->line--;
	}else{
		e->column--;
	}
	e->cursor--;
	e->len--;
	if(e->moving){
		e->line   = cursorLin(e);
		e->column = cursorCol(e);
		e->moving = 0;
	}
	
	return e->cursor;
}

int incCursor (Entry* e, int setPos){
	if(e == NULL) return -1;
	if(e->cursor >= e->len) return 0;
	int lim        = e->sizelimit;
	int anticursor = (lim - e->len) + e->cursor;
	e->text[e->cursor] = e->text[anticursor];
	e->cursor++;
	
	if(setPos){
		e->moving = 1;
		e->line   = cursorLin(e);
		e->column = cursorCol(e);
	}
	
	return 1;
}

int decCursor (Entry* e, int setPos){
	if(e == NULL) return -1;
	if(e->cursor <= 0) return 0;
	int lim        = e->sizelimit;
	int anticursor = (lim - e->len) + e->cursor;
	e->text[anticursor-1] = e->text[e->cursor-1];
	e->cursor--;
	
	if(setPos){
		e->moving = 1;
		e->line   = cursorLin(e);
		e->column = cursorCol(e);
	}
	
	return 1;
}

int upCursor (Entry* e){
	if(e == NULL) return -1;
	if(e->cursor >= e->len) return 0;
	e->moving = 1;
	
	if(e->line == 0){
		for(int i = 0; i < e->cursor; i++) decCursor(e, 0);
		e->line = 0;
		return 1;
	}else{
		while((e->cursor > 0) && (e->text[e->cursor] != '\n'))
			decCursor(e, 0);
		int ix = 0;
		while((ix < e->column) && (e->cursor < e->len) && (e->text[e->cursor] != '\n')){
			incCursor(e, 0);
			ix++;
		}
		e->line--;
	}
	
	return 1;
}

int dnCursor (Entry* e){
	if(e == NULL) return -1;
	if(e->cursor <= 0) return 0;
	e->moving = 1;
	
	if(e->line+1 == e->linect){
		for(int i = 0; i < e->cursor; i++) incCursor(e, 0);
		e->line = e->linect-1;
		return 1;
	}else{
		while((e->cursor < e->len) && (e->text[e->cursor] != '\n'))
			incCursor(e, 0);
		incCursor(e, 0);
		int ix = 0;
		while((ix < e->column) && (e->cursor < e->len) && (e->text[e->cursor] != '\n')){
			incCursor(e, 0);
			ix++;
		}
		e->line++;
	}
	
	return 1;
}

int moveCursor(Entry* e, int pos){
	if(e == NULL) return -1;
	if(pos <       0) pos = 0;
	if(pos >= e->len) pos = e->len;
	
	if      (pos < e->cursor){
		for(int i = 0; i < e->cursor-pos; i++) decCursor(e, 1);
	}else if(pos > e->cursor){
		for(int i = 0; i < pos-e->cursor; i++) incCursor(e, 1);
	}
	
	return 0;
}

int cpySegment(Entry* e, int start, int end, char* segment){
	if(e == NULL) return -1;
	if(start >    end) return  0;
	if(start <      0) start = 0;
	if(end   > e->len) end = e->len;

	return 0;
}

int cutSegment(Entry* e, int start, int end, char* segment){
	if(e == NULL) return -1;
	if(start >    end) return  0;
	if(start <      0) start = 0;
	if(end   > e->len) end = e->len;

	return 0;
}

int pstSegment(Entry* e, int start, int end, char* segment){
	if(e == NULL) return -1;
	if(start >    end) return  0;
	if(start <      0) start = 0;
	if(end   > e->len) end = e->len;

	return 0;
}


void updateEntry(SDL_Event e, FibreTable* ftab){
	if((e.type != SDL_KEYDOWN) && (e.type != SDL_KEYUP)) return;
	ftab->activemarker++;

	Entry* entry = NULL;
	switch(ftab->entrymode){
		case ETM_NIL  : break;
		case ETM_ANOT : {
			if(ftab->note.select < 0){
				ftab->entrymode = ETM_NIL;
				break;
			}
			entry = &ftab->note.annots[ftab->note.select].entry;
			entry->activemarker = ftab->activemarker;
		}break;
		case ETM_FILE : break;
		case ETM_NBAR : {
			ftab->note.select   = -1;
			entry = &ftab->note.textbar;
			entry->activemarker = ftab->activemarker;
		} break;
		case ETM_HBAR : {
			entry = &ftab->hmap.textbar;
			entry->activemarker = ftab->activemarker;
		} break;
	}

	switch(e.type){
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
				case SDLK_RETURN      : { insertChar(entry, '\n'); } break;
				case SDLK_LEFT        : { decCursor (entry,    1); } break;
				case SDLK_RIGHT       : { incCursor (entry,    1); } break;
				case SDLK_UP          : {  upCursor (entry      ); } break;
				case SDLK_DOWN        : {  dnCursor (entry      ); } break;
				case SDLK_LSHIFT      :
				case SDLK_RSHIFT      : { ftab->shift++;     }break;
				case SDLK_LALT        :
				case SDLK_RALT        : { ftab->alt  ++;     }break;
				case SDLK_LCTRL       :
				case SDLK_RCTRL       : { ftab->ctrl ++;     }break;
				case SDLK_BACKSPACE   : { removeChar(entry); }break;
			}
			if(c){
				if(ftab->shift){
					insertChar(entry, C);
				}else{
					insertChar(entry, c);
				}
			}
		}break;
		
		case SDL_KEYUP : {
			switch(e.key.keysym.sym){
				case SDLK_LSHIFT :
				case SDLK_RSHIFT : { ftab->shift--; }break;
				case SDLK_LALT   :
				case SDLK_RALT   : { ftab->alt  --; }break;
				case SDLK_LCTRL  :
				case SDLK_RCTRL  : { ftab->ctrl --; }break;
			}
		}break;
	
	}
}

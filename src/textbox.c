#include "stdint.h"
#include "string.h"
#include "stdio.h"
#include "assert.h"

#include "SDL2/SDL.h"

#include "textbox.h"









TextBox makeTextBox(int h, int w, int x, int y){
	TextBox ret;
	int i;
	
	ret.h = h;
	ret.w = w;
	ret.x = x;
	ret.y = y;
	ret.textA = malloc(sizeof(uint8_t ) * h * w);
	ret.bgA   = malloc(sizeof(uint32_t) * h * w);
	ret.fgA   = malloc(sizeof(uint32_t) * h * w);
	ret.funcA = malloc(sizeof(uint32_t) * h * w);
	ret.iconA = malloc(sizeof(Icon    ) * h * w);
	
	ret.textB = malloc(sizeof(uint8_t ) * h * w);
	ret.bgB   = malloc(sizeof(uint32_t) * h * w);
	ret.fgB   = malloc(sizeof(uint32_t) * h * w);
	ret.funcB = malloc(sizeof(uint32_t) * h * w);
	ret.iconB = malloc(sizeof(Icon    ) * h * w);
	
	ret.text  = ret.textA;
	ret.bg    = ret.bgA;
	ret.fg    = ret.fgA;
	ret.func  = ret.funcA;
	ret.icon  = ret.iconA;
	ret.flip  = 0;
	
	ret.hll_opn = -1;
	ret.hll_end = -1;
	ret.hlc_opn = -1;
	ret.hlc_end = -1;
	for(i = 0; i < (h * w); i++){
		ret.textA[i] = 0;
		ret.bgA  [i] = 0;
		ret.fgA  [i] = 0xffffff;
		ret.funcA[i] = 0;
		ret.iconA[i] = ICON_VOID;
		
		ret.textB[i] = 0;
		ret.bgB  [i] = 0;
		ret.fgB  [i] = 0xffffff;
		ret.funcB[i] = 0;
		ret.iconB[i] = ICON_VOID;
	}
	return ret;
}


int printText(TextBuilder* bd, TextBox* b, char* txt, int lineWrap, int colWrap){
	int i = 0;
	while(txt[i]){
		if(txt[i] == '\n'){
			bd->line++;
			bd->column = 0;
		}else if(txt[i] == '\t'){
			bd->column += 4;
			if(bd->column >= b->w){
				if(!colWrap) return 0;
				bd->column = 0;
				bd->line++;
				if(bd->line >= b->h){
					if(!lineWrap) return 0;
					bd->line = 0;
				}
			}
		}else{
			int ix = (bd->line * b->w) + bd->column;
			b->text[ix] = txt[i];
			b->bg  [ix] = bd->bg;
			b->fg  [ix] = bd->fg;
			b->icon[ix] = ICON_TEXT;
		}
		bd->column++;
		if(bd->column >= b->w){
			if(!colWrap) return 0;
			bd->column = 0;
			bd->line++;
			if(bd->line >= b->h){
				if(!lineWrap) return 0;
				bd->line = 0;
			}
		}
		i++;
	}
	return 1;
}

int printSpace(TextBuilder* bd, TextBox* b, int len, int lineWrap, int colWrap){
	for(int i = 0; i < len; i++){
		int ix = (bd->line * b->w) + bd->column;
		b->text[ix] = ' ';
		b->bg  [ix] = bd->bg;
		b->fg  [ix] = bd->fg;
		b->icon[ix] = ICON_VOID;
		
		bd->column++;
		if(bd->column >= b->w){
			if(!colWrap) return 0;
			bd->column = 0;
			bd->line++;
			if(bd->line >= b->h){
				if(!lineWrap) return 0;
				bd->line = 0;
			}
		}
	}
	return 1;
}

int printTextSize(TextBuilder* bd, TextBox* b, char* txt, int len, int lineWrap, int colWrap){
	char* text = alloca(sizeof(char) * (len+1));
	for(int  i = 0; i < len; i++) text[i] = txt[i];
	text[len]  = 0;
	return printText(bd, b, text, lineWrap, colWrap);
}

int printNumber(TextBuilder* bd, TextBox* b, int n, int len, int lineWrap, int colWrap){
	char* txt = alloca(sizeof(char) * (len+1));
	txt[len]  = 0;
	for(int i = 0;     i < len; i++) txt[i] = ' ';
	for(int i = len-1; i >=  0; i--){
		if(n == 0){
			txt[i] = (i == len-1)? '0' : ' ';
		}else{
			txt[i] = '0' + (n % 10);
			n      = n / 10;
		}
	}
	return printText(bd, b, txt, lineWrap, colWrap);
}


void setTextColor(TextBuilder* bd, uint32_t bg, uint32_t fg){
	bd->bg = bg;
	bd->fg = fg;
}


void resetLineColor(TextBuilder* bd, TextBox* b, uint32_t bg, uint32_t fg, int line, int max, int min){
	int ix = line * b->w;
	int i;
	if(max >= 0)
		max   = (max > b->w)? b->w : max;
	else
		max   = b->w;
	if(min >= 0)
		min   = (min <    0)?    0 : min;
	else
		min   = 0;
	for(i = min; i < max; i++){
		b->bg  [ix+i] = bg;
		b->fg  [ix+i] = fg;
		b->icon[ix+i] = ICON_VOID;
		b->func[ix+i] = 0;
	}
}

void resetColumnColor(TextBuilder* bd, TextBox* b, uint32_t bg, uint32_t fg, int column, int max, int min){
	int ix = column;
	int i;
	if(max >= 0)
		max   = (max > b->w)? b->w : max;
	else
		max   = b->h;
	if(min >= 0)
		min   = (min <    0)?    0 : min;
	else
		min   = 0;
	for(i = min; i < max; i++){
		b->bg  [ix] = bg;
		b->fg  [ix] = fg;
		b->icon[ix] = ICON_VOID;
		b->func[ix] = 0;
		ix       += b->w;
	}
}

void resetTextBuilder(TextBuilder* bd){
	bd->bg    = 0;
	bd->fg    = 0xffffff;
	bd->line  = 0;
	bd->column= 0;
}


int printButton(TextBuilder* bd, TextBox* b, char* txt, int lineWrap, int colWrap, uint32_t fn){
	int i = 0;
	while(txt[i]){
		if(txt[i] == '\n'){
			bd->line++;
			bd->column = 0;
		}else{
			int ix = (bd->line * b->w) + bd->column;
			b->text[ix] = txt[i];
			b->bg  [ix] = bd->bg;
			b->fg  [ix] = bd->fg;
			b->icon[ix] = ICON_BUTTON;
			b->func[ix] = fn;
		}
		bd->column++;
		if(bd->column >= b->w){
			if(!colWrap) return 0;
			bd->column = 0;
			bd->line++;
			if(bd->line >= b->h){
				if(!lineWrap) return 0;
				bd->line = 0;
			}
		}
		i++;
	}
	return 1;
}



void drawTextBox(Gfx* g, TextBox* b){
	int i, j;
	uint32_t* pix  = g->screen->pixels;
	uint32_t* font = g->font  ->pixels;

	for(i = 0; i < b->h; i++){
		for(j = 0; j < b->w; j++){
			int      ix = (i * b->w) + j;
			uint8_t   c = b->text[ix];
			uint32_t bg = b->bg  [ix];
			uint32_t fg = b->fg  [ix];
			uint32_t fn = b->func[ix];
			Icon   icon = b->icon[ix];
			
			if((b->textA[ix] != b->textB[ix])
			|| (b->bgA  [ix] != b->bgB  [ix])
			|| (b->fgA  [ix] != b->fgB  [ix])
			|| (b->funcA[ix] != b->funcB[ix])
			|| (b->iconA[ix] != b->iconB[ix])){
				int isHighlight = (i >= b->hll_opn) && (i <= b->hll_end) && (j >= b->hlc_opn) && (j <= b->hlc_end);
			
				int xi, yi;
				for(yi = 0; yi < 12; yi++){
					for(xi = 0; xi < 8; xi++){
						int x, y, px, cx, cy, ci;
						x = xi + b->x + (j *  8);
						y = yi + b->y + (i * 12);
						px= (y * g->w) + x;
					
						cx= ((c % 16) *  8) + xi;
						cy= ((c / 16) * 12) + yi;
						ci= (cy * 128) + cx;
						
						pix[px] = (font[ci / 4] & (1l << ((ci % 4) * 8)))? bg : fg;
					}
				}
			}
		}
	}
	
	b->flip = ~b->flip;
	if(!b->flip){
		b->text = b->textA;
		b->bg   = b->bgA;
		b->fg   = b->fgA;
		b->func = b->funcA;
		b->icon = b->iconA;
	}else{
		b->text = b->textB;
		b->bg   = b->bgB;
		b->fg   = b->fgB;
		b->func = b->funcB;
		b->icon = b->iconB;
	}
}

void flushTextBox(TextBox* b){
	for(int i = 0; i < (b->h * b->w); i++){
		b->text[i] = 0;
		b->bg  [i] = 0;
		b->fg  [i] = 0xffffff;
		b->func[i] = 0;
		b->icon[i] = ICON_VOID;
	}
}




TextEntry   makeTextEntry(){
	TextEntry ret;
	ret.shift  = 0;
	ret.held   = 0;
	ret.cursor = 0;
	ret.latest = 0;
	for(int  i = 0; i < 256; i++) ret.text[i] = 0;
	return ret;
}

void updateTextEntry(TextEntry* entry, SDL_Event e){
	if(e.type == SDL_KEYDOWN){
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
			case SDLK_RETURN      : { c = '\n'; C = '\n';} break;
			case SDLK_LSHIFT      :
			case SDLK_RSHIFT      : {
				entry->shift++;
			}break;
			case SDLK_LALT        :
			case SDLK_RALT        : {
				entry->alt++;
			}break;
			case SDLK_LCTRL       :
			case SDLK_RCTRL       : {
				entry->ctrl++;
			}break;
			case SDLK_BACKSPACE   : entry->cursor--; break;
		}
		if(c){
			if(entry->ctrl){
				if(c == '\n'){
					// Enter command
					printf("COMMAND\n");
				}
			}
			if(entry->shift){
				entry->text[entry->cursor] = C;
				entry->cursor++;
			}else{
				entry->text[entry->cursor] = c;
				entry->cursor++;
			}
			entry->delta = 1;
		}
		for(int i = entry->cursor; i < 256; i++) entry->text[i] = 0;
	}else if(e.type == SDL_KEYUP){
		switch(e.key.keysym.sym){
			case SDLK_LSHIFT :
			case SDLK_RSHIFT : {
				entry->shift--;
			}break;
			case SDLK_LALT   :
			case SDLK_RALT   : {
				entry->alt--;
			}break;
			case SDLK_LCTRL  :
			case SDLK_RCTRL  : {
				entry->ctrl--;
			}break;
		}
	}
}





Document makeDocument(int size){
	Document ret;
	ret.lines  = malloc(sizeof(Line) * size);
	ret.size   = size;
	ret.fill   = 0;
	return ret;
}


Document makeBlankDocument(int size){
	Document ret;
	ret.lines	= malloc(sizeof(Line) * size);
	for(int i = 0; i < size; i++){
		ret.lines[i] = (Line){
			.text   = malloc(sizeof(char) * 512),
			.len    = 0,
			.cap    = 512,
			.flags  = LF_NO_FLAGS
		};
	}
	ret.size	= size;
	ret.fill	= 1;
	return ret;
}


Editor makeEditor(Document doc){
	Editor ret;
	ret.doc          = doc;
	ret.scroll       = 0;
	ret.cursorLine   = 0;
	ret.cursorColumn = 0;
	ret.timer        = 0;
	ret.alt          = 0;
	ret.shift        = 0;
	ret.ctrl         = 0;;
	return ret;
}

void drawEditor(TextBuilder* bd, TextBox* b, Editor* e){
	int linew = 0;
	int lines = e->doc.fill;
	while(lines){
		linew++;
		lines /= 10;
	}

	int  line = e->scroll;
	for(int i = 0; i < b->h; i++){
		if(line < e->doc.fill){
			setTextColor(bd, 0x3f3f3f, 0xffffff);
			printNumber(bd, b, line+1, linew, 1, 1);
			bd->column++;
			int col = bd->column;
			int lin = bd->line;
			setTextColor(bd,        0, 0xffffff);
			printTextSize(bd, b, e->doc.lines[line].text, e->doc.lines[line].len, 1, 1);
			if((e->cursorLine == line) && ((e->timer / 16) & 1)){
				int c = (e->cursorColumn >= e->doc.lines[line].len)? e->doc.lines[line].len : e->cursorColumn;
				int y =  lin + ((col + c) / b->w);
				int x = (col + c) % b->w;
				if((x >= 0) && (x < b->w) && (y >= 0) && (y < b->h))
					b->text[(y * b->w) + x] = 177;
			}
			bd->line++;
			bd->column = 0;
		}else{
			setTextColor(bd, 0x3f3f3f, 0xffffff);
			printSpace(bd, b, linew, 1, 1);
			bd->column++;
			setTextColor(bd,        0, 0xffffff);
			bd->line++;
			bd->column = 0;
		}
		line++;
	}
}


void growDocument(Document* doc, int size){
	if(size > doc->size){
		Line*   ls = doc->lines;
		doc->lines = malloc(sizeof(Line) * size);
		for(int  i = 0; i < doc->fill; i++) ls[i] = doc->lines[i];
		doc->size  = size;
		free(ls);
	}
}


void textToDocument(Document* doc, char* text, int len){
	int  line = 1;
	for(int i = 0; i < len; i++){
		if(text[i] == '\n'){
			line++;
		}
	}
	growDocument(doc, line * 2);
	line = 0;
	char*  ll = text;
	int    lp = 0;
	for(int i = 0; i < len; i++){
		if(text[i] == '\n'){
			doc->lines[line].text  = ll;
			doc->lines[line].len   = i-lp;
			doc->lines[line].flags = LF_READ_ONLY;
			ll = &text[i+1];
			lp = i+1;
			line++;
		}
	}
	doc->fill = line;
}


void insertLine(Document* doc, int l){
	l = (l <          0)?           0 : l;
	l = (l >= doc->fill)? doc->fill-1 : l;
	
	if(doc->fill+5 >= doc->size){
		Line*   ls = doc->lines;
		doc->size *= 2;
		doc->lines = malloc(sizeof(Line) * doc->size);
		for(int i = 0; i < doc->fill; i++) doc->lines[i] = ls[i];
		free(ls);
	}
	
	for(int i = doc->fill; i > l-1; i--)
		doc->lines[i] = doc->lines[i-1];
	doc->fill++;
	doc->lines[l] = (Line){
		.text   = malloc(sizeof(char) * 512),
		.len    = 0,
		.cap    = 512,
		.flags  = LF_NO_FLAGS
	};
	
	printf("\n");
	for(int i = 0; i < doc->fill; i++){
		printf("%i : %p %i/%i\n", i, doc->lines[i].text, doc->lines[i].len, doc->lines[i].cap);
	}
}

void insertChar(Document* doc, int l, int col, char c){
	l = (l <          0)?           0 : l;
	l = (l >= doc->fill)? doc->fill-1 : l;
	
	if(doc->lines[l].len+5 >= doc->lines[l].cap){
		char*   tx = doc->lines[l].text;
		doc->lines[l].cap *= 2;
		doc->lines[l].text = malloc(sizeof(char) * doc->lines[l].cap);
		for(int i = 0; i < doc->lines[l].len; i++) doc->lines[l].text[i] = tx[i];
		free(tx);
	}
	for(int i = doc->lines[l].len; i > col; i--)
		doc->lines[l].text[i] = doc->lines[l].text[i-1];
	doc->lines[l].len++;
	doc->lines[l].text[col] = c;
}



void updateEditor(Editor* ed, SDL_Event e){
	if(e.type == SDL_KEYDOWN){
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
				insertLine(&ed->doc, ed->cursorLine+1);
				ed->cursorLine++;
			}break;
			case SDLK_LEFT        : {
				ed->cursorColumn--;
				if(ed->cursorColumn < 0){
					ed->cursorLine--;
					if(ed->cursorLine < 0){
						ed->cursorLine   = 0;
						ed->cursorColumn = 0;
					}else{
						ed->cursorColumn = ed->doc.lines[ed->cursorLine].len-1;
					}
				}
			} break;
			case SDLK_RIGHT       : {
				ed->cursorColumn++;
				if(ed->cursorColumn >= ed->doc.lines[ed->cursorLine].len){
					ed->cursorLine++;
					if(ed->cursorLine >= ed->doc.fill){
						ed->cursorLine   = ed->doc.fill-1;
						ed->cursorColumn = ed->doc.lines[ed->doc.fill-1].len;
					}
				}
			} break;
			case SDLK_UP          : {
				ed->cursorLine--;
				if(ed->cursorLine < 0){
					ed->cursorLine   = 0;
					ed->cursorColumn = 0;
				}
			}break;
			case SDLK_DOWN        : {
				ed->cursorLine++;
				if(ed->cursorLine >= ed->doc.fill){
					ed->cursorLine   = ed->doc.fill-1;
					ed->cursorColumn = ed->doc.lines[ed->doc.fill-1].len;
				}
			}break;
			case SDLK_LSHIFT      :
			case SDLK_RSHIFT      : {
				ed->shift++;
			}break;
			case SDLK_LALT        :
			case SDLK_RALT        : {
				ed->alt++;
			}break;
			case SDLK_LCTRL       :
			case SDLK_RCTRL       : {
				ed->ctrl++;
			}break;
			case SDLK_BACKSPACE   : {
				// backspace
			}break;
		}
		if(c){
			if(ed->shift){
				// insert C
				insertChar(&ed->doc, ed->cursorLine, ed->cursorColumn, C);
			}else{
				// insert c
				insertChar(&ed->doc, ed->cursorLine, ed->cursorColumn, c);
			}
			ed->cursorColumn++;
		}
	}else if(e.type == SDL_KEYUP){
		switch(e.key.keysym.sym){
			case SDLK_LSHIFT :
			case SDLK_RSHIFT : {
				ed->shift--;
			}break;
			case SDLK_LALT   :
			case SDLK_RALT   : {
				ed->alt--;
			}break;
			case SDLK_LCTRL  :
			case SDLK_RCTRL  : {
				ed->ctrl--;
			}break;
		}
	}
}


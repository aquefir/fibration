#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"
#include "analysis.h"



int nextLine(TextFile f, int ix){
	if(ix < 0) return 0;
	for(int i = ix; i < f.len; i++){
		if((f.text[ix] == '\n') || (f.text[ix] == '\v')){
			return i;
		}
	}
	return f.len;
}


int getLineTable(TextFile* f){
	f-> linect  = 1;
	f->dlinect  = 1;
	int  fill   = 0;
	for(int i   = 0; i < f->len; i++){
		if(f->text[i] == '\n'){
			f-> linect++;
			f->dlinect++;
			fill = 0;
		}
		fill++;
		if(fill >= 80){
			f->dlinect++;
			fill = 0;
		}
	}
	f->lines        = malloc(sizeof(int) * f-> linect);
	f->drawlines    = malloc(sizeof(int) * f->dlinect);
	f-> linect      = 1;
	f->dlinect      = 1;
	f->    lines[0] = 0;
	f->drawlines[0] = 0;
	fill            = 0;
	for(int i       = 0; i < f->len; i++){
		if(f->text[i] == '\n'){
			f->    lines[f-> linect] = i+1;
			f-> linect++;
			f->drawlines[f->dlinect] = i+1;
			f->dlinect++;
			fill = 0;
		}
		fill++;
		if(fill >= 80){
			f->drawlines[f->dlinect] = i;
			f->dlinect++;
			fill = 0;
		}
	}
	return f->linect;
}


void preprocessText(TextFile* f){
	if(f->len < 2048){
		char* tmp = f->text;
		f->text   = malloc(sizeof(char) * 2049);
		for(int i = 0; i < 2048;   i++) f->text[i] = ' ';
		for(int i = 0; i < f->len; i++) f->text[i] = tmp[i];
		f->text [2048] = 0;
		f->len = 2048;
		free(tmp);
	}
	
	
	for(int i = 0; i < f->len; i++){
		if((f->text[i] > 0x7f) || (f->text[i] < 0)) f->text[i] = 0xfe;
	}
}


int highlightPos(TextFile* f, int l, int c){
	int line = f->scroll + l;
	if( line > f->dlinect ) return f->len-1;
	if( line <          0 ) return 0;		// this case shouldn't arise, but just in case
	int pos  = f->drawlines[line] + c;
	if( pos >= f->len     ) return f->len-1;
	return pos;
}










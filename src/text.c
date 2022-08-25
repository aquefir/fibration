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
	f-> linect   = 1;
	f->dlinect  = 1;
	int  fill   = 0;
	for(int i   = 0; i < f->len; i++){
		if(f->text[i] == '\n'){
			f-> linect++;
			f->dlinect++;
			fill = 0;
		}
		fill++;
		if(fill >= 78){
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
			f->    lines[f-> linect] = i;
			f-> linect++;
			f->drawlines[f->dlinect] = i;
			f->dlinect++;
			fill = 0;
		}
		fill++;
		if(fill >= 78){
			f->drawlines[f->dlinect] = i;
			f->dlinect++;
			fill = 0;
		}
	}
	return f->linect;
}


void preprocessText(TextFile* f){
	for(int i = 0; i < f->len; i++){
		if((f->text[i] > 0x7f) || (f->text[i] < 0)) f->text[i] = 0xfe;
	}
}


int highlightPos(TextFile* f, int l, int c){
	
	
	return 0;
}










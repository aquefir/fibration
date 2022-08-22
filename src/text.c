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
	f->linect   = 1;
	for(int i   = 0; i < f->len; i++)
		if(f->text[i] == '\n') f->linect++;
	f->lines    = malloc(sizeof(int) * f->linect);
	f->linect   = 1;
	f->lines[0] = 0;
	for(int i   = 0; i < f->len; i++){
		if(f->text[i] == '\n'){
			f->lines[f->linect] = i;
			f->linect++;
		}
	}
	return f->linect;
}


void preprocessText(TextFile* f){
	for(int i = 0; i < f->len; i++){
		if((f->text[i] > 0x7f) || (f->text[i] < 0)) f->text[i] = 0xfe;
	}
}

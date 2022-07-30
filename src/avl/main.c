#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"


static const int FRAGSIZE = 32;

typedef struct{
	char  text[FRAGSIZE];
	int   fill;
	void *next, *last;
}Frag;


typedef struct{
	Frag* head;
	Frag* cursor;
	int   index;
}Editor;



// find
Frag* findFrag(Frag* f, int* ix){
	if(f == NULL){ *ix = 0; return NULL; }
	Frag* h = f;
	int pos = 0;
	while(h != NULL){
		pos += h->fill;
		if(pos >= *ix){
			pos -= h->fill;
			*ix  = pos;
			return h;
		}
		h = h->next;
	}
	*ix = pos;
	return h;
}


// break
Frag* breakFrag(Frag* f, int ix){
	if(f ==     NULL) return NULL;
	if(ix <        0) return f;
	if(ix >= f->fill) return f;
	
	Frag* g   = malloc(sizeof(Frag));
	g->next   = f->next;
	f->next   = g;
	g->last   = f;
	for(int i = ix; i < f->fill; i++)
		g->text[i-ix] = f->text[ix];
	g->fill   = f->fill - ix;
	f->fill  -= ix;
	return f;
}


// split

// concat

// remove

// insert

// fuse

// toText

// toFrag


int main(){
	
}



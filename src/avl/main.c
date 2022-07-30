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
Frag* toFrag(char* text, int len, int pad){
	if(len < 0) return NULL;
	
	int fill = pad? FRAGSIZE/2 : FRAGSIZE;
	Frag*  f = malloc(sizeof(Frag));
	Frag*  h = f;
	*f       = (Frag){.last=NULL, .next=NULL, .fill=0, .linect=0};
	int lnct = 0;
	for(int i = 0; i < len; i++){
		h->text[h->fill] = text[i];
		if((text[i] == '\n') || (text[i] == '\v')) h->linect++;
		h->fill++;
		if(h->fill >= fill){
			Frag* n = malloc(sizeof(Frag));
			*n      = (Frag){.last=h, .next=NULL, .fill=0, .linect=0};
			h->next = n;
			h       = n;
		}
	}
	return f;
}


// printFrag
void printFrag(Frag* f){
	Frag* h = f;
	while(h != NULL){
		char*    text = alloca(sizeof(char) * (FRAGSIZE+1));
		text[h->fill] = 0;
		for(int i = 0; i < h->fill; i++) text[i] = h->text[i];
		printf("%s", text);
	}
}


int main(){
	
}



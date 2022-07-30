#include "string.h"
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



// last
Frag* lastFrag(Frag* f){
	if(f == NULL) return NULL;
	Frag* h = f;
	while(h->next != NULL) h = h->next;
	return h;
}


// head
Frag* headFrag(Frag* f){
	if(f == NULL) return NULL;
	Frag* h = f;
	while(h->last != NULL) h = h->last;
	return h;
}


// find
Frag* findFrag(Frag* f, int* ix){
	if(f == NULL){ *ix = 0; return NULL; }
	if(*ix   < 0){ *ix = 0; return    f; }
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
		g->text[i-ix] = f->text[i];
	g->fill   = f->fill - ix;
	f->fill   = ix;
	return f;
}


// split
Frag* splitFrag(Frag* f, int ix){
	if(ix  <    0) return f;
	if(f  == NULL) return NULL;
	
	int pos = ix;
	Frag* g = findFrag (f,   &pos);
	g       = breakFrag(g, ix-pos);
	Frag* h = g->next;
	g->next = NULL;
	h->last = NULL;
	return h;
}

// concat
Frag* concatFrag(Frag* f, Frag* g){
	if(f == NULL) return g;
	
	Frag* h = lastFrag(f);
	h->next = g;
	g->last = h;
	return f;
}

// copy
Frag* copyFrag(Frag* f){
	return f;
}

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
	*f       = (Frag){.last=NULL, .next=NULL, .fill=0};
	int lnct = 0;
	for(int i = 0; i < len; i++){
		h->text[h->fill] = text[i];
		h->fill++;
		if(h->fill >= fill){
			Frag* n = malloc(sizeof(Frag));
			*n      = (Frag){.last=h, .next=NULL, .fill=0};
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
		h = h->next;
	}
}


// getFragStats
void printFragStats(Frag* f){
	int lnct = 1;
	int  len = 0;
	int nods = 0;
	Frag*  h = f;
	while(h != NULL){
		len += h->fill;
		nods++;
		for(int i = 0; i < h->fill; i++)
			if((h->text[i] == '\n') || (h->text[i] == '\v')) lnct++;
		h = h->next;
	}
	printf("LNCT = %i\n", lnct);
	printf("LEN  = %i\n", len );
	printf("NDCT = %i\n", nods);
}


int main(){
	char* text =
"I asked you a question\n\
but I didn't need you to reply\n\
is it getting heavy\n\
but then I realized\n\
that it's getting heavy\n\
well I thought it was\n\
already as heavy as can be\n\
tell everybody waiting for superman\n\
that they should try to hold on the best they can\n\
he hasn't dropped them\n\
forgot them\n\
or anything\n\
it's just too heavy for superman to lift\n";
	Frag* f = toFrag(text, strlen(text), 1);
	printFrag(f);
	printFragStats(f);
	
	printf("\n\nSPLIT:\n");
	Frag* g = splitFrag(f, 163);
	printFrag(f);
	printf("\n\n");
	printFrag(g);
	printf("\n\nCONCAT:\n");
	
	Frag* h = concatFrag(f, g);
	printFrag(h);
	
}



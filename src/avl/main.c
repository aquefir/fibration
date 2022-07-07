#include "stdint.h"
#include "stdlib.h"
#include "string.h"
#include "stdio.h"

/*
	Goals:
	* good cache locality
	* fast insertion
	* fast deletion
	* fast line/character indexing
	* fast iteration
*/
static const int FRAGSIZE = 32;
typedef struct{
	char text[32];
	void *last, *next;
	int  linect, fill;
}Frag;





void printTextTab(Frag* f){
	Frag* h = f;
	while(h != NULL){
		char text[1025];
		for(int i = 0; i < h->fill; i++) text[i] = h->text[i];
		text[h->fill] = 0;
		printf("%s", text);
		h = h->next;
	}
}

void printTextTabDebug(Frag* f){
	Frag* h = f;
	int   n = 0;
	while(h != NULL){
		char text[1025];
		for(int i = 0; i < h->fill; i++) text[i] = h->text[i];
		text[h->fill] = 0;
		printf("[%i: %i %i] %s\n", n, h->fill, h->linect, text);
		h = h->next;
		n++;
	}
}

Frag* textToTab(char* text, int len, int pad){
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

Frag* optimizeTab(Frag* f){
	Frag* r = f;
	Frag* h = f;
	Frag* l = NULL;
	while(h != NULL){
		if(l != NULL){
			if((l->fill + h->fill) < ((FRAGSIZE * 3)/4)){
				l->linect += h->linect;
				for(int i = 0; i < h->fill; i++){
					l->text[l->fill] = h->text[i];
					l->fill++;
				}
				l->next = h->next;
				if(l->next != NULL) ((Frag*)l->next)->last = l;
				free(h);
				h = l;
			}
		}
		l = h;
		h = h->next;
	}
	return r;
}

Frag* breakFrag(Frag* a, int ix){
	if(ix <        0) return a;
	if(a  ==    NULL) return a;
	if(ix >= a->fill) return a;
	Frag* f = malloc(sizeof(Frag));
	*f      = (Frag){.last=a, .next=a->next, .linect=0, .fill=0};
	a->next = f;
	for(int i = ix; i < a->fill; i++){
		f->text[i-ix] = a->text[i];
		if((a->text[ix] == '\n') || (a->text[ix] == '\v')){
			f->linect++;
			a->linect--;
		}
	}
	f->fill = a->fill-ix;
	a->fill = ix;
	return a;
}


Frag* concatTab(Frag* a, Frag* b){
	if(a == NULL) return b;
	if(b == NULL) return a;
	Frag* f = a;
	while(f->next != NULL) f = f->next;
	f->next = b;
	b->last = f;
	return a;
}

Frag* splitTab(Frag* a, int split){
	if(split < 0) return a;
	int  ix = 0;
	Frag* h = a;
	while((ix < split) && (h != NULL)){
		ix += h->fill;
		if(ix > split){
			breakFrag(h, h->fill-(ix-split));
		}
		h = h->next;
	}
	((Frag*)h->last)->next = NULL;
	h->last = NULL;
	return h;
}

// Copy text
char* copyText(Frag* f, int start, int end){
	if(start >= end) return NULL;
	if(start <    0) return NULL;
	int  size = end-start;
	char* ret = malloc(sizeof(char) * size);
	int  fill = 0;
	int index = 0;
	Frag*   h = f;
	while(h  != NULL){
		index += h->fill;
		if(index >= start){
			if((index - h->fill) < start){
				index -= h->fill;
				for(int i = start-index; i < h->fill; i++){
					ret[fill] = h->text[i];
					fill++;
				}
				index += h->fill;
			}else{
				for(int i = 0; i < h->fill; i++){
					ret[fill] = h->text[i];
					fill++;
					if(fill >= size){
						ret[fill] = 0;
						return ret;
					}
				}
			}
		}
		h = h->next;
	}
	ret[fill] = 0;
	return ret;
}

// Get linepos
int getLinePos(Frag* f, int line){
	if(line <  0) return -1;
	if(line == 0) return 0;
	int lix = 0;
	int lct = 0;
	Frag* h = f;
	while(h != NULL){
		lix += h->fill;
		lct += h->linect;
		if(lct >= line){
			lct -= h->linect;
			lix -= h->fill;
			for(int i = 0; i < h->fill; i++){
				if((h->text[i] == '\n') || (h->text[i] == '\v')){
					lct++;
					if(lct == line) return lix + i + 1;
				}
			}
		}
		h    = h->next;
	}
	return -1;
}

// Remove frags
void removeRange(Frag* a, int start, int end){
	// split on start
	// split on end-start
	// free middle
	// concat
}

// Insert frags
void insertRange(Frag* a, Frag* b, int pos){
	// split a on pos =: x, y
	// concat x := x + b
	// concat x y
}

// Cut

// Copy

// Paste

// Insert char

// Backspace





int main(){
	char* text =
"she's up against the register\n\
with her apron and her spatula\n\
yesterday's deliveries\n\
tickets for the bachelors\n\
she's a moving violation\n\
from her conk down to her shoes\n\
well it's just an invitation to the blues\n";
	Frag* f = textToTab(text, strlen(text), 1);
	printTextTabDebug(f);
	/*
	Frag* g = splitTab(f, 61);
	
	printf("=========F========\n");
	printTextTabDebug(f);
	printf("=========G========\n");
	printTextTabDebug(g);*/
	
	int lastLine = 0;
	for(int i = 0; i < 10; i++){
		int   pos = getLinePos(f, i+1);
		char* str = copyText(f, lastLine, pos);
		printf("%i: %i | %s\n", i, pos, str);
		free(str);
		lastLine  = pos;
	}

}

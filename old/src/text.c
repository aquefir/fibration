#include "stdlib.h"
#include "stdint.h"
#include "stdio.h"
#include "assert.h"

#include "text.h"
#include "util.h"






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

// free
void freeFrag(Frag* f){
	Frag* h = f;
	while(h != NULL){
		Frag* x = h;
		h = h->next;
		free(x);
	}
}

// get length
int sizeFrag(Frag* f){
	int len  = 0;
	Frag* h  = f;
	while(h != NULL){
		len += h->fill;
		h    = h->next;
	}
	return len;
}


// get line count
int linectFrag(Frag* f){
	int  ls  = 1;
	Frag* h  = f;
	while(h != NULL){
		for(int i = 0; i < h->fill; i++)
			ls += (h->text[i] == '\n') || (h->text[i] == '\v');
		h    = h->next;
	}
	return ls;
}


// get next line
FragIndex getNextLine(FragIndex f){
	int  ix  = f.ix;
	Frag* h  = f.f;
	while(h != NULL){
		for(int i = ix; i < h->fill; i++){
			if((h->text[i] == '\n') || (h->text[i] == '\v'))
				return (FragIndex){h, i+1};
		}
		ix = 0;
		h  = h->next;
	}
	return (FragIndex){NULL, -1};
}


// get next line index
int getNextLineIx(FragIndex f){
	int pos  = 0;
	int  ix  = f.ix;
	Frag* h  = f.f;
	while(h != NULL){
		for(int i = ix; i < h->fill; i++){
			if((h->text[i] == '\n') || (h->text[i] == '\v'))
				return pos + i + 1;
		}
		ix   = 0;
		pos += h->fill;
		h    = h->next;
	}
	return -1;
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
	if(f == NULL) return NULL;
	Frag* ret = malloc(sizeof(Frag));
	*ret = *f;
	ret->last = NULL;
	ret->next = NULL;
	
	Frag* rh  = ret;
	Frag* fh  = f;
	while(fh->next != NULL){
		Frag* next  = malloc(sizeof(Frag));
		*next       = *(Frag*)fh->next;
		rh->next    = next;
		next->last  = rh;
		next->next  = NULL;
		
		fh = fh->next;
		rh = rh->next;
	}
	return ret;
}

// remove
Frag* removeFrag(Frag* f, int start, int end){
	if(f == NULL) return NULL;
	Frag* g = splitFrag(f, start);
	Frag* h = splitFrag(g, end-start);
	freeFrag(g);
	return concatFrag(f, h);
}

// insert
Frag* insertFrag(Frag* f, Frag* g, int ix){
	if(f == NULL) return g;
	Frag* h = splitFrag (f, ix);
	return concatFrag(f, concatFrag(g, h));
}

// toText
int toText(Frag* f, char** text){
	int len  = 0;
	Frag* h  = f;
	while(h != NULL){
		len += h->fill;
		h    = h->next;
	}
	*text    = malloc(sizeof(char) * (len+1));
	int  ix  = 0;
	h        = f;
	while(h != NULL){
		for(int i = 0; i < h->fill; i++) (*text)[ix+i] = h->text[i];
		ix  += h->fill;
		h    = h->next;
	}
	(*text)[len] = 0;
	return  len;
}

// sliceToText
int sliceToText(Frag* f, char** text, int start, int end){
	assert(end > start);
	int  len = end-start;
	
	char* tx = malloc(sizeof(char) * (len+1));
	
	int fill = 0;
	int ix   = start;
	Frag* h  = f;
	h        = findFrag(h, &ix);
	for(int i = start-ix; (i < h->fill) && (fill < end); i++){
		tx[fill] = h->text[i];
		fill++;
	}
	while(fill < end){
		h = h->next;
		if(h == NULL){
			fill = end;
		}else{
			for(int i = 0; (i < h->fill) && (fill < end); i++){
				tx[fill] = h->text[i];
				fill++;
			}
		}
	}
	
	tx[len] = 0;
	*text = tx;
	return len;
}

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











WordTable initWordTable(int size, int bufferSize){
	WordTable ret;
	ret.text 	 = malloc(sizeof(char    ) * bufferSize);
	ret.hashes	 = malloc(sizeof(uint64_t) *       size);
	ret.words    = malloc(sizeof(int     ) *       size);
	
	for(int i = 0; i < size; i++) ret.hashes[i] = 0;
	
	ret.textFill = 0;
	ret.textSize = bufferSize;
	ret.fill     = 0;
	ret.tabSize  = size;
	
	return ret;
}


int getWordLen(char* word){
	int i = 0;
	while(word[i]){
		if(word[i] <= ' ') return i;
		i++;
	}
	return i;
}


int lookupWord(WordTable* tab, char* word){
	int    len = getWordLen (word);
	uint64_t h = hashStrSize(word, len);
	
	int ix = h % tab->tabSize;
	for(int i = 0; i < tab->tabSize; i++){
		if(tab->hashes[ix] == h){
			return ix;
		}
		ix = (ix+1 >= tab->tabSize)? 0 : ix+1;
	}
	return len;
}

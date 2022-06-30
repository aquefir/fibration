#include "stdlib.h"
#include "stdint.h"

#include "text.h"
#include "util.h"








int fragLines(Frag* f){
	int ct = 0;
	for(int i = 0; i < f->fill; i++) ct += ((f->text[i] == '\n') || (f->text[i] == '\v'));
	return ct;
}


Rope* textToRope(char* text, int len){
	uint64_t l = len;
	int  depth = 64-__builtin_clzl(l);
	l		   = (len / FRAGSIZE) + ((len % FRAGSIZE) != 0);
	l          = (l + 1) & ~1l;	// Make even
	void**  ps = malloc(sizeof(void*) * l);
	Frag**  fs = (Frag**)ps;
	int     ix = 0;
	for(int i  = 0; i < l; i++){
		fs[i]  = malloc(sizeof(Frag ) * l);
		if(ix + FRAGSIZE <= len){
			for(int j = 0; j < FRAGSIZE; j++) fs[i]->text[j] = text[ix+j];
			ix    += FRAGSIZE;
			fs[i]->fill = FRAGSIZE;
		}else if(ix <= len){
			for(int j = 0; j < len-ix; j++) fs[i]->text[j] = text[ix+j];
			fs[i]->fill = len-ix;
			ix    += FRAGSIZE;
		}else{
			fs[i]->fill = 0;
		}
	}
	
	Rope* ret = NULL;
	if(l == 1){
		ret = malloc(sizeof(Rope));
		ret->l      = fs[0];
		ret->r      = NULL;
		ret->ls     = fs[0]->fill;
		ret->rs     = 0;
		ret->ll     = fragLines(fs[0]);
		ret->rl     = 0;
		ret->level  = 1;
		ret->fragct = 0;
		free(fs);
		return ret;
	}
	
	/*
		The way in which this data structure is constructed is not very cache
		friendly. It probably doesn't matter *too much*, but it would be nice
		to fix that at some point. Would involve some more complex stack ops.
	*/
	int fill=l, refill=0;
	Rope**  rs = (Rope**)ps;
	for(int i  = 0; i < fill; i+=2){
		Rope*    r = malloc(sizeof(Rope));
		r->l       = fs[i  ];
		r->ls      = fs[i  ]->fill;
		r->ll      = fragLines(fs[i  ]);
		if(i+1 < fill){
			r->r      = fs[i+1];
			r->rs     = fs[i+1]->fill;
			r->rl     = fragLines(fs[i+1]);
			r->fragct = 2;
		}else{
			r->r      = NULL;
			r->rs     = 0;
			r->rl     = 0;
			r->fragct = 1;
		}
		r->level   = 1;
		rs[refill] = r;
		refill++;
	}
	
	if(l == 2){
		ret = rs[0];
		free(fs);
		return ret;
	}
	
	fill   = refill;
	refill = 0;
	while(fill > 1){
		for(int i = 0; i < fill; i+=2){
			Rope*    r = malloc(sizeof(Rope));
			r->l       = rs[i  ];
			r->ls      = rs[i  ]->ls + rs[i  ]->rs;
			r->ll      = rs[i  ]->ll + rs[i  ]->rl;
			r->fragct  = rs[i  ]->fragct;
			if(i+1 < fill){
				r->r     = rs[i+1];
				r->rs    = rs[i+1]->ls + rs[i+1]->rs;
				r->rl    = rs[i+1]->ll + rs[i+1]->rl;
				r->level = (rs[i]->level > rs[i+1]->level)? rs[i]->level+1 : rs[i+1]->level+1;
				r->fragct= r->fragct + rs[i+1]->fragct;
			}else{
				r->r     = NULL;
				r->rs    = 0;
				r->rl    = 0;
				r->level = rs[i]->level+1;
			}
			rs[refill] = r;
			refill++;
		}
		
		fill   = refill;
		refill = 0;
	}
	
	ret = rs[0];
	free(ps);
	return ret;
}


void printRope(Rope* rp){
	if(rp == NULL) return;
	if(rp->level == 1){
		char* text = alloca(sizeof(char) * (FRAGSIZE+1));
		Frag* l = rp->l;
		Frag* r = rp->r;
		for(int i = 0; i < l->fill; i++) text[i] = l->text[i];
		text[l->fill] = 0;
		printf("%s", text);
		for(int i = 0; i < r->fill; i++) text[i] = r->text[i];
		text[r->fill] = 0;
		printf("%s", text);
	}else{
		Rope *l, *r;
		l = rp->l;
		r = rp->r;
		printRope(l);
		printRope(r);
	}
}


int ropeLineCount(Rope* r){
	return r->ll + r->rl;
}



int ropeGetSize(Rope* r){
	return r->ls + r->rs;
}


Rope* rebalanceRope(Rope* r){
	return r;
}


int ropeGotoLine(Rope* r, int l){
	// Recursively search for line #l
	int    pre = 0;
	Rope* head = r;
	int   cont = 1;
	while(cont){
		/*
			narrow in on range following ll and rl toward line #l
		*/
	}
	
	return 0;
}


Rope* ropeCopyLine(Rope* r, int l){
	// Find line #l, copy its contents into a new rope
	
	int    pre = 0;
	int   post = 0;
	Rope* head = r;
	char* line = NULL;
	/*
		Narrow in on range
		Calculate line size
		Copy line to buffer
		Return textToRope(buffer)
		Free buffer
	*/
	return NULL;
}


void  ropeCutRange(Rope* r, int start, int end){
	// Remove rope contents between start and end
	/*
		Estimate amount of tree to be removed
		Narrow in on range
		Prune tree
		Rebalance tree
	*/
}


Rope* ropeCopyRange(Rope* r, int start, int end){
	// Create a new rope with the contents between start and end
	/*
		Basically like ropeCopyLine, but using ls and rs instead of ll and rl
	*/
	return NULL;
}


void  ropePasteRange(Rope* r, Rope* p, int ix){
	// Insert rope p into rope r at index ix
	/*
		Estimate new side of tree
		Narrow in on location
		Insert into tree
		Rebalance tree
	*/
}


void  ropeAddChar(Rope* r, int ix, char c){
	// Insert char c into rope r at index ix
	/*
		Narrow in on index
		Insert char into fragment
		Create new fragment and rebalance tree if necessary
	*/
}


void  freeRope(Rope* r){
	if(r == NULL) return;
	if(r->level == 1){
		free(r->l);
		free(r->r);
	}else{
		freeRope(r->l);
		freeRope(r->r);
		free(r->l);
		free(r->r);
	}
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

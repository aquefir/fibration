#include "stdlib.h"
#include "stdint.h"
#include "stdio.h"

#include "text.h"
#include "util.h"






void ropeIterMake(RopeIterator* iter){
	iter->path  = 0;
	iter->depth = 0;
	iter->index = 0;
	iter->line  = 0;
}


int ropeIterFind(Rope* rp, RopeIterator* iter, int ix){
	iter->  path = 0;
	iter-> depth = 0;
	iter-> index = 0;
	iter->  line = 0;
	iter->stk[0] = rp;
	
	Rope*   head = rp;
	if(ix >= ropeGetSize(rp)) return  0;
	if(ix <                0) return  0;
	while(head->level > 1){
		if(iter->depth >= 31) return 0;		// path longer than expected, tree needs to be rebalanced
	
		if(ix <= head->ls + iter->index){
			head                   = head->l;
			iter->depth           += 1;
			iter->stk[iter->depth] = head;
			iter->path             = (iter->path << 1);
		}else{
			iter->line            += head->ll;
			iter->index           += head->ls;
			head                   = head->r;
			iter->depth           += 1;
			iter->stk[iter->depth] = head;
			iter->path             = (iter->path << 1) | 1;
		}
	}
	if(ix <= head->ls + iter->index){
		iter->depth++;
		iter->path = (iter->path << 1);
	}else{
		iter->index += head->ls;
		iter->line  += head->ll;
		iter->depth++;
		iter->path   = (iter->path << 1) | 1;
	}
	return 1;
}


Frag* getIterFrag(RopeIterator* iter){
	if(iter->depth <= 0) return NULL;
	if(iter->path & 1){
		return iter->stk[iter->depth-1]->r;
	}else{
		return iter->stk[iter->depth-1]->l;
	}
}


int ropeIterNext(Rope* rp, RopeIterator* iter){
	// This isn't a perfectly ideal approach, but it's good enough for now.
	Frag* f;
	if(iter->path & 1){
		f = iter->stk[iter->depth-1]->r;
	}else{
		f = iter->stk[iter->depth-1]->l;
	}
	
	int ix = iter->index + f->fill + 1;
	return ropeIterFind(rp, iter, ix);
}




int fragLines(Frag* f){
	int ct = 0;
	for(int i = 0; i < f->fill; i++) ct += ((f->text[i] == '\n') || (f->text[i] == '\v'));
	return ct;
}


Rope* textToRope(char* text, int len, int pad){
	uint64_t l = len;
	int  depth = 64-__builtin_clzl(l);
	l		   = (len / FRAGSIZE) + ((len % FRAGSIZE) != 0);
	l          = (l + 1) & ~1l;	// Make even
	if(pad) l *= 2;
	void**  ps = malloc(sizeof(void*) * l);
	Frag**  fs = (Frag**)ps;
	int     ix = 0;
	
	int   size = pad? FRAGSIZE/2 : FRAGSIZE;
	for(int i  = 0; i < l; i++){
		fs[i]  = malloc(sizeof(Frag ) * l);
		if(ix + size <= len){
			for(int j = 0; j < size; j++) fs[i]->text[j] = text[ix+j];
			ix    += size;
			fs[i]->fill = size;
		}else if(ix <= len){
			for(int j = 0; j < len-ix; j++) fs[i]->text[j] = text[ix+j];
			fs[i]->fill = len-ix;
			ix    += size;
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


void printFrag(Frag* f){
	char* text = alloca(sizeof(char) * (FRAGSIZE+1));
	for(int i = 0; i < f->fill; i++) text[i] = f->text[i];
	text[f->fill] = 0;
	printf("%s", text);
}


void printRope(Rope* rp){
	if(rp == NULL) return;
	if(rp->level == 1){
		Frag* l = rp->l;
		Frag* r = rp->r;
		printFrag(l);
		printFrag(r);
	}else{
		Rope *l, *r;
		l = rp->l;
		r = rp->r;
		printRope(l);
		printRope(r);
	}
}


int ropeLineCount(Rope* r){
	return r->ll + r->rl + 1;
}



int ropeGetSize(Rope* r){
	return r->ls + r->rs;
}


Rope* rebalanceRope(Rope* r){
	return r;
}


void printRopeNode(Rope* r, int pad){
	leftpad(pad);
	if(r == NULL){
		printf("<NIL>\n");
	}else if(r->level == 1){
		Frag* fl = r->l;
		Frag* fr = r->r;
		printf("<%i || %i, %i | %i, %i>\n", r->level, r->ll, r->rl, r->ls, r->rs);
		leftpad(pad+1); printFrag(fl); printf("\n");
		leftpad(pad+1); printFrag(fr); printf("\n");
	}else{
		printf("<%i || %i, %i | %i, %i>\n", r->level, r->ll, r->rl, r->ls, r->rs);
		printRopeNode(r->l, pad+1);
		printRopeNode(r->r, pad+1);
	}
}


int ropeLineIndex(Rope* r, int l){
	// Recursively search for line #l
	int   line = 0;
	int  index = 0;
	Rope* head = r;
	if(l ==                0) return  0;
	if(l >= ropeLineCount(r)) return -1;
	if(l <                 0) return -1;
	while(head->level > 1){
		if(l <= head->ll+line){
			head   = head->l;
		}else{
			line  += head->ll;
			index += head->ls;
			head   = head->r;
		}
	}

	Frag* fl = head->l;
	Frag* fr = head->r;
	if(l <= head->ll+line){
		for(int i = 0; i < fl->fill; i++){
			if((fl->text[i] == '\n') || (fl->text[i] == '\v')){
				line++;
				if(line == l) return index + i + 1;
			}
		}
	}else{
		index += head->ls;
		line  += head->ll;
		for(int i = 0; i < fl->fill; i++){
			if((fr->text[i] == '\n') || (fr->text[i] == '\v')){
				line++;
				if(line == l) return index + i + 1;
			}
		}
	}

	return index;
}


char* ropeFlatRange(Rope* r, int start, int end){
	if(start <             0 ) return NULL;
	if(end   > ropeGetSize(r)) return NULL;
	if(start >=           end) return NULL;
	
	
	RopeIterator iter; ropeIterMake(&iter);
	if(!ropeIterFind(r, &iter, start)) return NULL;
	char* ret = malloc(sizeof(char) * (end-start));
	int    ix = 0;
	int  size = end - start;
	int  skip = start - iter.index;
	Frag*   f = getIterFrag(&iter);
	for(int i = skip; i < f->fill; i++){ ret[ix] = f->text[i]; ix++; }
	while(ix < size){
		if(!ropeIterNext(r, &iter)){ free(ret); return NULL; }
		Frag* f = getIterFrag(&iter);
		for(int i = 0; (i < f->fill) && (ix < size); i++){
			ret[ix] = f->text[i];
			ix++;
		}
	}
	
	return ret;
}


int ropeCopyLine(Rope* r, int l, char** text){
	int ls  = ropeLineCount(r);
	int l0  = ropeLineIndex(r, l);
	int l1  = (l+1 >= ls)? ropeGetSize(r) : ropeLineIndex(r, l+1);
	int len = l1 - l0;
	*text   = ropeFlatRange(r, l0, l1);
	return len;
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
	char* txt = ropeFlatRange(r, start, end);
	if(txt == NULL) return NULL;
	
	Rope* ret = textToRope(txt, end-start, 1);
	free(txt);
	return ret;
}


void  ropePasteRange(Rope* r, Rope* p, int ix){
	// Insert rope p into rope r at index ix
	/*
		Split tree at ix -> A, B
		Concat A, P -> C
		Concat C, B -> R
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
	RopeIterator iter;
	if(!ropeIterFind(r, &iter, ix)) return;	// Fix this later
	Frag* f = getIterFrag(&iter);
	int offset = ix - iter.index;
	if(f->fill+1 >= FRAGSIZE){
		// This might get a little tricky
	}
	
	for(int i = f->fill; i > offset; i--)
		f->text[i] = f->text[i-1];
	f->text[offset] = c;
	f->fill++;
	
	int     level = 1;
	uint32_t path = iter.path >> 1;
	for(int i = iter.depth-1; i >= 0; i--){
		// r->stk[i].ls / .rs should be updated
		if(path & 1){
			iter.stk[i]->rs++;
		}else{
			iter.stk[i]->ls++;
		}
		path >>= 1;
		iter.stk[i]->level = (iter.stk[i]->level > level)? iter.stk[i]->level : level;
		level++;
	}
	
	// TODO: split fragment and rebalance if overflow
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

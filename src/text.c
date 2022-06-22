#include "stdlib.h"
#include "stdint.h"

#include "text.h"
#include "util.h"




Document makeDocument(int size){
	Document ret;
	ret.lines  = malloc(sizeof(Line) * size);
	ret.size   = size;
	ret.fill   = 0;
	return ret;
}


Editor makeEditor(Document doc){
	Editor ret;
	ret.doc    = doc;
	ret.scroll = 0;
	return ret;
}

void drawEditor(TextBuilder* bd, TextBox* b, Editor* e){
	int  line = e->scroll;
	for(int i = 0; i < b->h; i++){
		if(line < e->doc.fill){
			printTextSize(bd, b, e->doc.lines[line].text, e->doc.lines[line].len, 1, 1);
			line++;
		}else{
			break;
		}
	}
}


void growDocument(Document* doc, int size){
	if(size > doc->size){
		Line*   ls = doc->lines;
		doc->lines = malloc(sizeof(Line) * size);
		for(int  i = 0; i < doc->fill; i++) ls[i] = doc->lines[i];
		doc->size  = size;
		free(ls);
	}
}


void textToDocument(Document* doc, char* text, int len){
	int  line = 0;
	for(int i = 0; i < len; i++){
		if(text[i] == '\n'){
			line++;
		}
	}
	growDocument(doc, line * 2);
	for(int i = 0; i < line; i++){
		doc->lines[i].text = "x";
		doc->lines[i].len  = 1;
	}
	doc->fill = line;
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

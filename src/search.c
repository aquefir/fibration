#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "search.h"
#include "struct.h"



int textCmp(char* as, int alen, char* bs, int blen){
	if(alen < blen) return -1;
	int    bi = 0;
	int    ai = 0;
	for(int i = 0; i < alen; i++){
		if(as[i] == bs[bi]){
			ai = (bi == 0)? i : ai;
			bi++;
		}else{
			bi =  0;
		}
		if((bi == 0) && (i+blen > alen)) return -1;
		if( bi == blen) return ai;
	}
	return -1;
}


void resetFilter(FibreTable* ftab){
	ftab->note.ftct = ftab->note.anct;
	for(int i  = 0; i < ftab->note.anct; i++) ftab->note.filter[i] = i;
}


void filterAnnotMatch(FibreTable* ftab){
	ftab->note.ftct = 0;
	
	char textbar[512];
	int  blen = dumpEntry(&ftab->note.textbar, textbar, 0);
	
	for(int i  = 0; i < ftab->note.anct; i++){
		if(ftab->note.annots[i].entry.len >= blen){
			// TODO: add text comparison
			char text[8192];
			int  tlen = dumpEntry(&ftab->note.annots[i].entry, text, 0);
			if(textCmp(text, tlen, textbar, blen) >= 0){
				ftab->note.filter[ftab->note.ftct] = i;
				ftab->note.ftct++;
			}
		}
	}
}


int tagChar(char c){
	return ((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z')) || (c == '-');
}


void filterAnnotTag(FibreTable* ftab){
	
}




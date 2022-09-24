#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "search.h"
#include "struct.h"


void resetFilter(FibreTable* ftab){
	ftab->note.ftct = ftab->note.anct;
	for(int i  = 0; i < ftab->note.anct; i++) ftab->note.filter[i] = i;
}


void filterAnnotMatch(FibreTable* ftab){
	ftab->note.ftct = 0;
	for(int i  = 0; i < ftab->note.anct; i++){
		if(ftab->note.annots[i].entry.len >= ftab->note.textbar.len){
			// TODO: add text comparison
		
			ftab->note.filter[ftab->note.ftct] = i;
			ftab->note.ftct++;
		}
	}
}


int tagChar(char c){
	return ((c >= 'a') && (c <= 'z')) || ((c >= 'A') && (c <= 'Z')) || (c == '-');
}


void filterAnnotTag(FibreTable* ftab){
	
}




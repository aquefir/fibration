#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "struct.h"
#include "analysis.h"



int nextLine(TextFile f, int ix){
	if(ix < 0) return 0;
	for(int i = ix; i < f.len; i++){
		if((f.text[ix] == '\n') || (f.text[ix] == '\v')){
			return i;
		}
	}
	return f.len;
}

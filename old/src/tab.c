#include "gui.h"



void printTabs(TextBuilder* bd, TextBox* b, Tab* tabs, int tabct){
	int i;

	resetLineColor  (bd, b, 0x3f3f3f, 0xffffff,  1, -1, -1);
	bd->line = 1;
	printButton     (bd, b, "[+]"       , 0, 0, 1);
	bd->column++;
	
	/* tabs are 15 characters long including the gap between tabs*/
	for(i = 0; i < tabct; i++){
		if(bd->column + 15 >= b->w){
			printButton(bd, b, "...", 0, 0, 4);
			i = tabct;
		}else{
			int j;
			int end = 0;
			char name[11];
			name[0] = ' ';
			for(j = 0; j < 8; j++){
				end = tabs[i].tabname[j] == 0;
				name[j+1] = end? ' ' : tabs[i].tabname[j];
			}
			name[9] = ']';
			name[10] = 0;
			
			printButton     (bd, b, "["         , 0, 0, 2);
			setTextColor    (bd,     0x7f0000, 0x7f7f7f);
			printButton     (bd, b, "x"         , 0, 0, 3);
			setTextColor    (bd,     0        , 0xffffff);
			
			switch(tabs[i].kind){
				case TAB_VOID : printButton(bd, b, " _"   , 0, 0, 2); break;
				case TAB_EDIT : printButton(bd, b, " \x14", 0, 0, 2); break;
				case TAB_READ : printButton(bd, b, " Q"   , 0, 0, 2); break;
			}
			
			
			printButton     (bd, b, name, 0, 0, 2);
			bd->column++;
		}	
	}
}

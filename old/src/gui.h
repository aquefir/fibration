#ifndef __GUI_HEADER__
#define __GUI_HEADER__

#include "stdint.h"
#include "string.h"
#include "stdio.h"
#include "assert.h"

#include "textbox.h"



typedef enum{
	TAB_VOID,
	TAB_EDIT,
	TAB_READ
}TabKind;

typedef struct{
	char    tabname[9];
	TabKind kind;
}Tab;

void printTabs(TextBuilder*, TextBox*, Tab*, int);



#endif

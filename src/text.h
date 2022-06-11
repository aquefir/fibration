#ifndef __TEXT_HEADER__
#define __TEXT_HEADER__




typedef struct{
	char*	text;
	int		len, cap;
}Line;

typedef struct{
	Line	lines[64];
	int		fill;
	void	*last, *next;
}LineGroup;

/*
	makeLines()
	display()
	insert()
	remove()
	cut()
	copy()
	paste()
 */






#endif

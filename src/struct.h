#ifndef __STRUCT_HEADER__
#define __STRUCT_HEADER__


#include "stdint.h"

#include "textbox.h"

#include "SDL2/SDL.h"


// gap buffer for text entry
typedef struct{
	char*		text;
	uint16_t	len, linect, cursor;
	uint16_t	line, column, moving;
	uint64_t	activemarker;
	uint16_t	sizelimit, linelimit, colmlimit;
}Entry;


typedef struct{
	int		fileId;
	int		line;
}Bookmark;

typedef struct{
	Bookmark*	bs;
	int			size, fill;
}BookmarkTable;



// Highlight
typedef struct{
	int		start, end;
	uint8_t	color;
}Highlight;

typedef struct{
	Highlight*	hs;
	int			size, fill;
}HighlightTable;



// Read-only text
typedef struct{
	char			title[64];
	char*			text;
	int*			lines;
	int*			drawlines;
	
	BookmarkTable	btab;
	HighlightTable	htab;
	
	int64_t			 len,  linect;
	int64_t			dlen, dlinect;
	int64_t 		scroll;
}TextFile;

// Annotations are based on a gap buffer. 
// Linect is limited to 32. Size is limited to 2048.
typedef struct{
	Entry		entry;
	// other stuff in here later - tags, sequences, links, etc.
}Annotation;



typedef enum{
	HMM_ANOT_DENS,
	HMM_WORD_DENS,
	HMM_WORD_LNGT,
	HMM_ENTROP_TX,
	HMM_SIM_SAMPL,
	HMM_MTX_SAMPL,
	HMM_LSH_CATEG
}HeatmapMode;

typedef struct{
	uint32_t*	map;
	int			zoom, zx, zy;
	int			file;
	HeatmapMode mode;
	HeatmapMode view;
	uint64_t	drawmode;
	
	Entry		textbar;
	int			hilbert;
}Heatmap;

typedef enum{
	NM_NIL,
	NM_TAG_MATCH,
	NM_TXT_MATCH,
	NM_TXT_SIMIL,
	
	NM_TAG_INSRT,
	NM_SEQ_INSRT,
	NM_LNK_INSRT
}NoteMode;

typedef struct{
	Annotation*		annots;
	int				anct, andem, ancap;
	int				select, scroll;
	int				anotPos[64];
	
	int*			filter;
	int				ftct;
	
	Entry			textbar;
	NoteMode		noteMode;
}Notes;

typedef struct{
	// empty for now
}TimelineTab;

typedef struct{
	int			fspos;
	int			scroll;
}FileTab;


typedef enum{
	DGM_NIL,
	DGM_TEXT_SCROLL,
	DGM_NOTE_SCROLL,
	DGM_FILE_SCROLL,
	DGM_TEXT_HILITE
}Dragmode;

typedef enum{
	ETM_NIL,
	ETM_ANOT,
	ETM_FILE,
	ETM_NBAR,
	ETM_HBAR
}EntryMode;


typedef struct{
	// Data structures
	TextFile*		files;
	int				flct, flcap;
	int				hict, hicap;
	
	// Interface
	int				viewFile;
	int				viewAnnotation;
	int				mx, my;
	int				mode;
	int				shift, ctrl, alt;
	Dragmode		dragmode;
	
	// Tabs
	Heatmap			hmap;
	Notes			note;
	TimelineTab		timl;
	FileTab			ftab;
	
	// Entry
	EntryMode		entrymode;
	uint64_t		activemarker;
	int				bookmarkSaturation;
	
	uint64_t		drawmode;
	int				cont;
	int				timer;
}FibreTable;



FibreTable	makeFibreTable		(int);
void		growFibreTable		(FibreTable*, int);
int			loadFibreTabFiles	(FibreTable*, char**, int);
void		drawFibration		(Gfx*, FibreTable*);
void		updateFibration		(Gfx*, FibreTable*);
void		updateEntry			(SDL_Event, FibreTable*);


int			dumpEntry			(Entry*, char*, int);


void		drawNotesTab		(Gfx*, FibreTable*);
void		drawHeatmapTab		(Gfx*, FibreTable*);
void		drawTimelineTab		(Gfx*, FibreTable*);
void		drawFilemapTab		(Gfx*, FibreTable*);
void		drawHighlightFile	(Gfx*, TextFile*, Highlight*, int, Bookmark*, int);

void		updateNotesTab		(FibreTable*, SDL_Event);
void		updateHeatmapTab	(FibreTable*, SDL_Event);
void		updateTimelineTab	(FibreTable*, SDL_Event);
void		updateFilemapTab	(FibreTable*, SDL_Event);


#endif

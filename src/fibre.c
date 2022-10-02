#include "stdint.h"
#include "stdlib.h"
#include "stdio.h"

#include "util.h"
#include "struct.h"
#include "textbox.h"
#include "analysis.h"
#include "search.h"




BookmarkTable makeBookTab(int size){
	BookmarkTable ret;
	ret.bs	 = malloc(sizeof(Bookmark) * size);
	ret.size = size;
	ret.fill = 0;
	return ret;
}

int newBookmark(BookmarkTable* btab){
	if(btab->fill+5 > btab->size){
		printf("BTAB %i %i\n", btab->fill, btab->size);
		Bookmark* tmp = btab->bs;
		btab->bs      = malloc(sizeof(Bookmark) * btab->size * 2);
		for(int i = 0; i < btab->fill; i++) btab->bs[i] = tmp[i];
		free(tmp);
		btab->size   *= 2;
	}
	btab->fill++;
	return btab->fill-1;
}


HighlightTable makeHlitTab(int size){
	HighlightTable ret;
	ret.hs	 = malloc(sizeof(Highlight) * size);
	ret.size = size;
	ret.fill = 0;
	return ret;
}

int newHighlight(HighlightTable* htab){
	if(htab->fill+5 > htab->size){
		Highlight* tmp = htab->hs;
		htab->hs       = malloc(sizeof(Highlight) * htab->size * 2);
		for(int i = 0; i < htab->fill; i++) htab->hs[i] = tmp[i];
		free(tmp);
		htab->size   *= 2;
	}
	htab->fill++;
	return htab->fill-1;
}



FibreTable makeFibreTable(int filect){
	FibreTable ret;
	// Data structures
	ret.files			= malloc(sizeof(TextFile	) * filect);
	
	ret.flct = 0;	ret.flcap = filect;
	ret.hict = 0;	ret.hicap = filect * 1024;
	
	// Interface
	ret.viewFile		=  0;
	ret.viewAnnotation	=  0;
	ret.mode = 0;
	ret.alt  = 0;
	ret.ctrl = 0;
	ret.shift= 0;
	ret.cont = 1;
	ret.dragmode = DGM_NIL;
	ret.drawmode = 0;
	
	// Tabs
	ret.hmap     = (Heatmap){
		.map     = malloc(sizeof(uint32_t) * 256 * 256),
		.zoom    = 1,
		.zx      = 0,
		.zy      = 0,
		.file    = -1,
		.mode    = HMM_WORD_DENS,
		.view    = HMM_WORD_DENS,
		
		.hilbert = 1,
		.textbar = (Entry){.text=malloc(sizeof(char)*256), 0, 0, 0, 0, 0, 0, 0, 256, 1, 68},
		.drawmode= 0
	};
	
	ret.note	 = (Notes){
		.annots	 = malloc(sizeof(Annotation) * filect * 1024),
		.filter  = malloc(sizeof(int       ) * filect * 1024),
		.ftct    = 0,
		.anct	 = 0,
		.andem	 = 0,
		.ancap	 = filect * 1024,
		.scroll	 = 0,
		.select  = -1,
		.textbar = (Entry){.text=malloc(sizeof(char)*256), 0, 0, 0, 0, 0, 0, 0, 256, 1, 68},
		.noteMode = NM_NIL
	};
	
	ret.ftab     = (FileTab){
		.scroll  = 0
	};
	
	
	ret.entrymode = ETM_NIL;
	ret.bookmarkSaturation = 0;
	ret.mx        = 0;
	ret.my        = 0;
	
	
	return ret;
}


void growFibreTable(FibreTable* tab, int fl){
	if(fl > tab->flcap){
		TextFile* tmp = tab->files;
		tab->files    = malloc(sizeof(TextFile	) * fl);
		for(int i = 0; i < tab->flct; i++) tab->files[i] = tmp[i];
		free(tmp);
		tab->flcap = fl;
	}
}


int loadFibreTabFiles(FibreTable* tab, char** filepaths, int filect){
	growFibreTable(tab, filect+1);
	
	int loaded = 0;
	for(int i = 0; i < filect; i++){
		if(loadFile(filepaths[i], &tab->files[i].text, &tab->files[i].len)){
			tab->files[i].scroll = 0;
			strcpy(tab->files[i].title, filepaths[i]);
			getLineTable  (&tab->files[i]);
			preprocessText(&tab->files[i]);
			
			loaded++;
		}else{
			printf("File %s could not be loaded\n", filepaths[i]);
		}
	}
	
	{
		int i = filect;
		char* text = "<home page for Fibration>";
		tab->files[i].text = malloc(sizeof(char) * 2048);
		tab->files[i].len  = strlen(text);
		strcpy(tab->files[i].text, text);
		
		tab->files[i].scroll = 0;
		strcpy(tab->files[i].title, "Project home page");
		getLineTable  (&tab->files[i]);
		preprocessText(&tab->files[i]);
		loaded++;
	}
	
	for(int i = 0; i < tab->flct+1; i++){
		tab->files[i].htab = makeHlitTab(64);
		tab->files[i].btab = makeBookTab(64);
	}
	
	tab->flct = filect+1;
	
	return loaded;
}



void drawFibration(Gfx* g, FibreTable* tab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;
	
	flushTextBox(b);
	resetTextBuilder(bd);
		
	resetLineColor  (bd, b, 0x7f7f7f, 0       ,  0, -1, -1);
	resetColumnColor(bd, b, 0x7f7f7f, 0       , 80, -1, -1);
	fillOverlayBox(b, 80, 1, 59, 1);
	
	bd->bg   = 0x3f3f3f;
	if(tab->viewFile <= 0) bd->fg = 0x7f7f7f;
	bd->line = 0; bd->column = 1;
	printButton(bd, b, "[\x11]", 0, 0, 1);
	bd->fg = 0xffffff;
	
	if(tab->viewFile+1 >= tab->flct) bd->fg = 0x7f7f7f;
	bd->line = 0; bd->column = 76;
	printButton(bd, b, "[\x10]", 0, 0, 2);
	bd->fg = 0xffffff;
	
	if(tab->mode == 0) bd->fg = 0x7f7f7f;
	bd->line = 0; bd->column = 84;
	printButton(bd, b, "[NOTES]", 0, 0, 3);
	bd->fg = 0xffffff;
	
	if(tab->mode == 1) bd->fg = 0x7f7f7f;
	bd->line = 0; bd->column = 104;
	printButton(bd, b, "[HEATMAP]", 0, 0, 4);
	bd->fg = 0xffffff;
	
	if(tab->mode == 2) bd->fg = 0x7f7f7f;
	bd->line = 0; bd->column = 124;
	printButton(bd, b, "[TIMELINE]", 0, 0, 5);
	bd->fg = 0xffffff;
	
	if(tab->mode == 3) bd->fg = 0x7f7f7f;
	bd->line = 0; bd->column = 144;
	printButton(bd, b, "[FILES]", 0, 0, 6);
	bd->fg = 0xffffff;
	
	switch(tab->mode){
		case 0 : {
			// notes
			drawNotesTab(g, tab);
		}break;
	
		case 1 : {
			// heatmaps
			drawHeatmapTab(g, tab);
		}break;
		
		case 2 : {
			// timelines
			drawTimelineTab(g, tab);
		}break;
		
		case 3 : {
			// files
			drawFilemapTab(g, tab);
		}break;
	}
	
	bd->bg = 0;
	bd->fg = 0xffffff;
	
	bd->line   = 0;
	bd->column = 0;
	int vf     = tab->viewFile;
	int lnix   = tab->files[vf].drawlines[tab->files[vf].scroll];
	
	
	int scrollPos = ((g->h - 12) * tab->files[vf].scroll / tab->files[vf].dlinect) + 12;
	for(int i = 12; i < g->h; i++){
		for(int j = 0; j < 8; j++){
			int ix = (i * g->w) + j + 640;
			b->overlay[ix] = (((i - scrollPos) < 4) && ((scrollPos - i) < 4))? 0xffffff : 0x7f7f7f;
		}
	}
	
	drawHighlightFile(g, &tab->files[vf], tab->files[vf].htab.hs, tab->files[vf].htab.fill, tab->files[vf].btab.bs, tab->files[vf].btab.fill);
	
	
	bd->bg     = 0x3f3f3f;
	bd->fg     = 0xffffff;
	bd->line   = 0;
	bd->column = 30;
	char num[256];
	sprintf(num, "%li / %li", tab->files[vf].scroll, tab->files[vf].dlinect);
	printText(bd, b, num, 0, 0);
}


void scrollDrag(FibreTable* tab, int y){
	y -= 12;
	
	int vf     = tab->viewFile;
	int lnct   = tab->files[vf].dlinect;
	
	int line   = lnct * y / 708;
	line       = (line <                      0)?                      0 : line;
	line       = (line > tab->files[vf].dlinect)? tab->files[vf].dlinect : line;
	tab->files[vf].scroll = line;
}


void updateFibration(Gfx* g, FibreTable* tab){
	TextBox*     b  = &g->b;
	TextBuilder* bd = &g->bd;

	SDL_Event e;
	while(SDL_PollEvent(&e)){
		updateEntry(e, tab);
	
		switch(tab->mode){
			case 0 : updateNotesTab   (tab, e); break;
			case 1 : updateHeatmapTab (tab, e); break;
			case 2 : updateTimelineTab(tab, e); break;
			case 3 : updateFilemapTab (tab, e); break;
		}
	
		switch(e.type){
			case SDL_QUIT : tab->cont = 0; break;
			
			case SDL_KEYDOWN : {
				if((e.key.keysym.sym == SDLK_b) && (tab->alt) && !tab->bookmarkSaturation){
					if((tab->my > 1) && (tab->mx < 80)){
						int bmrk = newBookmark(&tab->files[tab->viewFile].btab);
						
						int file = tab->viewFile;
						int line = tab->files[tab->viewFile].scroll + tab->my;
						
						tab->files[tab->viewFile].btab.bs[bmrk] = (Bookmark){.fileId=file, .line=line};
						tab->bookmarkSaturation = 1;
						//printf("<B: %i %i %i>\n", tab->mx, tab->my, bmrk);
					}
				}
			}break;
			
			case SDL_KEYUP : {
				if(e.key.keysym.sym == SDLK_b) tab->bookmarkSaturation = 0;
			}break;
		
			case SDL_MOUSEWHEEL: {
				if(tab->mx < 80){
					int line = tab->files[tab->viewFile].scroll;
					line -= e.wheel.y;
					line = ( line < 0 ) ? 0 : line;
					line = ( line >= tab->files[tab->viewFile].linect )
						? tab->files[tab->viewFile].linect-1
						: line;
					tab->files[tab->viewFile].scroll = line;
					//printf("SCROLL=%i\n", tab->files[tab->viewFile].scroll);
				}
			} break;
			
			case SDL_MOUSEBUTTONDOWN: {
				if( e.button.button == SDL_BUTTON_LEFT ){
					int x  = (e.button.x-4) /  8;
					int y  =  e.button.y    / 12;
					
					int ix = (y * (g->w / 8)) + x;
					
					if((x == 80) && (y > 0)){
						tab->dragmode = DGM_TEXT_SCROLL;
						scrollDrag(tab, e.button.y);
					}
					
					if(b->icon[ix] == ICON_BUTTON){
						int fn = b->func[ix];
						
						switch(fn){
							case 1 : {
								tab->viewFile--;
								if(tab->viewFile < 0) tab->viewFile = 0;
							} break;
							case 2 : {
								tab->viewFile++;
								if(tab->viewFile >= tab->flct) tab->viewFile = tab->flct-1;
							} break;
							case 3 : tab->mode = 0; break;
							case 4 : tab->mode = 1; break;
							case 5 : tab->mode = 2; break;
							case 6 : tab->mode = 3; break;
							
							case 7 : tab->note.andem++; break;
							case 8 : printf("+hmap\n"); break;
							case 9 : printf("+time\n"); break;
							case 10: printf("+file\n"); break;
							
							case 0x100: {tab->hmap.hilbert = !tab->hmap.hilbert; tab->hmap.drawmode++; }break;
							case 0x101: { printf("HMAP SEARCH\n"); }break;
							
							
							case 0x300: {tab->note.noteMode = (tab->note.noteMode == NM_TAG_MATCH)? NM_NIL : NM_TAG_MATCH;}break;
							case 0x301: {tab->note.noteMode = (tab->note.noteMode == NM_TXT_MATCH)? NM_NIL : NM_TXT_MATCH;}break;
							case 0x302: {tab->note.noteMode = (tab->note.noteMode == NM_TXT_SIMIL)? NM_NIL : NM_TXT_SIMIL;}break;
							case 0x303: {tab->note.noteMode = (tab->note.noteMode == NM_TAG_INSRT)? NM_NIL : NM_TAG_INSRT;}break;
							case 0x304: {tab->note.noteMode = (tab->note.noteMode == NM_SEQ_INSRT)? NM_NIL : NM_SEQ_INSRT;}break;
							case 0x305: {tab->note.noteMode = (tab->note.noteMode == NM_LNK_INSRT)? NM_NIL : NM_LNK_INSRT;}break;
							case 0x306: {
								switch(tab->note.noteMode){
									case NM_NIL			: resetFilter		(tab); break;
									case NM_TXT_MATCH	: filterAnnotMatch	(tab); break;
									default : printf("SEARCH!\n"); break;
								}
							}break;
							
							case 0x500: {}break;
							
							case 0x700: {}break;
							
							default : printf("Unknown button function : %i\n", fn); break;
						}
					}
				}
			} break;
			
			case SDL_MOUSEMOTION:{
				int x  = (e.button.x-4) /  8;
				int y  =  e.button.y    / 12;
				
				tab->mx = x;
				tab->my = y;
			
				if(tab->dragmode == DGM_TEXT_SCROLL){
					scrollDrag(tab, e.button.y);
				}
			} break;
			
			case SDL_MOUSEBUTTONUP: {
				if( e.button.button == SDL_BUTTON_LEFT ) {
					int x  = e.button.x /  8;
					int y  = e.button.y / 12;
					
					tab->dragmode = DGM_NIL;
					int ix = (y * g->w) + x;
				}
			} break;
		}
	}
	
	tab->timer++;
}















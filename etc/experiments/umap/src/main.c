#include "SDL2/SDL.h"

int main(){
	SDL_Window* w = SDL_CreateWindow("UMAP",
		SDL_WINDOWPOS_UNDEFINED,
		SDL_WINDOWPOS_UNDEFINED,
		512,
		512,
		SDL_WINDOW_SHOWN);
	
	int cont = 1;
	while(cont){
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			switch(e.type){
			case SDL_QUIT:
				cont = 0;
				break;
			}
		}
		
		SDL_UpdateWindowSurface(w);
		SDL_Delay(60);
	}
	
	SDL_Quit();
}

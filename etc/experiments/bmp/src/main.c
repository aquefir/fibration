
#include <SDL2/SDL.h>
#include <stdio.h>

int main( int ac, char * av[] )
{
	SDL_Surface * surf1;
	SDL_Surface * surf2;

	if(ac < 2) { return 0; }

	SDL_Init( SDL_INIT_EVERYTHING );

	surf1 = SDL_LoadBMP( av[1] );

	printf( "surf1 fmt: %s\n",
		SDL_GetPixelFormatName( surf1->format->format ) );

	surf2 = SDL_ConvertSurfaceFormat( surf1, SDL_PIXELFORMAT_RGB555, 0 );

	if( surf2 == NULL )
	{
		printf("Error: %s\n", SDL_GetError( ) );

		return 1;
	}

	printf( "surf2 fmt: %s\n",
		SDL_GetPixelFormatName( surf2->format->format ) );

	SDL_Quit( );
}

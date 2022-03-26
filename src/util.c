/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <uni/types/int.h>

#include "util.h"

u64 static RNGA = 358193710895781;
u64 static RNGB = 937519872398117;

u64 rng( )
{
	int rotA, rotB;

	RNGA = ( RNGA * 777897198531 ) + 137598181687763;
	RNGB = ( RNGB * 839107389077 ) + 839257819818897;

	rotA = RNGA % 64;
	rotB = RNGB % 64;

	RNGB = ( RNGB << rotA ) | ( RNGB >> ( 64 - rotA ) );
	RNGA = ( RNGA << rotB ) | ( RNGA >> ( 64 - rotB ) );

	/* occasionally kick the thing */
	RNGA = ( RNGB & 0xfff ) ? RNGA : RNGA - 39109357187051;

	return RNGA ^ RNGB;
}

u64 str_hash( char * str )
{
	int ix  = 0;
	u64 ret = 132751890371089;

	while( str[ix] )
	{
		int rot = str[ix] % 64;
		ret += str[ix];
		ret = ( ret << rot ) | ( ret >> ( 64 - rot ) );
		ret ^= 888753891798317891;
	}
	return ret;
}

u64 strlen_hash( char * str, int len )
{
	u64 ret = 132751890371089;
	int i;

	for( i = 0; i < len; i++ )
	{
		int rot = str[i] % 64;
		ret += str[i];
		ret = ( ret << rot ) | ( ret >> ( 64 - rot ) );
		ret ^= 888753891798317891;
	}

	return ret;
}

int load_file( char * fname, u8 ** buffer, ptri * fsize )
{
	FILE * pFile = fopen( fname, "r" );
	size_t result;

	if( pFile == NULL )
	{
		printf( "Cannot locate file %s.\n", fname );
		return 1;
	}

	fseek( pFile, 0, SEEK_END );
	*fsize = (ptri)ftell( pFile );
	rewind( pFile );

	/* allocate memory to contain the whole file: */
	*buffer = malloc( sizeof( u8 ) * ( *fsize ) );
	if( buffer == NULL )
	{
		printf( "Memory error\n", stderr );
		return 2;
	}

	/* copy the file into the buffer: */
	result = fread( *buffer, 1, ( *fsize ), pFile );
	if( result != ( *fsize ) )
	{
		printf( "Reading error\n", stderr );
		return 3;
	}

	fclose( pFile );

	return 0;
}

int get_lines( u8 * text, ptri ** lineIxs, ptri fsize, ptri columnct )
{
	int i;
	int linect = 1;
	int lineIx = 1;
	int colnct = 0;
	int colnIx = 0;

	for( i = 0; i < fsize; i++ )
	{
		if( text[i] == '\n' )
		{
			linect++;
			colnct = 0;
		}
		else
		{
			colnct++;
			if( colnct > columnct )
			{
				colnct = 0;
				linect++;
			}
		}
	}

	i           = 0;
	*lineIxs    = malloc( sizeof( ptri ) * ( linect + 2 ) );
	*lineIxs[0] = 0;
	for( i = 0; i < fsize; i++ )
	{
		if( text[i] == '\n' )
		{
			( *lineIxs )[lineIx] = i + 1;
			lineIx++;
			colnIx = 0;
		}
		else
		{
			colnIx += ( text[i] == '\t' ) ? 4 : 1;
			if( colnIx > columnct )
			{
				( *lineIxs )[lineIx] = i + 1;
				colnIx               = 0;
				lineIx++;
			}
		}
	}
	/**lineIxs[linect] = fsize;*/

	return linect;
}

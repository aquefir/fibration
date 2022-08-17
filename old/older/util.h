/****************************************************************************\
 *                                Fibration.                                *
 *                                                                          *
 *       Copyright (C) 2021 Alexander Nicholi and Charles Rosenbauer.       *
 *                 Released under Artisan Software Licence.                 *
\****************************************************************************/

#ifndef INC__FIBRATION_UTIL_H
#define INC__FIBRATION_UTIL_H

#include <uni/types/int.h>

u64 rng( void );
u64 str_hash( char * );
u64 strlen_hash( char *, int );

int load_file( char *, u8 **, ptri * );

int get_lines( u8 *, ptri **, ptri, ptri );

#endif /* INC__FIBRATION_UTIL_H */

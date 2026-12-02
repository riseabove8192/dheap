#ifndef TSTPUB_H
#define TSTPUB_H

#include <stddef.h>

#include "../utl/utl.h"

void rassert(int has, int wts /* @ wants*/);

/* 
@ build `n` indexes each indexing `_n` events `N`
no of times while removing random records each time...
*/

void tst_idxauto
(size_t n, size_t _n, size_t N);

#endif
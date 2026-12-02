#include <stdlib.h>
#include <string.h>

#include "utl.h"

u8_t *utl_objpush
(void *obj /* ** */, size_t *n, u8_t *buf) {
 *n += adl;
 void *tmp = realloc(buf, *n);
 if(tmp == 0) goto Break;
 buf = (u8_t *)tmp;
 memcpy(&buf[(*n - adl)], obj, adl);
 return buf;
 Break:
 if(buf != 0) free(buf);
 return 0;
}
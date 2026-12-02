#ifndef utl_h
#define utl_h

#include <stddef.h>
#include <stdint.h>

static const size_t adl = sizeof(void *);

typedef uint64_t u64_t;
typedef uint32_t u32_t;
typedef uint8_t u8_t;

enum {
 epst = -8, /* [i] internal post condition(s)*/
 epre, /* [i] internal pre condition(s)*/
 ealn , /* [i] mem misalignment*/
 ealc, /* [i]  failed (re)allocation(s)*/
 earg, /* [i] invalids args*/
 enul, /* [i] 'null' , wants 'non null'*/
 erbk, /* [i] rollback exception*/
 enop,
 dfer /* [i] defer operation*/
};

u8_t *utl_objpush
(void * /* ** */, size_t *, u8_t *);

#endif
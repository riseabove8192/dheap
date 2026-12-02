#include <stddef.h>
#include <stdlib.h>
#include <stdalign.h>

#include "ref.h"
#include "../core/_evt.h"
#include "../utl/utl.h"

dh_api_b 
int ref_rdinto
(void *ins, int eop, struct evt_t **evt /*out*/, int opt) {
 struct ref_t *ref = 0;
 int rc = 0;
 if((rc = ref_vcast(ins, &ref)) != 0) return rc;
 uintptr_t out = (uintptr_t)(*evt);
 uintptr_t tmp = 0;
 switch(eop) {
  case rgt:
   tmp = (uintptr_t)ref->rgt;
   if((out != 0 && tmp != 0) && (out == tmp) && (opt == setp)) return epre;
   *evt = ref->rgt;
   break;
  case lft:
   tmp = (uintptr_t)ref->lft;
   if((out != 0 && tmp != 0) && (out == tmp) && (opt == setp)) return epre;
   *evt = ref->lft;
   break;
  case bck:
   tmp = (uintptr_t)ref->bck;
   if((out != 0 && tmp != 0) && (out == tmp) && (opt == setp)) return epre;
   *evt = ref->bck;
   break;
  case snx:
   tmp = (uintptr_t)ref->snx;
   if((out != 0 && tmp != 0) && (out == tmp) && (opt == setp)) return epre;
   *evt = ref->snx;
   break;
  default:
   rc = earg;
   break;
 }
 return rc;
}

dh_api_b 
int ref_wrto
(void *ins, int opt, struct evt_t **evt) {
 int rc = 0;
 struct ref_t *ref = 0;
 if((rc = ref_vcast(ins, &ref)) != 0) return rc;
 uintptr_t src = (uintptr_t)evt;
 switch(opt) {
  case rgt:
   if(src != 0 && (src == (uintptr_t)ref->rgt)) return epre;  
   ref->rgt = *evt;
   break;
  case lft:
   if(src != 0 && (src == (uintptr_t)ref->lft)) return epre;  
   ref->lft = *evt;
   break;
  case bck:
   if(src != 0 && (src == (uintptr_t)ref->bck)) return epre;  
   ref->bck = *evt;
   break;
  case snx:
   if(src != 0 && (src == (uintptr_t)ref->snx)) return epre;  
   ref->snx = *evt;
   break;
  default:
   rc = earg;
   break;
 }
 return rc;
}

dh_api_a 
u8_t *ref_idxspush
(void *ins, u8_t *buf, size_t *n, int *rc /*out*/) {
 struct ref_t *ref = 0;
 *rc = ref_vcast(ins, &ref);
 if(*rc != 0) return 0;
 if((buf = utl_objpush(&ref->lft, n, buf)) == 0) {
  *rc = ealc;
  return 0;
 }
 if((buf = utl_objpush(&ref->rgt, n, buf)) == 0) {
  *rc = ealc;
  return 0;
 }
 return buf;
}

dh_api_a 
int ref_vcast
(void *ins, struct ref_t **ref /*out, optional*/) {
 if((uintptr_t)ins % alignof(struct ref_t) != 0) return ealn; 
 if(ref != 0) *ref = (struct ref_t *)ins;
 return 0;
}

dh_api_a
int ref_release(void *inst) {
 int rc = 0;
 struct ref_t *ref = 0;
 if((rc = ref_vcast(inst, &ref)) != 0) return rc;
 free(ref);
 return rc;
}

int ref_instant(void** ins /*out*/) {
 struct ref_t *_ins = (struct ref_t *)malloc(sizeof(struct ref_t)); 
 if(_ins == 0) return ealc;
 (_ins->lft = 0, _ins->rgt = 0, _ins->bck = 0, _ins->snx = 0);
 *ins = (void *)_ins;
 return 0;
}
#ifndef REF_H
#define REF_H 

#include "../core/_evt.h"

struct ref_t {
 struct evt_t *lft, *rgt, *bck, *snx;
};

enum ref_rdp_t {
 setp, usetp 
}; 

dh_api_b 
int ref_rdinto(void *, int eop, struct evt_t ** /*out*/, int opt);

dh_api_b 
int ref_wrto(void *, int eop, struct evt_t **); 

dh_api_a 
u8_t *ref_idxspush(void *, u8_t *, size_t *, int * /*out*/);  

dh_api_a 
int ref_vcast(void *, struct ref_t ** /*out, optional*/); 

dh_api_a
int ref_release(void *inst);

int ref_instant(void ** /*out*/);

#endif
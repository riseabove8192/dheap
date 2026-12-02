#ifndef _EVT_H
#define _EVT_H

#include <stdbool.h>

#include "../utl/utl.h"
#include "../api/api.h"

#define eBlkL 4 /* [i] read-write block size*/

#define _itrMod

typedef int(* rdintofn_t)(u8_t *buf);

/* [i] `sort into` routine type*/
typedef int(* sintofn_t)(const void *, ... /*internal, optional*/);

enum {uset = -1};

enum {
 ibs, bck, rgt, lft,
 snx
};

#define dscN 2 

enum dsc_t {
 dnme, dbuf
};

struct evt_t {
 u32_t i;
 u64_t iv;
 int opt;
 bool rds;
 void *eref;
 struct itr_t *dsc;
};

/* [i] `srt_t`, `unt_t`, `dsc_t`*/
struct itr_t {
 size_t _n;
 u8_t *_buf;
};

enum {
 litend, bigend
};

int evt_idxgset__esc
(struct evt_t *, struct evt_t ** /*out, optional*/);


int evt_rdinto
(u32_t i, int typ, rdintofn_t func);

dh_api_e
int evt_wrto
(u32_t, const u8_t *, int typ);

#ifdef _itrMod

dh_api_i
void _itr_release(struct itr_t *);

dh_api_i  
void _itr_drelease(struct itr_t *);

dh_api_i
int _itr_instant(struct itr_t ** /*out*/);

dh_api_d
int _itr_instantp
(struct itr_t ** /*out*/, struct itr_t ** /*out*/);

#endif 

dh_api_d
int evt_rswp
(struct evt_t **, struct evt_t **);

dh_api_f
int _rswpopt
(struct evt_t *, struct evt_t *, bool * /*out*/, int);

dh_api_a
int evt_idxset(void **, int opt);

void *evt_idxget(void);

int _insset
(u32_t, void ** /*out, optional*/, bool * /*out*/);

int evt_insuset(u32_t, bool * /*out, optional*/);

int evt_insset(u32_t, void ** /*debugging symbol*/);

int _evt_insset(u32_t, void ** /*out*/);

dh_api_e
int _insget
(u32_t , const void *, void ** /*out, optional*/, void ** /*out*/);

dh_api_a 
u32_t evt_sig32
(const u8_t *, int opt); 

dh_api_a 
int evt_vcast
(const void *, struct evt_t ** /*out*/);

dh_api_a
int _idxsqsrtupd
(const void *, sintofn_t /*optional*/, int);

dh_api_a 
int _idxssort
(const void *, struct itr_t * /*internal, optional*/, sintofn_t);

dh_api_a 
int _idxrelease(void *);

dh_api_a 
int evt_release(void *);

void *evt_instant(u32_t, int *rc /*out*/);

#endif
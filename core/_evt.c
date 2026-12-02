#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdalign.h>
#include <stdlib.h>
#include <stdarg.h>

#include "../evt/evt.h"
#include "../ref/ref.h"

static inline int _dscgetv
(u32_t i, int typ, struct itr_t **out /*out*/) {
 int rc = 0;
 void *tmp = 0;
 if(typ != dnme && typ != dbuf) return earg;
 if((rc = evt_insget(i, &tmp)) != 0) return rc;
 struct evt_t *ins = 0;
 if((rc = evt_vcast(tmp, &ins)) != 0) return rc;
 struct itr_t *dsc = 0;
 memcpy(&dsc, &ins->dsc->_buf[typ == dnme ? 0 : adl], adl);  
 if(dsc == 0) return enul; 
 else *out = dsc;
 return rc;
}

int evt_rdinto
(u32_t i, int typ, rdintofn_t fnc) {
 int rc = 0;
 if(fnc == 0) return earg;
 struct itr_t *dsc = 0;
 if((rc = _dscgetv(i, typ, &dsc)) != 0) return rc;
 if((dsc == 0 || dsc->_buf == 0) || dsc->_n == 0) return enul;
 size_t blcl = eBlkL + 1 /* [i] + null byte*/;  
 u8_t blc[eBlkL + 1] = {0};
 for(size_t i = 0; i < dsc->_n; i+=eBlkL) {
  memset(blc, 0, blcl);
  memcpy(blc, &dsc->_buf[i], eBlkL);
  if((rc = fnc(blc)) != 0) break;
 }
 return rc;
}

dh_api_e 
int evt_wrto
(u32_t i, const u8_t *buf, int typ) {
 int rc = 0;  
 struct itr_t *dsc = 0;
 if((rc = _dscgetv(i, typ, &dsc)) != 0) return rc;
 size_t n = strlen((const char *)buf);
 if(n == 0) return epre;
 u8_t *_buf = 0; 
 bool st = n % eBlkL == 0 ? false : true;
 n = n % eBlkL == 0 ? n : ((n / eBlkL) + 1) * eBlkL;
 if(st) {
  if((_buf = (u8_t *)malloc(n)) == 0) return ealc;
  memset(_buf, 0, n);
  memcpy((void *)_buf, (void *)buf, strlen((const char *)buf));
  buf = 0;
 } else (_buf = (u8_t *)buf, buf = 0);
 void *tmp = 0;  
 for(; dsc->_n < n; dsc->_n+=eBlkL) {
  if((tmp = realloc(dsc->_buf, dsc->_n + eBlkL)) == 0) return ealc;
  dsc->_buf = tmp;
  memcpy(&dsc->_buf[dsc->_n], &_buf[dsc->_n], eBlkL);
 }
 if(st) free(_buf);
 return rc;
}

dh_api_d
static inline bool _dlfval
(struct evt_t *ins, int *rc) {
 u32_t i = 2;
 bool rs = true;
 struct evt_t *lzy = 0;
 if((*rc = ref_rdinto(ins->eref, lft, &lzy, setp)) != 0) return rs;
 if((rs = (lzy == 0)) != true) i--;
 if((*rc = ref_rdinto(ins->eref, rgt, &lzy, setp)) != 0) return rs;
 if((rs = (lzy == 0)) != true) i--;
 return (i < 2) ? false : true;
}

static _Atomic(const void *)sogl = 0;

int _sdisasset(const void *ins, ...) {
 if(ins == 0) return enul;
 else atomic_store(&sogl,ins);
 return dfer;
}

static inline int _snxdisas(struct evt_t *ins) {
 int rc = 0;
 struct evt_t *so = 0;
 if((rc = evt_idxgset__esc(ins, &so)) != 0) return rc;
 if((rc = _idxsqsrtupd((const void *)so, _sdisasset, usetp)) != 0) return rc;
 { const void *_so = atomic_load(&sogl);
  if(_so == 0) abort();
  struct evt_t *so = 0;
  if((rc = evt_vcast(_so, &so)) != 0) return rc;
  struct evt_t *lzy = 0, *tmp = 0;
  while(so != 0) {
   if((rc = ref_rdinto(so->eref, snx, &so, usetp)) != 0) return rc;
   if(so == 0) continue;
   if(so->i == ins->i) {
    tmp = lzy;
    break;
   }
   lzy = so;
  }
  if(so != 0) if((rc = ref_rdinto(so->eref, snx, &lzy, usetp)) != 0) return rc;
  if(tmp != 0) if((rc = ref_wrto(tmp->eref, snx, &lzy)) != 0) return rc; }
 return rc;
} 

dh_api_a
static inline int _insdisas
(struct evt_t **ins, int opt) {
 int rc = 0;
 struct evt_t *lzy = 0, *_lzy = 0;
 if((rc = ref_rdinto((*ins)->eref, bck, &lzy, setp)) != 0) return rc;
 if(lzy == 0) abort();
 if((rc = ref_wrto(lzy->eref, opt, &_lzy)) != 0) return rc;
 if((rc = ref_wrto((*ins)->eref, bck, &_lzy)) != 0) return rc;
 return evt_release((void *)*ins);
}

/* [!] abort on except*/
static inline int _algninit(void *, struct evt_t *, u32_t);

static const u32_t msk32 = 0xFFFFFFFF; 

static _Atomic(u8_t *) _bufgl = 0; /*[i] global for `_sortcbk`*/

dh_api_a 
static inline int _sortcbk(const void *ins, ...);

dh_api_d
static inline int _dlfget
(struct evt_t *ins, struct evt_t **so /*out*/) {
 int rc = 0;
 struct itr_t s = {._n = 0, ._buf = 0};
 atomic_store(&_bufgl, s._buf);
 if((rc = _idxssort(ins, &s, _sortcbk)) != 0) return rc; 
 s._buf = atomic_load(&_bufgl);
 size_t i = 0;
 struct evt_t *tmp = 0, *lzy = 0;
 while(i < s._n) {
  memcpy(&tmp, &s._buf[i], adl);
  if(tmp != 0) lzy = tmp;
  else break;
  i+=adl;
 }
 if(lzy == 0) abort();
 *so = lzy;
 if(s._buf != 0) free(s._buf);
 return rc;
}

/* [!] abort on except*/
dh_api_a
static inline u32_t _dfgetv(struct evt_t *, int *opt /*optional*/);

dh_api_d
static inline int _algngetso__defc
(struct evt_t *ins, struct evt_t **so /*out*/) {
 int rc = 0;
 int opt = uset; 
 if(_dfgetv(ins, &opt) > 1) {
  if(opt == uset) abort();
  if((rc = ref_rdinto(ins->eref, opt, &ins, usetp)) != 0) return rc;
  if(ins != 0) if((rc = _dlfget(ins, so)) != 0) return rc;  
 }
 return rc;
}

enum _gsetivpriorities{
 def /* [i] default*/, 
 ovrw /* [i] overwrite*/
};

dh_api_e
static inline int _gsetivcore
(u32_t _dbg [[gnu::unused]] /*debugging symbol*/, void *, int pty /*priority*/);

dh_api_a
int _insusetalgn(const void *ins, ...) {
 int rc = 0;
 struct evt_t *tmp = 0, *so = 0;
 if((rc = evt_vcast(ins, &tmp)) != 0) return rc;
 so = evt_instant(0, &rc);
 if(rc != 0) return rc; 
 if((rc = ref_wrto(so->eref, snx, &tmp)) != 0) return rc;
 tmp = so;
 while(tmp != 0) {
  if((rc = ref_rdinto(tmp->eref, snx, &tmp, usetp)) != 0) return rc;
  if(tmp == 0) continue;
  tmp->iv = 0;
 }
 tmp = so;
 while(tmp != 0) {
  if((rc = ref_rdinto(tmp->eref, snx, &tmp, usetp)) != 0) return rc;
  if(tmp == 0) continue;
  if(!_dlfval(tmp, &rc) && rc == 0) continue;
  if((rc = _gsetivcore(0, (void *)tmp, def)) != 0) return rc;
 }
 tmp = so;
 struct evt_t *_tmp = 0;
 while(tmp != 0) {
  if((rc = ref_rdinto(tmp->eref, snx, &tmp, usetp)) != 0) return rc;
  if(tmp == 0) continue;  
  if((rc = _algngetso__defc(tmp, &_tmp)) != 0) return rc;
 }
 /* [i] rollback: ([!] abort on except)*/ 
 if(_tmp != 0)
  { if((rc = _algninit((void *)_tmp, _tmp, _tmp->i)) != 0) abort(); }
  return evt_release((void *)so);
}

dh_api_d
static inline int _optgsetp
(struct itr_t **ins, struct evt_t **evt, int opt) {
 int rc = 0;
 struct evt_t *lzy = 0;
 if((rc = ref_rdinto((*evt)->eref, opt, &lzy, setp)) != 0) return rc;
 if(((*ins)->_buf = utl_objpush(&lzy, &(*ins)->_n, (*ins)->_buf)) == 0) rc = ealc;
 return rc;
}

dh_api_a
static inline int _wrtorback
(struct evt_t **ins, int opt) {
 int rc = 0;
 struct evt_t *lzy = 0;
 if((rc = ref_rdinto((*ins)->eref, opt, &lzy, setp)) != 0) return rc;
 if(lzy != 0) 
  { if((rc = ref_wrto(lzy->eref, bck, ins)) != 0) return rc; } 
 return rc;
}

dh_api_b
static inline int _wrtowrbck
(struct evt_t **ins, int opt, struct evt_t **evt) {
 int rc = 0;
 if((rc = ref_wrto((*ins)->eref, opt, evt)) != 0) return rc;
 return _wrtorback(ins, opt);
}

dh_api_f
static inline int _rswpuncore
(struct evt_t **evt, struct evt_t *_evt /*rollback*/, struct itr_t *ins) {
 int rc = 0;
 struct evt_t *lzy = 0, **_lzy = 0;
 u32_t i = 0;
 memcpy(&lzy, &ins->_buf[i * adl], adl);
 if(lzy == 0) abort();
 if(lzy->i == (*evt)->i) memcpy(&lzy, &_evt, adl);
 _lzy = &lzy;
 if((rc = _wrtowrbck(_lzy, (*evt)->opt, evt)) != 0) return rc;
 (i++, memcpy(&lzy, &ins->_buf[i * adl], adl)); 
 if(lzy != 0 && lzy->i == (*evt)->i) memcpy(&lzy, &_evt, adl);
 _lzy = &lzy;
 if((rc = _wrtowrbck(evt, rgt, _lzy)) != 0) return rc;
 (i++, memcpy(&lzy, &ins->_buf[i * adl], adl)); 
 if(lzy != 0 && lzy->i == (*evt)->i) memcpy(&lzy, &_evt, adl); 
 _lzy = &lzy;
 if((rc = _wrtowrbck(evt, lft, _lzy)) != 0) return rc;
 return rc;
}

dh_api_f
static inline int _isidxun
(struct evt_t *insa, struct evt_t *insb, bool *st /*out*/) {
 int rc = 0;
 struct evt_t *lzy = 0;
 if((rc = ref_rdinto(insa->eref, bck, &lzy, setp)) != 0) return rc;
 if(lzy == 0) abort();
 else if(lzy->i == insb->i) abort();
 lzy = 0;
 if((rc = ref_rdinto(insb->eref, bck, &lzy, setp)) != 0) return rc;
 if(lzy != 0)
  { if(lzy->i == insa->i) *st = true; } 
 return rc;
}

dh_api_d
static inline int _rswpglobal
(struct evt_t **insa, struct evt_t **insb) {
 int rc = 0;
 struct evt_t *lzy = 0;
 if((rc = ref_rdinto((*insa)->eref, bck, &lzy, setp)) != 0) return rc;
 if(lzy == 0) goto Break;
 if((rc = ref_wrto(lzy->eref, (*insb)->opt, insa)) != 0) return rc;
 lzy = 0;
 Break:
 if((rc = ref_rdinto((*insb)->eref, bck, &lzy, setp)) != 0) return rc;
 if(lzy == 0) return rc;
 if((rc = ref_wrto(lzy->eref, (*insa)->opt, insb)) != 0) return rc;
 int opt = lft;
 if((rc = _wrtorback(insa, opt)) != 0) return rc;
 if((rc = _wrtorback(insb, opt)) != 0) return rc;
 opt = rgt;
 if((rc = _wrtorback(insa, opt)) != 0) return rc;
 if((rc = _wrtorback(insb, opt)) != 0) return rc;
 return rc;
}

dh_api_d
static inline void _rswplocal
(struct evt_t **insa, struct evt_t **insb) {
 void *tmp = (*insa)->eref;
 ((*insa)->eref = (*insb)->eref, (*insb)->eref = tmp); 
}

dh_api_d
static inline void _rswpiv
(struct evt_t **insa, struct evt_t **insb) {
 u64_t iv = (*insa)->iv;
 ((*insa)->iv = (*insb)->iv, (*insb)->iv = iv);
}

static _Atomic(u32_t)sxi = 0;

static _Atomic(void *)sxins = 0;

dh_api_a
int _gstoresxins(const void *ins, ...) {
 int rc = 0;
 void *_so = evt_instant(0, &rc);
 if(rc != 0) return rc;
 struct evt_t *so = 0, *tmp = 0;
 if((rc = evt_vcast(_so, &so)) != 0) return rc;
 if((rc = evt_vcast(ins, &tmp)) != 0) return rc;
 if((rc = ref_wrto(so->eref, snx, &tmp)) != 0) return rc;
 struct evt_t *lzy = 0;
 while(so != 0 && so->i != atomic_load(&sxi)) {
  if((rc = ref_rdinto(so->eref, snx, &so, usetp)) != 0) return rc;
  if(so == 0) continue;
  if(so->i == atomic_load(&sxi)) continue;
  lzy = so;
 } 
 if((rc = evt_release(_so)) != 0) return rc;
 atomic_store(&sxins, (void *)lzy);
 return rc;
}

dh_api_d
static inline int _snxaln
(struct evt_t *ins, struct evt_t *_ins) {
 int rc = 0;
 struct evt_t *so = 0;
 atomic_store(&sxi, ins->i);
 if((rc = evt_idxgset__esc(ins, &so)) != 0) return rc;
 if((rc = _idxsqsrtupd((const void *)so, _gstoresxins, usetp)) != 0) return rc; 
 struct evt_t *tmp = 0;
 if(atomic_load(&sxins) == 0) goto Break;
 if((rc = evt_vcast((const void *)atomic_load(&sxins), &tmp)) != 0) return rc;
 if((rc = ref_wrto(tmp->eref, snx, &_ins)) != 0) return rc;
 Break:
 return rc;
}

dh_api_d
int evt_rswp
(struct evt_t **insa, struct evt_t **insb) {
 int rc = 0;
 bool st = 0;
 if((rc = _isidxun(*insa, *insb, &st)) != 0) return rc;
 if(st) return enop;
 _rswplocal(insa, insb);
 return _rswpglobal(insa, insb);
 if(!_dlfval(*insb, &rc) && rc == 0) abort();
 _rswpiv(insa, insb);
 return rc; 
}

dh_api_e
static inline int _instodlfv
(struct evt_t *ins, struct evt_t **out /*out*/) { 
 int rc = 0;
 struct evt_t *tmp = 0;
 if((rc = ref_rdinto(ins->eref, snx, &tmp, setp)) != 0) return rc;
 if(tmp == 0) abort();
 if(!_dlfval(tmp, &rc) && rc == 0) return enop; 
 if(rc != 0) return rc;
 *out = tmp;
 return rc;
}

dh_api_d
static inline int _instodlf
(struct evt_t **ins, struct evt_t **out /*out*/) {
 int rc = 0;
 struct evt_t *tmp = 0;
 if((rc = _instodlfv(*ins, &tmp)) != 0) return rc;
 if(tmp == 0) abort();
 else *out = tmp;
 if((rc = _snxaln(*ins, tmp)) != 0) return rc; 
 if((rc = evt_rswp(ins, &tmp)) != 0) return rc; 
 return rc;
}

_Atomic(void *) idxgl__esc;

int evt_idxgset__esc
(struct evt_t *so, struct evt_t **ins /*out, optional*/) {
 int rc = 0;
 struct evt_t *tmp = 0;
 while(so != 0) { 
  if((rc = ref_rdinto(so->eref, bck, &so, usetp)) != 0) return rc; 
  if(so == 0) continue;
  else tmp = so;
 }
 if(tmp == 0) return enul;
 if(ins != 0) *ins = tmp;
 atomic_store(&idxgl__esc, (void *)tmp); 
 return rc;
} 

static inline bool _isdlfsnx
(struct evt_t *ins, int *rc) {
 struct evt_t *lzy = 0;
 if((*rc = ref_rdinto(ins->eref, snx, &lzy, setp)) != 0) return 0;
 return lzy == 0 ? true : false;
}

int evt_insuset
(u32_t i, bool *st /*out, optional*/) {
 int rc = 0;
 void *ins = 0;
 rc = evt_insget(i, &ins);
 if(rc == enul) return dfer;
 if(rc != 0) return rc;
 struct evt_t *tmp = 0, *_tmp = 0;
 if((rc = evt_vcast(ins, &tmp)) != 0) return rc;
 if(tmp->opt == ibs || (_isdlfsnx(tmp, &rc) && rc == 0)) return dfer;
 if(rc != 0) return rc;
 struct evt_t *lzy = 0;
 if(_dlfval(tmp, &rc) && rc == 0) goto Break;
 if(rc != 0) return rc;
 if((rc = _snxdisas(tmp)) != 0) return rc;
 if((rc = _instodlf(&tmp, &lzy)) == enop) return dfer;
 if(rc != 0) return rc;
 if(!_dlfval(tmp, &rc) && rc == 0) abort();
 if(rc != 0) return rc;
 Break: 
 if(st != 0) *st = true;
 if((rc = ref_rdinto(tmp->eref, bck, &_tmp, setp)) != 0) return rc;
 struct evt_t *tma = 0;
 (tma = tmp, tmp = _tmp);
 struct evt_t *so = 0;
 if((rc = evt_idxgset__esc(tma, &so)) != 0) return rc;
 if(so == 0) abort();
 int opt = lzy == 0 ? tma->opt : lzy->opt;
 if((rc = _insdisas(&tma, opt)) != 0) return rc;
 return _idxsqsrtupd((const void *)so, _insusetalgn, usetp);
}

static inline void _ualign__un(u8_t *buf) {
 u8_t tmp[adl];
 memset(&tmp, 0, adl);
 memcpy(&tmp, &buf[2 * adl], adl);
 memmove(&buf[2 * adl], &buf[1 * adl], adl);
 memcpy(&buf[1 * adl], &tmp, adl);
} 

static inline void _ialnlocal__un(u8_t *buf) {
 u8_t tmp[adl];
 memset(&tmp, 0, adl);
 memcpy(&tmp, &buf[2 * adl], adl);
 memmove(&buf[2 * adl], &buf[0], adl);
 memcpy(&buf[0], &tmp, adl);
}

static const size_t unl = 3,
ubufl = (unl * adl);

dh_api_a
static inline u8_t *_ualign__ext
(struct itr_t **un /*out*/, size_t n) {
 size_t ofs = (n - ubufl);
 memmove(&(*un)->_buf[0], &(*un)->_buf[ofs], ubufl);
 (*un)->_n = (n - ofs);
 return (u8_t *)realloc((*un)->_buf, ubufl);
}

enum {_ext /* [i] extended*/, _std /* [i] standard*/};

int _gsetivdlf(const void *ins, ...) {
 int rc = 0;
 struct evt_t *tmp = 0;
 if((rc = evt_vcast(ins, &tmp)) != 0) return rc;
 struct evt_t *so = evt_instant(0, &rc); 
 if(rc != 0) return rc;
 if((rc = ref_wrto(so->eref, snx, &tmp)) != 0) return rc; 
 tmp = so;
 while(tmp != 0) {
  if((rc = ref_rdinto(tmp->eref, snx, &tmp, usetp)) != 0) return rc;
  if(tmp == 0) continue;
  if(!_dlfval(tmp, &rc) && rc == 0) continue;
  if(rc != 0) break;
  if((rc = _gsetivcore(0, (void *)tmp, def)) != 0) return rc;
 }
 return rc == 0 ? evt_release((void *)so) : rc;
}

static inline void _gsetivdlf__defc(struct evt_t *ins) { 
 int rc = _idxsqsrtupd((void *)ins, _gsetivdlf, setp); 
 (void)rc;
}

/* [i] main ialign routine*/
/* [!] abort on except*/
dh_api_a
static inline int _ialnglobal
(struct itr_t *un, int iopt, u32_t _i [[gnu::unused]] /*debugging symbol*/) {
 int rc = 0;
 struct evt_t *tma = 0, *tmb = 0;
 int opt = (iopt == lft) ? rgt : lft;
 memcpy(&tmb, &un->_buf[adl], adl);
 if((rc = ref_rdinto(tmb->eref, iopt, &tmb, usetp)) != 0) return rc;
 memcpy(&tma, &un->_buf[0], adl);
 void *tmc = tma->eref;
 struct ref_t *tmd = 0, tmr = {0};
 if((rc = ref_vcast(tmc, &tmd)) != 0) return rc;
 tmr = *tmd;
 if((rc = ref_wrto(tma->eref, opt, &tmb)) != 0) return rc; 
 if(tmb != 0) if((rc = ref_wrto(tmb->eref, bck, &tma)) != 0) return rc;
 memcpy(&tmb, &un->_buf[adl], adl);
 if((rc = ref_wrto(tmb->eref, iopt, &tma)) != 0) return rc;
 if((rc = ref_wrto(tma->eref, bck, &tmb)) != 0) return rc;
 memcpy(&tma, &un->_buf[(adl * 2)], adl);
 if((rc = ref_rdinto(tmb->eref, opt, &tmb, usetp)) != 0) return rc;
 if((tmb != 0) && (tmb->i == tma->i)) goto Break;
 if((rc = ref_wrto(tma->eref, iopt, &tmb)) != 0) return rc; 
 if(tmb != 0) if((rc = ref_wrto(tmb->eref, bck, &tma)) != 0) return rc;
 Break:
 memcpy(&tmb, &un->_buf[adl], adl);
 if((rc = ref_wrto(tmb->eref, opt, &tma)) != 0) return rc;
 if((rc = ref_wrto(tma->eref, bck, &tmb)) != 0) return rc;
 struct evt_t *lzy = 0;
 if((rc = ref_rdinto(&tmr, bck, &lzy, setp)) != 0) return rc;
 if((rc = ref_wrto(tmb->eref, bck, &lzy)) != 0) return rc;
 { memcpy(&tma, &un->_buf[0], adl);  
 bool ismod = 0;
 if((rc = _rswpopt(tma, tmb, &ismod, uset)) != 0) return rc;
 if(ismod) { 
  rc = evt_idxset((void **)&tmb, usetp); /* [i] fall through*/
  goto BreakA;
 }
 if((rc = ref_rdinto(tmb->eref, bck, &lzy, usetp)) != 0) return rc;
 if(lzy == 0) abort();
 opt = lzy->i > tmb->i ? lft : rgt;
 if((rc = ref_wrto(lzy->eref, opt, &tmb)) != 0) return rc; }
 struct evt_t *so = 0;
 BreakA:
 if((rc = evt_idxgset__esc(tma, &so)) != 0) return rc;
 _gsetivdlf__defc(so);
 return rc;
}

/*[i] align `un_t` build*/
dh_api_a
static inline int _ualgbuild
(struct itr_t **un, int iopt [[gnu::unused]] /*debugging symbol*/) {
 int rc = 0, opt = uset;
 struct evt_t *tmp = 0, *lzy = 0;
 enum {ic, dc};
 const size_t ir = 2;
 bool st = 0;
 size_t i = 0;
 for(i = 0; i < (*un)->_n; i+=adl) {
  memcpy(&tmp, &(*un)->_buf[i], adl);
  if(i == 0) {
   (i+=adl, memcpy(&lzy, &(*un)->_buf[i], adl));   
   opt = (tmp->i < lzy->i) ? dc : ic;
  }
  if(i < (adl * ir)) continue;
  if((opt == dc && lzy->i > tmp->i) || (opt == ic && lzy->i < tmp->i))
   { (_ualign__un((*un)->_buf), st = true); }
 }
 if(!st) goto Break;
 for(i = adl; i < (*un)->_n; i+=adl) {
  memcpy(&tmp, &(*un)->_buf[i], adl);
  u32_t ii = tmp->i;
  i+=adl;
  memcpy(&tmp, &(*un)->_buf[i], adl);
  if(tmp->i == ii) return epst;
 }
 Break:
 return rc;
}

/* [i] build `un_t`*/
dh_api_c
static inline int _ubuild
(struct evt_t *eo, struct evt_t *so, 
struct itr_t **un /*out*/, int *opt /*out*/) {
 int rc = 0;
 struct evt_t *tmp = so; 
 if(((*un)->_buf = utl_objpush((void *)&tmp, &(*un)->_n, (*un)->_buf)) == 0) return ealc;
 while(tmp->i != eo->i) {
  if((rc = ref_rdinto(tmp->eref, bck, &tmp, usetp)) != 0) return rc;
  if(((*un)->_buf = utl_objpush((void *)&tmp, &(*un)->_n, (*un)->_buf)) == 0) return ealc;
 }
 size_t n = (*un)->_n;
 *opt = (n > (unl * adl)) ? _ext : _std;
 if(n < (unl * adl)) return epre;
 if(*opt == _ext) 
 { if(((*un)->_buf = _ualign__ext(un, n)) == 0) return ealc; }
 if((*un)->_n != ubufl) return epst;
 _ialnlocal__un((*un)->_buf);
 return rc;
}

static inline int _nrefvlocal(struct evt_t *ins) {
 int rc = 0;
 struct evt_t *tmp = 0;
 u64_t iv = ins->iv;
 if((rc = ref_rdinto(ins->eref, lft, &tmp, setp)) != 0) return rc;
 if(tmp == 0) ins->iv = (u64_t)0 << 32 | (iv & msk32);
 if((rc = ref_rdinto(ins->eref, rgt, &tmp, setp)) != 0) return rc;
 if(tmp == 0) ins->iv = (u64_t)(iv >> 32) << (32 | 0); 
 return rc;
} 

static inline int _lget
(struct evt_t *ins, struct evt_t **out) {
 int rc = 0;
 if((rc = ref_rdinto(ins->eref, lft, out, setp)) != 0) return rc;
 if(*out != 0) return rc;
 if((rc = ref_rdinto(ins->eref, rgt, out, setp)) != 0) return rc;
 if(*out != 0) return rc;
 return enul;
}

static _Atomic(u32_t) idxi = 0;

static inline int __ividx
(struct evt_t *tmp, int opt, struct evt_t **out /*out*/) {
 int rc = 0;
 struct itr_t *tmi = 0;
 if((rc = _itr_instant(&tmi)) != 0) return rc;
 for(size_t i = 0; i < 2; i++) {
  struct itr_t *_tmi = 0;
  if((rc = _itr_instantp(&_tmi, &tmi)) != 0) return rc;
 }
 struct itr_t *tia = 0;
 memcpy(&tia, &tmi->_buf[0], adl); 
 struct evt_t *so = evt_instant(0, &rc);
 if(rc != 0) return rc;
 if((rc = ref_wrto(so->eref, snx, &tmp)) != 0) return rc;
 tmp = so;
 while(tmp != 0) {
  if((rc = ref_rdinto(tmp->eref, snx, &tmp, usetp)) != 0) return rc;
  if(tmp == 0) continue;
  if(opt == lft ? tmp->i > atomic_load(&idxi) : tmp->i < atomic_load(&idxi)) continue;
  if(!_dlfval(tmp, &rc) && rc == 0) continue;
  if(rc != 0) break;
  if((tia->_buf = utl_objpush(&tmp, &tia->_n, tia->_buf)) == 0) goto Break;
 }
 struct evt_t *tma = 0;
 struct itr_t *tib = 0;
 memcpy(&tib, &tmi->_buf[adl], adl);
 u32_t ii = 0, _dp = 0;
 struct _u32ob_t {u32_t i;};
 for(u32_t i = 0; i < tia->_n; i+=adl) {
  memcpy(&tma, &tia->_buf[i], adl); 
  ii = 0;
  while(tma) {
   if((ref_rdinto(tma->eref, bck, &tma, usetp)) != 0) return rc;
   ii++;
  }
  struct _u32ob_t *_ii = (struct _u32ob_t *)malloc(sizeof(struct _u32ob_t));
  _ii->i = ii;
  tib->_buf = utl_objpush(&_ii, &tib->_n, tib->_buf);
  if(_dp < ii) _dp = ii;
 }
 struct _u32ob_t *_ii = 0;
 for(u32_t i = 0; i < tib->_n; i+=adl) {
  memcpy(&_ii, &tib->_buf[i], adl);
  if(_ii->i == _dp) memcpy(out, &tia->_buf[i], adl);
  free(_ii);
 }
 Break:
 if((rc = evt_release((void *)so)) != 0) return rc;
 _itr_drelease(tmi);
 return rc;
}

int _ividxv
(const void *ins, ...) { 
 int rc = 0;
 struct evt_t *tmp = 0;
 if((rc = evt_vcast(ins, &tmp)) != 0) return rc; 
 struct evt_t *out = 0;
 if((rc = __ividx(tmp, lft, &out)) != 0) return rc;
 if(out != 0) if((rc = _gsetivcore(0, (void *)out, def)) != 0) return rc;  
 if((rc = __ividx(tmp, rgt, &out)) != 0) return rc;
 return out != 0 ? _gsetivcore(0, (void *)out, def) : rc;
}

/* 
 [i] idx context
 [i] runs on `default` priorities
*/
static inline int _gsetividx(void) 
{ return evt_idxsqsrtupd(_ividxv); }


int _ivlocalv(const void *ins, ...) {
 int rc = 0;
 struct evt_t *tmp = 0;
 if(rc != 0) return rc;
 if((rc = evt_vcast(ins, &tmp)) != 0) return rc;
 if(!_dlfval(tmp, &rc)) return rc; 
 return _gsetivcore(0, (void *)ins, ovrw);
}

/* 
 [i] local context
 [i] runs on `overwriting` priorities
*/
static inline int _gsetivlocal(struct evt_t *ins) {
 return _idxssort((void *)ins, 0, _ivlocalv);
}

/* [!] abort on except*/
static inline u32_t _dfgetv
(struct evt_t *ins, int *opt /*optional*/) {
 u32_t df = ((ins->iv >> 32) > (ins->iv & msk32)) ? 
 (ins->iv >> 32) - (ins->iv & msk32) : (ins->iv & msk32) - (ins->iv >> 32);
 #ifdef dh_firstf
 if(df > 2) abort();
 #endif 
 if(opt != 0 && df > 1) 
  { *opt = (ins->iv & msk32) > (ins->iv >> 32) ? rgt : lft; }
 return df;
}

static _Atomic(size_t) ngl = 0;

static inline int _algninit 
(void *ins, struct evt_t *tmp, u32_t i [[gnu::unused]] /*debugging symbol*/) {
 int rc = 0, iopt = uset;
 while(tmp != 0) {
  if((rc = ref_rdinto(tmp->eref, bck, &tmp, usetp)) != 0) return rc;
  if(tmp == 0) continue;
  if((rc = _nrefvlocal(tmp)) != 0) return rc;
  struct evt_t *lzy = 0;
  if((rc = _lget(ins, &lzy)) != 0) 
   { if((rc = _gsetivcore(0, (void *)ins, ovrw)) != 0) return rc; }
  else if((rc = _gsetivcore(0, (void *)lzy, ovrw)) != 0) return rc;
  if(tmp->opt == ibs && atomic_load(&ngl) > 3) (atomic_store(&idxi, tmp->i), _gsetividx());  
  if(tmp->opt != ibs && (rc = _gsetivlocal(tmp)) != 0) return rc;
  if(_dfgetv(tmp, 0) > 1) { 
   struct itr_t *un = 0;
   iopt = (tmp->iv >> 32) > (tmp->iv & msk32) ? rgt : lft;
   if((rc = _itr_instant(&un)) != 0) return rc;
   struct evt_t *so = 0;
   if((rc = _algngetso__defc(tmp, &so)) != 0) return rc;
   if(so == 0) abort(); 
   int uopt = usetp;
   if((rc = _ubuild(tmp, so, &un, &uopt)) != 0) goto Break;
   if((rc = _ualgbuild(&un, iopt)) != 0) return rc;
   rc = _ialnglobal(un, iopt, so->i); /* [i] fall through*/
   Break:
   _itr_release(un);
   if(rc != 0) break;
  }
 }  
 return rc;
}

int evt_insset
(u32_t i, void **out [[gnu::unused]] /*debugging symbol*/) {
 int rc = 0;
 void *ins = 0;
 if((rc = _evt_insset(i, &ins)) != 0) return rc;
 if(out != 0) *out = ins;
 struct evt_t *tmp = 0; 
 if(ins == 0) {
  ins = evt_idxget();
  if((rc = evt_vcast(ins, &tmp)) != 0) return rc;
  tmp->opt = ibs;
  return (rc = evt_idxset(&ins, setp) != 0) ? erbk : rc;
 }
 if((rc = evt_vcast(ins, &tmp)) != 0) return rc;
 return _algninit(ins, tmp, i);
}

dh_api_e
static inline int _gsetivcore
(u32_t _dbg [[gnu::unused]] /*debugging symbol*/, void *ins, int pty /*priority*/) {
 int rc = 0;
 struct evt_t *tmp = 0, *lzy = 0;
 if((rc = evt_vcast(ins, &tmp)) != 0) return rc;
 u32_t i = 1;
 int opt = usetp;
 while(tmp != 0) {
  if((rc = ref_rdinto(tmp->eref, bck, &lzy, setp)) != 0) return rc;
  if(lzy == 0) {
   tmp->opt = ibs;
   break;
  }
  opt = tmp->opt = lzy->i > tmp->i ? lft : rgt;
  if((rc = ref_rdinto(tmp->eref, bck, &tmp, usetp)) != 0) return rc;
  if(tmp == 0) continue;
  u32_t iv = (opt == lft) ? (u32_t)(tmp->iv & msk32) : (u32_t)(tmp->iv >> 32); 
  if(opt == lft) {
   if(pty == ovrw) tmp->iv = (u64_t)i << 32 | iv;
   else if(pty == def) {
    if(i > (u32_t)(tmp->iv >> 32)) tmp->iv = (u64_t)i << 32 | iv;
   } else abort();
  } else if(opt == rgt) {
   if(pty == ovrw) tmp->iv = (u64_t)iv << 32 | i;
   else if(pty == def) {
    if(i > (u32_t)(tmp->iv & msk32)) tmp->iv = (u64_t)iv << 32 | i;
   } else abort();    
  }
  i++;
 } 
 return rc;
}  

int _evt_insset
(u32_t i, void **ins) {
 int rc = 0;
 bool isidx = 0;
 rc = _insset(i, ins, &isidx);  
 rc = (rc == enul) ? 0 : rc;
 if(rc != 0) return rc;
 if(!isidx && *ins == 0) return enul;
 if(isidx && *ins != 0) return epst;
 if(isidx) return rc;
 return _gsetivcore(i, *ins, ovrw);
}

dh_api_d
static inline int _idxfreset
(void **ins, bool *ismod, int opt) {
 int rc = 0;
 if((rc = evt_idxset(ins, opt)) != 0) return rc; 
 *ismod = true; 
 return rc;
}

dh_api_f
int _rswpopt
(struct evt_t *tma, struct evt_t *tmb, bool *ismod /*out*/, int opt) {
 int rc = 0,
 tmpo = tma->opt;
 if((tma->opt = tmb->opt) == ibs) 
  { if((rc = _idxfreset((void **)&tma, ismod, opt)) != 0) return rc; }
 if((tmb->opt = tmpo) == ibs) 
  { if((rc = _idxfreset((void **)&tmb, ismod, opt)) != 0) return rc; }
 return rc;
}

int _insset
(u32_t i, void **ins /*out*/, bool *isidx) {
 int rc = 0;
 void *_tmp = 0;
 if((rc = evt_insget(i, 0, &_tmp)) != enul) return epre; 
 if(atomic_load(&ngl) == 0) {
  *ins = evt_instant(i, &rc);
  if(rc != 0) return rc;
  if((rc = evt_idxset(ins, setp)) != 0) return rc;
  *isidx = true;
  return rc;
 } 
 if(_tmp == 0) return enul; 
 struct evt_t *tmp = 0;
 if((rc = evt_vcast(_tmp, &tmp)) != 0) return rc;
 void *_ins = evt_instant(i, &rc);
 if(rc != 0) return rc; 
 int opt = (i > tmp->i) ? rgt : lft;
 struct evt_t *tma = 0;
 if((rc = evt_vcast(_ins, &tma)) != 0) return rc;
 if((rc = ref_wrto(tmp->eref, opt, &tma)) != 0) return rc;
 if((rc = ref_wrto(tma->eref, bck, &tmp)) != 0) return rc;
 tma->opt = opt;
 if(ins != 0) *ins = (void *)tma;
 return rc;
}

dh_api_e
int _insget
(u32_t i, const void *idx, void **ins /*out, optional*/, void **_ins /*out*/) {
 int rc = 0;
 struct evt_t *tmp = 0, *lzy = 0;
 if((rc = evt_vcast(idx, &tmp)) != 0) return rc;
 if(i == tmp->i) {
  if(ins != 0) *ins = (void *)tmp;
  return rc; 
 } else lzy = tmp;
 while(tmp != 0) {
  if(i > tmp->i) 
   { if((rc = ref_rdinto(tmp->eref, rgt, &tmp, usetp)) != 0) break; }
  else if(i < tmp->i) 
   { if((rc = ref_rdinto(tmp->eref, lft, &tmp, usetp)) != 0) break; }
  else {
   if(ins != 0) *ins = (void *)tmp;
   break;
  }
  if(tmp != 0) lzy = tmp;
 }
 if(_ins != 0) if(tmp == 0) *_ins = lzy;
 return (tmp == 0 && rc == 0) ? enul : rc;
}

static _Atomic(void *)idxgl = 0 ;

dh_api_a
int evt_idxset
(void **ins, int opt) {
 if(atomic_load(&idxgl) != 0 && opt == setp) return epre;
 int rc = 0;
 if((rc = evt_vcast(*ins, 0)) != 0) return rc;
 (atomic_store(&idxgl, *ins), *ins = 0);
 return rc;
} 

void *evt_idxget(void) {
 void *ins = 0;
 while(atomic_load(&ngl) > 0 && ins == 0) ins = atomic_load(&idxgl);
 if(ins != 0) atomic_store(&idxgl, 0);
 return ins;
}

dh_api_a
int _idxsqsrtupd
(const void *ins, sintofn_t fnc /*optional*/, int opt [[gnu::unused]] /*debugging symbol*/) {
 struct evt_t *tmp = 0, *tma = 0, *so = 0, *lzy = 0;
 int rc = 0;
 if((rc = evt_vcast(ins, &tmp)) != 0) return rc;
 u32_t i = 1; 
 while(tmp != 0) {
  if((rc = ref_rdinto(tmp->eref, lft, &tma, usetp)) != 0) return rc;
  if(tma == 0 || tma->rds) { 
   if(i == 1) so = tmp;
   if(lzy != 0) if((rc = ref_wrto(lzy->eref, snx, &tmp)) != 0) return rc;
   lzy = tmp;
   tmp->rds = true;
   struct evt_t *prs = tmp;
   if((rc = ref_rdinto(tmp->eref, rgt, &tmp, usetp)) != 0) return rc;
   if(tmp == 0) tmp = prs;
   struct evt_t *val = 0; /* [i] defensive*/
   while(tmp != 0 && tmp->rds) 
    { if((rc = ref_rdinto(tmp->eref, bck, &tmp, usetp)) != 0) return rc; }
   if(tmp == 0) {
    (tmp = so, tmp->rds = 0);
    while(tmp != 0) {
     if(val != 0) {
      if(val->i >= tmp->i) {
       struct evt_t *_lzy = 0;  
       if((rc = ref_wrto(val->eref, snx, &_lzy)) != 0) return rc;
       goto Break;
      }
     }
     val = tmp;
     if((rc = ref_rdinto(tmp->eref, snx, &tmp, usetp)) != 0) return rc;
     if(tmp != 0) tmp->rds = 0;
     else {
     }
    }
   }
   i++;
  } else if((rc = ref_rdinto(tmp->eref, lft, &tmp, usetp)) != 0) return rc;
 }
 Break:
 return (fnc == 0) ? rc : fnc((const void *)so);
}

#ifdef _itrMod

dh_api_i  
void _itr_release(struct itr_t *ins) {
 if(ins->_buf != 0) free(ins->_buf);
 free(ins);
}

dh_api_i  
void _itr_drelease(struct itr_t *ins) {
 struct itr_t *tmp = 0;
 for(size_t i = 0; i < ins->_n; i+=adl) {
  memcpy(&tmp, &ins->_buf[i], adl);
  if(tmp != 0) _itr_release(tmp);
 }
 _itr_release(ins);
}

dh_api_a
int _itr_instant(struct itr_t **ins /*out*/) {
 *ins = (struct itr_t *)malloc(sizeof(struct itr_t));
 if(*ins == 0) return ealc;
 ((*ins)->_buf = 0, (*ins)->_n = 0);
 return 0; 
}

dh_api_d  
int _itr_instantp
(struct itr_t **ins /*out*/, struct itr_t **_ins /*out*/) {
 int rc = 0;
 if((rc = _itr_instant(ins)) != 0) return rc;
 if(((*_ins)->_buf = utl_objpush((void *)ins, &(*_ins)->_n, (*_ins)->_buf)) == 0) rc = ealc;
 return rc;
}

#endif

dh_api_a 
static inline int _sortcbk(const void *ins, ...) {
 int rc = 0;
 struct evt_t *evt = 0;
 if((rc = evt_vcast(ins, &evt)) != 0) return rc;
 va_list args;
 va_start(args, ins);
 struct itr_t *s = va_arg(args, struct itr_t *);
 va_end(args);
 u8_t *_buf = 0;
 if((_buf = utl_objpush((void *)&evt, &s->_n, atomic_load(&_bufgl))) == 0)
  return ealc;
 atomic_store(&_bufgl, _buf);
 return rc;
} 

dh_api_a 
int _idxrelease(void *idx) { 
 int rc = 0;
 struct itr_t s = {._n = 0, ._buf = 0};
 atomic_store(&_bufgl, s._buf); 
 if((rc = _idxssort(idx, &s, _sortcbk)) != 0) return rc;
 size_t i = 0;
 struct evt_t *tmp = 0;
 s._buf = atomic_load(&_bufgl);
 while(i < s._n) {
  memcpy(&tmp, &s._buf[i], adl);
  if(tmp != 0) rc = evt_release((void *)tmp);
  if(rc != 0) return ibs;
  i+=adl;  
 }
 if(s._buf != 0) free(s._buf);
 if(atomic_load(&ngl) !=  0) abort();
 return rc;
}

dh_api_a 
int _idxssort
(const void *idx, struct itr_t *_s /*internal, optional*/, sintofn_t fnc) {
 if(fnc == 0) return earg;
 struct evt_t *tmp = 0;
 int rc = 0;
 if((rc = evt_vcast(idx, &tmp)) != 0) goto Break;
 u8_t *buf = 0;
 size_t n = 0, i = 0;
 while(1) { 
  if((rc = fnc((void *)tmp, _s) != 0)) break;
  buf = ref_idxspush(tmp->eref, buf, &n, &rc);
  if(rc != 0) goto Break;
  memcpy(&tmp, &buf[i], adl);
  while(tmp == 0) {
   i+=adl;  
   if(i >= n) goto Break;
   memcpy(&tmp, &buf[i], adl);   
  }
  i+=adl;    
 }
 Break:
 if(n != i) rc = epst;
 if(buf != 0) free(buf);
 return rc;
}

dh_api_a 
int evt_vcast
(const void *ins, struct evt_t **evt /*out, optional*/) {
 if((uintptr_t)ins % alignof(struct evt_t) != 0) return ealn;
 struct evt_t *tmp = (struct evt_t *)ins;
 if(tmp->eref == 0) return enul;
 if(evt != 0) *evt = tmp;
 return ref_vcast(tmp->eref, 0);
}

static inline u32_t evt_sig32swp(u32_t sig) {
 u32_t swp = 0;
 for(u32_t i = 0; i < 4; i++) {
  u32_t ii = (i * 8);
  u32_t tmp = (u32_t)(sig >> ii);
  swp |= (u32_t)(tmp << (24 - ii));
 }
 return swp;
}

dh_api_a 
u32_t evt_sig32
(const u8_t *nme, int opt) {
 static const u32_t pm = 0x01000193;
 u32_t bs = 0x811C9DC5;
 u8_t c = 0;
 while((c = *nme++)) bs = (pm * (bs ^ c));
 return (opt == bigend) ? evt_sig32swp(bs) : bs;
}

dh_api_a 
int evt_release(void *ins) {
 struct evt_t *evt = 0;
 int rc = 0;
 if((rc = evt_vcast(ins, &evt)) != 0) return rc;
 rc = ref_release(evt->eref); /* [i] fall through*/
 _itr_drelease(evt->dsc);
 free(evt);
 if(rc == 0) atomic_fetch_sub(&ngl, 1);
 return rc;
}

dh_api_e
void *evt_instant
(u32_t sig, int *rc /*out*/) {
 struct evt_t *tmp = (struct evt_t *)malloc(sizeof(struct evt_t));
 if(tmp == 0) {
  *rc = ealc;
  return 0;
 }
 (tmp->i = sig, tmp->iv = 0, tmp->opt = uset, tmp->rds = 0);
 if((*rc = _itr_instant(&tmp->dsc)) != 0) return 0;
 for(size_t i = 0; i < dscN; i++) {
  struct itr_t *_tmp = 0;
  if((*rc = _itr_instantp(&_tmp, &tmp->dsc)) != 0) return 0;
 }
 void *ref = 0;
 if((*rc = ref_instant(&ref)) != 0) goto Break;
 tmp->eref = ref;
 atomic_fetch_add(&ngl, 1);
 return (void *)tmp;
 Break:
 *rc = evt_release(tmp);
 if(*rc != 0) *rc = erbk;
 return 0;
}
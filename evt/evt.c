#include <stdarg.h>
#include <stdio.h>

#include "evt.h"
#include "../core/_evt.h"
#include "../ref/ref.h"
#include "../utl/utl.h"

int evt_insget
(u32_t i, void **ins /*out, optional*/, ...) {
 void *idx = 0;
 if((idx = evt_idxget()) == 0) return enul;
 int rc = 0, _rc = 0;
 va_list args;
 va_start(args, ins);
 rc = _insget(i, idx, ins, va_arg(args, void **));
 va_end(args); 
 if((_rc = evt_idxset(&idx, setp)) != 0) _rc = erbk;
 return (rc == 0) ? _rc : rc;    
}

int evt_idxsqsrtupd(sintofn_t func /*optional*/) {
 void *idx = evt_idxget();
 int rc = 0, _rc = 0;
 rc = _idxsqsrtupd(idx, func, setp);
 if((_rc = evt_idxset(&idx, setp)) != 0) _rc = erbk;
 return (rc == 0) ? _rc : rc;  
}

int evt_idxssort
(struct itr_t *_srt /*internal, optional*/, sintofn_t func) {
 void *idx = evt_idxget();
 int rc = 0, tmp = 0;
 rc = _idxssort(idx, _srt, func);
 if((tmp = evt_idxset(&idx, setp)) != 0) tmp = erbk;
 return (rc == 0) ? tmp : rc;
}

int evt_idxrelease(void) { 
 void *ins = evt_idxget();
 if(ins == 0) return dfer;
 return _idxrelease(ins); 
}
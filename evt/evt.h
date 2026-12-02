#ifndef EVT_H
#define EVT_H

#include "../core/_evt.h"

int evt_insget(u32_t, void ** /*out, optional*/, ...);

int evt_idxsqsrtupd(sintofn_t /*optional*/);

int evt_idxssort(struct itr_t */*internal, optional*/, sintofn_t);

int evt_idxrelease(void);

#endif
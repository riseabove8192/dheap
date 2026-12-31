#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "../utl/utl.h"
#include "../evt/evt.h"

void rassert
(int has, int wts) {
 if(has != wts) {
  printf(" [!] wants %d has %d\n", wts, has);
  abort();
 }
} 

void tst_idxauto
(size_t n, size_t _n, size_t N) {
 int rc = 0;
 u32_t ran = 0;
 u32_t cn = 0;
 for(size_t ni = 0; ni < N; ni++) {
  size_t i = 0;
  for(i = 0; i < n; i++) {
   printf("-------------\n");
   size_t ii = 0;
   for(ii = 0; ii < _n; ii++) {
    ran = (u32_t)arc4random_uniform(_n);
    if(ran == 0) continue;
    rc = evt_insset(ran, 0);
    if(rc == epre) continue;
    rassert(rc, 0);
    cn++;
   }
   printf(" [i] insset(ing) %d ", cn);
   cn = 0;
   for(size_t ii = 0; ii < _n; ii++) {
    ran = (u32_t)arc4random_uniform(_n); 
    if(ran == 0) continue;
    void *ins = 0;
    rc = evt_insget(ran, &ins);
    if(rc == enul) continue;
    else if (rc != 0) abort();
    if(rc != 0) rassert(rc, rc == 0);      
    bool st = 0;
    rc = evt_insuset(ran, &st);
    if(rc == enul) rc = 0;
    rassert(rc, 0);          
    if(st) cn++;
   }
   printf(" insuset(ing) %d ", cn);
   cn = 0;
   for(ii = 0; ii < _n; ii++) {
    ran = (u32_t)arc4random_uniform(_n);
    if(ran == 0) continue;
    rc = evt_insset(ran, 0);
    if(rc == epre) continue;
    rassert(rc, 0);
    cn++;
   }
   printf(" insset(ing) %d\n", cn);
   cn = 0;
   evt_idxrelease();
  }
 }
}



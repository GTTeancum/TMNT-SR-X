#ifndef MARVEL_FIRST_LOGO_RETAINED_SCOPE_H
#define MARVEL_FIRST_LOGO_RETAINED_SCOPE_H
#include <stdbool.h>
#include <stdint.h>
/* Scalar branch only after actual source context/cache/item identity proof.
   Actual worker TLS or real joined main-thread scope; no cross-worker read. */
static inline bool marvel_first_logo_retained_scope(bool worker_alive,uint64_t worker,uint64_t expected_worker,bool actual_loader,bool first_marker,bool any_marker,unsigned next,bool actual_main,bool loaded){
 if(worker_alive)return worker&&worker==expected_worker&&actual_loader&&first_marker&&any_marker&&!next;
 return !worker&&actual_main&&!any_marker&&next==1&&loaded;
}
#endif

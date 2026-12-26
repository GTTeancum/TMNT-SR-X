#ifndef MARVEL_INITIAL_RETAINED_MAIN_VISIT_H
#define MARVEL_INITIAL_RETAINED_MAIN_VISIT_H
#include <stdbool.h>
#include <stdint.h>
/* Arithmetic of actual source fixed visit proof, not source action.
 * Same fixed that attached Main uses last boot visit; later fixed uses
 * actual postboot loader and dispatch visit. Distinct scopes. */
static inline bool marvel_initial_retained_main_visit(uint64_t visit,uint64_t app_context,uint64_t app_dispatch,uint64_t boot_visit,uint64_t loader_visit){
 return visit&&app_context==visit&&
   ((!loader_visit&&boot_visit==visit&&app_dispatch<visit)||
    (loader_visit==visit&&app_dispatch==visit&&boot_visit<visit));
}
#endif

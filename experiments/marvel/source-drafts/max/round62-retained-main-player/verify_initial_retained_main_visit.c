#include "marvel_initial_retained_main_visit.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 assert(marvel_initial_retained_main_visit(10,10,0,10,0));
 assert(marvel_initial_retained_main_visit(11,11,11,10,11));
 assert(!marvel_initial_retained_main_visit(0,0,0,0,0));
 assert(!marvel_initial_retained_main_visit(10,9,0,10,0));
 assert(!marvel_initial_retained_main_visit(10,10,10,10,0));
 assert(!marvel_initial_retained_main_visit(10,10,0,9,0));
 assert(!marvel_initial_retained_main_visit(10,10,0,11,0));
 assert(!marvel_initial_retained_main_visit(11,11,10,10,11));
 assert(!marvel_initial_retained_main_visit(11,11,11,11,11));
 assert(!marvel_initial_retained_main_visit(11,11,11,12,11));
 assert(!marvel_initial_retained_main_visit(11,11,11,10,10));
 assert(!marvel_initial_retained_main_visit(11,11,11,10,12));
 puts("actual source fixed-visit arithmetic 2 positive/10 negative PASS (no source action)");
 return 0;
}

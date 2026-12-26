#include "marvel_retained_main_clear_guard.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 const uint8_t black[4]={0,0,0,255},white[4]={255,255,255,255},transparent[4]={0,0,0,0};
 assert(marvel_retained_main_clear_guard(9,9,7,1,1,1,0,0,0,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(0,9,7,1,1,1,0,0,0,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(8,9,7,1,1,1,0,0,0,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,0,1,1,1,0,0,0,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,0,1,1,0,0,0,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,0,1,0,0,0,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,0,0,0,0,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,1,1,0,0,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,1,0,1,0,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,1,0,0,1,5,0,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,1,0,0,0,4,0,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,1,0,0,0,5,1,0,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,1,0,0,0,5,0,1,black));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,1,0,0,0,5,0,0,white));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,1,0,0,0,5,0,0,transparent));
 assert(!marvel_retained_main_clear_guard(9,9,7,1,1,1,0,0,0,5,0,0,0));
 puts("retained original Main source clear scalar guard 1 positive /15 negative PASS");
}

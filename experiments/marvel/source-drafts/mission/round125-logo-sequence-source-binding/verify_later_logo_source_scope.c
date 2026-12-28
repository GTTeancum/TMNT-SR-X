#include "marvel_later_logo_source_scope.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 assert(marvel_later_logo_begin_scope(1,1,1,false,false,false,false,false));
 assert(marvel_later_logo_begin_scope(2,2,2,true,false,false,false,false));
 assert(!marvel_later_logo_begin_scope(2,1,2,true,false,false,false,false));
 assert(!marvel_later_logo_begin_scope(1,1,0,false,false,false,false,false));
 assert(!marvel_later_logo_begin_scope(0,0,0,false,false,false,false,false));
 assert(!marvel_later_logo_begin_scope(1,1,1,true,false,false,false,false));
 assert(!marvel_later_logo_begin_scope(2,2,2,false,false,false,false,false));
 assert(!marvel_later_logo_begin_scope(2,2,2,true,true,false,false,false));
 assert(!marvel_later_logo_begin_scope(1,1,1,false,false,true,false,false));
 assert(!marvel_later_logo_begin_scope(1,1,1,false,false,false,true,false));
 assert(!marvel_later_logo_begin_scope(1,1,1,false,false,false,false,true));
 assert(marvel_second_logo_retained_phase(1,1,1,true,false));
 assert(marvel_second_logo_retained_phase(2,-1,1,false,false));
 assert(marvel_second_logo_retained_phase(3,-1,2,false,true));
 assert(!marvel_second_logo_retained_phase(1,1,0,true,false));
 assert(!marvel_second_logo_retained_phase(1,1,1,false,false));
 assert(!marvel_second_logo_retained_phase(2,1,1,false,false));
 assert(!marvel_second_logo_retained_phase(3,-1,2,false,false));
 puts("PASS later source phase scalar 5+13-; no physical source or guest proof");return 0;
}

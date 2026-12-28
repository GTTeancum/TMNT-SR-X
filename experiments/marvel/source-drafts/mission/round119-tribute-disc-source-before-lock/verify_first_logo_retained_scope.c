#include "marvel_first_logo_retained_scope.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 assert(marvel_first_logo_retained_scope(true,17,17,true,true,true,0,false,false));
 assert(marvel_first_logo_retained_scope(false,0,17,false,false,false,1,true,true));
 assert(!marvel_first_logo_retained_scope(true,18,17,true,true,true,0,false,false));
 assert(!marvel_first_logo_retained_scope(true,0,0,true,true,true,0,false,false));
 assert(!marvel_first_logo_retained_scope(true,17,17,false,true,true,0,false,false));
 assert(!marvel_first_logo_retained_scope(true,17,17,true,false,true,0,false,false));
 assert(!marvel_first_logo_retained_scope(true,17,17,true,true,false,0,false,false));
 assert(!marvel_first_logo_retained_scope(true,17,17,true,true,true,1,false,false));
 assert(!marvel_first_logo_retained_scope(false,17,17,false,false,false,1,true,true));
 assert(!marvel_first_logo_retained_scope(false,0,17,false,false,false,1,false,true));
 assert(!marvel_first_logo_retained_scope(false,0,17,false,false,true,1,true,true));
 assert(!marvel_first_logo_retained_scope(false,0,17,false,false,false,0,true,true));
 assert(!marvel_first_logo_retained_scope(false,0,17,false,false,false,2,true,true));
 assert(!marvel_first_logo_retained_scope(false,0,17,false,false,false,1,true,false));
 puts("PASS scope scalar 2+12-, no physical proof");return 0;
}

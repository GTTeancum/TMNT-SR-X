#include "marvel_logo_retirement_frame_scope.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 assert(marvel_logo_retirement_frame_scope(9,95,95,9,93,9,true,false,false));
 assert(marvel_logo_retirement_frame_scope(9,95,95,9,95,9,true,false,false));
 assert(!marvel_logo_retirement_frame_scope(0,95,95,9,93,9,true,false,false));
 assert(!marvel_logo_retirement_frame_scope(9,0,95,9,93,9,true,false,false));
 assert(!marvel_logo_retirement_frame_scope(9,94,95,9,93,9,true,false,false));
 assert(!marvel_logo_retirement_frame_scope(9,95,95,8,93,9,true,false,false));
 assert(!marvel_logo_retirement_frame_scope(9,95,95,9,0,9,true,false,false));
 assert(!marvel_logo_retirement_frame_scope(9,95,95,9,96,9,true,false,false));
 assert(!marvel_logo_retirement_frame_scope(9,95,95,9,93,8,true,false,false));
 assert(!marvel_logo_retirement_frame_scope(9,95,95,9,93,9,false,false,false));
 assert(!marvel_logo_retirement_frame_scope(9,95,95,9,93,9,true,true,false));
 assert(!marvel_logo_retirement_frame_scope(9,95,95,9,93,9,true,false,true));
 puts("PASS prior actual frame scope scalar 2+10-; no physical proof");return 0;
}

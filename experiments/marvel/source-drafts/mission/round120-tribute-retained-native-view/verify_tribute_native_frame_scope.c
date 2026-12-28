#include "marvel_tribute_native_frame_scope.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 uint32_t f=99;
 for(int i=0;i<21;i++){assert(marvel_tribute_native_frame_scope(1,21,0,0,21,i,&f)&&f==(unsigned)i);}
 assert(!marvel_tribute_native_frame_scope(2,21,0,0,21,0,&f));
 assert(!marvel_tribute_native_frame_scope(1,20,0,0,21,0,&f));
 assert(!marvel_tribute_native_frame_scope(1,21,1,0,21,0,&f));
 assert(!marvel_tribute_native_frame_scope(1,21,0,1,21,0,&f));
 assert(!marvel_tribute_native_frame_scope(1,21,0,0,20,0,&f));
 assert(!marvel_tribute_native_frame_scope(1,21,0,0,21,-1,&f));
 assert(!marvel_tribute_native_frame_scope(1,21,0,0,21,21,&f));
 assert(!marvel_tribute_native_frame_scope(1,21,0,0,21,0,0));
 puts("PASS source frame scalar 21+8-; no native derivative or draw proof");return 0;
}

#include "marvel_original_product_message_system.h"
#include <assert.h>
#include <stdio.h>
#define H(a,r,t,la,lr,i) marvel_original_title_notice_history_valid(a,r,t,la,lr,i)
int main(void){
 /* Pure native receipt arithmetic fixture only; no Player or source
  * message dispatch, no input, no roster or consent. */
 assert(H(0,0,0,0,0,false));
 assert(H(1,0,0,100,0,true));assert(H(1,1,0,100,100,true));
 assert(H(2,1,1,200,100,false));assert(H(2,2,1,200,200,false));
 assert(H(3,2,2,300,200,false));assert(H(3,3,2,300,300,false));
 assert(H(1,0,1,101,0,false));assert(H(1,1,1,101,101,false));assert(H(2,1,2,210,101,false));
 assert(!H(0,0,0,1,0,false));assert(!H(1,0,0,100,10,true));
 assert(!H(1,0,0,100,0,false));assert(!H(1,1,0,100,99,true));
 assert(!H(2,0,1,200,0,false));assert(!H(2,1,0,200,100,true));
 assert(!H(3,2,4,300,200,false));assert(!H(1,2,1,100,100,false));
 assert(!H(2,1,1,200,200,false));assert(!H(2,2,1,200,300,false));
 puts("repeat title notice source receipt arithmetic 10 accepted / 10 rejected, no source dispatch or real input PASS");
}

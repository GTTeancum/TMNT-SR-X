/* HOST ONLY original #20019 formula and exact retained Main value gate. */
#include "marvel_retained_main_network_loading_guard.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 for(unsigned s=0;s<8;s++)for(unsigned d=0;d<2;d++)for(unsigned w=0;w<2;w++)
  assert(marvel_original_context_loading_value(d,w,s)==(d||w||(s!=3&&s!=5)));
 bool out=true;
 assert(marvel_retained_main_network_loading_guard(true,true,true,false,false,false,5,false,&out)&&!out);
 out=true;
 assert(!marvel_retained_main_network_loading_guard(false,true,true,false,false,false,5,false,&out)&&out);
 assert(!marvel_retained_main_network_loading_guard(true,false,true,false,false,false,5,false,&out)&&out);
 assert(!marvel_retained_main_network_loading_guard(true,true,false,false,false,false,5,false,&out)&&out);
 assert(!marvel_retained_main_network_loading_guard(true,true,true,true,false,false,5,false,&out)&&out);
 assert(!marvel_retained_main_network_loading_guard(true,true,true,false,true,false,5,true,&out)&&out);
 assert(!marvel_retained_main_network_loading_guard(true,true,true,false,false,true,5,true,&out)&&out);
 assert(!marvel_retained_main_network_loading_guard(true,true,true,false,false,false,3,false,&out)&&out);
 assert(!marvel_retained_main_network_loading_guard(true,true,true,false,false,false,4,true,&out)&&out);
 assert(!marvel_retained_main_network_loading_guard(true,true,true,false,false,false,5,true,&out)&&out);
 assert(!marvel_retained_main_network_loading_guard(true,true,true,false,false,false,5,false,NULL));
 puts("HOST only: original Loading 32-field truth table, one exact retained Main case/ten negatives. No network action or source runtime.");
 return 0;
}

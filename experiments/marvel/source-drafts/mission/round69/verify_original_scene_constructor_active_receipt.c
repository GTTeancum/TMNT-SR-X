/* HOST ONLY pure value guard; no real room, Add, Active write or runtime. */
#include "marvel_scene_constructor_active_receipt.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 int a=0,b=0;
 assert(marvel_scene_constructor_active_receipt(1,7,&a,&a,7));
 assert(!marvel_scene_constructor_active_receipt(0,7,&a,&a,7));
 assert(!marvel_scene_constructor_active_receipt(2,7,&a,&a,7));
 assert(!marvel_scene_constructor_active_receipt(1,99,&a,&a,7));
 assert(!marvel_scene_constructor_active_receipt(1,0,&a,&a,0));
 assert(!marvel_scene_constructor_active_receipt(1,7,&b,&a,7));
 assert(!marvel_scene_constructor_active_receipt(1,7,&a,&b,7));
 assert(!marvel_scene_constructor_active_receipt(1,7,NULL,&a,7));
 assert(!marvel_scene_constructor_active_receipt(1,7,NULL,NULL,7));
 puts("HOST only: exact once actual constructor Active reference/generation receipt, eight negatives; no source scene or store.");
 return 0;
}

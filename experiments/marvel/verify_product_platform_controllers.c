/* Host source-order fixture, no device or selected participant, no consent. */
#include "marvel_product_platform_controllers.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T{bool ready;unsigned aliases,add_calls,visits;int32_t type;uint64_t instance;size_t locals;}T;
static bool paris(void*u,uint64_t x){return u&&x==1;}
static bool reached(void*u,MarvelPlatformControllerCaller c,uint64_t v){T*t=u;return c<=MARVEL_PLATFORM_UPDATE&&v==++t->visits;}
static bool ready(void*u,bool*b){*b=((T*)u)->ready;return true;}
static bool pad(void*u,int32_t*t,uint64_t*id){T*f=u;*t=f->type;*id=f->instance;return true;}
static bool local(void*u,size_t*n){*n=((T*)u)->locals;return true;}
static bool add(void*u,int32_t t,uint64_t instance,bool initial,uint64_t*p){
 T*f=u;assert(initial);assert((f->type<0&&t==6&&!instance)||(f->type==t&&f->instance==instance));
 ++f->add_calls;*p=11;return true;}
static bool owns(void*u,uint64_t p,int32_t t,uint64_t i){return u&&p==11&&((t==6&&!i)||(t==1&&i==7));}
static bool mod(void*u,const char*k,const char*v){T*t=u;assert(k&&v&&!strcmp(v,"playermoveanalog"));++t->aliases;return true;}
static bool ownsmod(void*u,const char*k,const char*v){return ((T*)u)->aliases&&k&&v&&!strcmp(v,"playermoveanalog");}
int main(void){
 T t={.type=-1};MarvelProductPlatformController c={0};
 MarvelProductPlatformControllerOps op={&t,paris,reached,ready,pad,local,add,owns,mod,ownsmod};
 assert(marvel_product_platform_controller_prepare(&c,&op,1));
 assert(marvel_product_platform_controller_visit(&c,MARVEL_PLATFORM_INITIALIZE,1)&&c.input_retry==80&&!c.initialized);
 t.ready=true;
 for(uint64_t i=2;i<=81;i++)assert(marvel_product_platform_controller_visit(&c,MARVEL_PLATFORM_UPDATE,i)&&c.input_retry==81-(int)i&&!c.initialized&&!t.add_calls);
 assert(marvel_product_platform_controller_visit(&c,MARVEL_PLATFORM_UPDATE,82)&&c.initial_type==6&&!c.initial_instance&&t.add_calls==1&&t.aliases==8);
 assert(marvel_product_platform_controller_ready(&c));
 assert(marvel_product_platform_controller_visit(&c,MARVEL_PLATFORM_UPDATE,83)&&t.add_calls==1);
 T attached={.ready=true,.type=1,.instance=7};op.ctx=&attached;c=(MarvelProductPlatformController){0};
 assert(marvel_product_platform_controller_prepare(&c,&op,1));
 assert(marvel_product_platform_controller_visit(&c,MARVEL_PLATFORM_INITIALIZE,1)&&c.initial_type==1&&c.initial_instance==7&&c.input_retry==80&&attached.add_calls==1);
 T existing={.ready=true,.type=-1,.locals=1};op.ctx=&existing;c=(MarvelProductPlatformController){0};
 assert(marvel_product_platform_controller_prepare(&c,&op,1));
 assert(marvel_product_platform_controller_visit(&c,MARVEL_PLATFORM_INITIALIZE,1)&&!existing.add_calls&&existing.aliases==8&&marvel_product_platform_controller_ready(&c));
 puts("source 80 retries, original fallback/real-controller/existing-local branches and eight alias registrations PASS (host fixture)");return 0;
}

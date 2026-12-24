/* Host contract fixture only: actual source eight factory identities, native
 * owner registration/cache semantics, no original actor or source parse claim. */
#include "marvel_product_animation_message_owner.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
typedef struct Data{unsigned refs,type;} Data;
typedef struct Fixture{unsigned regs,constructs,lock,allocated;} Fixture;
static bool visit(void*u,uint64_t id){return u&&id==11;}
static bool reg(void*u,uint64_t id,const MarvelProductAnimationMessageClass*c,uint64_t*out){
 Fixture*f=u;assert(id==11&&c->source_type==(int32_t)f->regs&&strstr(c->source_class,"AnimationMessageData"));*out=100+(f->regs++);return true;
}
static bool owns(void*u,uint64_t id,const MarvelProductAnimationMessageClass*c,uint64_t v){Fixture*f=u;return id==11&&c->source_type>=0&&(unsigned)c->source_type<f->regs&&v==100+(unsigned)c->source_type;}
static bool lock(void*u,uint64_t id){Fixture*f=u;assert(id==11&&f->lock==0);f->lock++;return true;}
static bool unlock(void*u,uint64_t id){Fixture*f=u;assert(id==11&&f->lock==1);f->lock--;return true;}
static bool ctor(void*u,uint64_t id,const MarvelProductAnimationMessageClass*c,uint64_t factory,const char*v,void**out){
 Fixture*f=u;assert(!f->lock&&owns(u,id,c,factory)&&v);Data*d=malloc(sizeof(*d));assert(d);*d=(Data){1,(unsigned)c->source_type};f->constructs++;f->allocated++;*out=d;return true;
}
static bool retain(void*u,void*p){Data*d=p;assert(u&&d&&d->refs);d->refs++;return true;}
static void release(void*u,void*p){Fixture*f=u;Data*d=p;assert(d&&d->refs);if(!--d->refs){free(d);f->allocated--;}}
int main(void){
 Fixture f={0};MarvelProductAnimationMessageOwner m={0};MarvelProductAnimationMessageOwnerOps o={&f,visit,reg,owns,lock,unlock,ctor,retain,release};
 assert(marvel_product_animation_message_init(&m,&o,11)&&f.regs==8);void*a=0,*b=0,*c=0;
 assert(marvel_product_animation_message_get(&m,8,"x",&a)&&!a&&!f.constructs);
 assert(marvel_product_animation_message_get(&m,0,"A:B",&a)&&a&&f.constructs==1);
 assert(marvel_product_animation_message_get(&m,0,"A:B",&b)&&a==b&&f.constructs==1);
 assert(marvel_product_animation_message_get(&m,1,"A:B",&c)&&c!=a&&f.constructs==2);
 assert(marvel_product_animation_message_clear(&m)&&m.count==0&&f.allocated==2);
 release(&f,a);release(&f,b);release(&f,c);assert(f.allocated==0);
 free(m.cache);puts("host fixture: eight exact source factory roles, unknown ID null, cache key type+raw value, stable retained lookup and native clear semantics PASS");return 0;
}

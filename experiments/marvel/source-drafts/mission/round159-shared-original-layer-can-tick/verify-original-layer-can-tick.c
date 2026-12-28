#include "marvel_original_layer_can_tick.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

typedef struct Fixture {
    MarvelOriginalLayerTickRef actual;
    unsigned bits,used,failed_at,revoke_at;
    unsigned calls[5];
    bool authorized;
} Fixture;
static bool owns(void *ctx,const MarvelOriginalLayerTickRef *r)
{
    Fixture *f=ctx;const MarvelOriginalLayerTickRef *a=&f->actual;
    return f->authorized&&r->layer==a->layer&&r->layer_lifetime==a->layer_lifetime&&
        r->scene==a->scene&&r->scene_lifetime==a->scene_lifetime&&
        r->ready_backing==a->ready_backing&&r->actor==a->actor&&r->actor_lifetime==a->actor_lifetime;
}
static bool read_value(void *ctx,const MarvelOriginalLayerTickRef *r,bool *out,unsigned n)
{
    Fixture *f=ctx;assert(owns(ctx,r)&&f->used<5u);f->calls[f->used++]=n;
    if(f->revoke_at==f->used)f->authorized=false;
    if(f->failed_at==f->used)return false;
    *out=(f->bits&(1u<<n))!=0u;return true;
}
#define READ(name,n) static bool name(void *c,const MarvelOriginalLayerTickRef *r,bool *v){return read_value(c,r,v,n);}
READ(active,0)
READ(ready,1)
READ(not_ready,2)
READ(should_tick,3)
READ(should_process,4)
static unsigned expected(unsigned bits,unsigned order[5],bool *result)
{
    unsigned n=0;order[n++]=0;
    *result=false;
    if(!(bits&1u))return n;
    order[n++]=1;
    if(!(bits&2u)){
        order[n++]=2;
        if(!(bits&4u))return n;
    }
    order[n++]=3;
    if(!(bits&8u))return n;
    order[n++]=4;*result=(bits&16u)!=0u;return n;
}
static MarvelOriginalLayerTickOps ops(Fixture *f)
{
    return (MarvelOriginalLayerTickOps){f,owns,active,ready,not_ready,should_tick,should_process};
}
int main(void)
{
    int layer,scene,field,actor,other;
    MarvelOriginalLayerTickRef ref={&layer,1,&scene,2,&field,&actor,3};
    unsigned passed=0;
    for(unsigned bits=0;bits<32u;++bits){
        unsigned order[5];bool want;unsigned n=expected(bits,order,&want);
        Fixture f={.actual=ref,.bits=bits,.authorized=true};MarvelOriginalLayerTickOps o=ops(&f);
        bool got=!want;
        assert(marvel_original_layer_can_tick(&ref,&o,&got)==MARVEL_ORIGINAL_LAYER_TICK_RETURNED);
        assert(got==want&&f.used==n&&!memcmp(f.calls,order,n*sizeof(unsigned)));++passed;
        for(unsigned i=1;i<=n;++i){
            f=(Fixture){.actual=ref,.bits=bits,.authorized=true,.failed_at=i};got=!want;
            assert(marvel_original_layer_can_tick(&ref,&o,&got)==MARVEL_ORIGINAL_LAYER_TICK_INCOMPLETE);
            assert(got!=want&&f.used==i&&!memcmp(f.calls,order,i*sizeof(unsigned)));++passed;
            f=(Fixture){.actual=ref,.bits=bits,.authorized=true,.revoke_at=i};got=!want;
            assert(marvel_original_layer_can_tick(&ref,&o,&got)==MARVEL_ORIGINAL_LAYER_TICK_INCOMPLETE);
            assert(got!=want&&f.used==i&&!memcmp(f.calls,order,i*sizeof(unsigned)));++passed;
        }
    }
    Fixture f={.actual=ref,.authorized=true};MarvelOriginalLayerTickOps o=ops(&f);bool got=true;
    o.scene_ready=NULL;
    assert(marvel_original_layer_can_tick(&ref,&o,&got)==MARVEL_ORIGINAL_LAYER_TICK_RETURNED);
    assert(!got&&f.used==1u);++passed;
    f.used=0;f.bits=1;got=true;
    assert(marvel_original_layer_can_tick(&ref,&o,&got)==MARVEL_ORIGINAL_LAYER_TICK_INCOMPLETE);
    assert(got&&f.used==1u);++passed;
    f.used=0;MarvelOriginalLayerTickRef bad=ref;bad.actor=&other;
    assert(marvel_original_layer_can_tick(&bad,&o,&got)==MARVEL_ORIGINAL_LAYER_TICK_UNAVAILABLE);
    assert(got&&!f.used);++passed;
    bad=ref;bad.scene_lifetime++;
    assert(marvel_original_layer_can_tick(&bad,&o,&got)==MARVEL_ORIGINAL_LAYER_TICK_UNAVAILABLE);
    assert(got&&!f.used);++passed;
    bad=ref;bad.ready_backing=&other;
    assert(marvel_original_layer_can_tick(&bad,&o,&got)==MARVEL_ORIGINAL_LAYER_TICK_UNAVAILABLE);
    assert(got&&!f.used);++passed;
    bad=ref;bad.layer_lifetime=0;
    assert(marvel_original_layer_can_tick(&bad,&o,&got)==MARVEL_ORIGINAL_LAYER_TICK_UNAVAILABLE);
    assert(got&&!f.used);++passed;
    printf("PASS %u cases: original #16424 short-circuit, order, failure, authority, identity\n",passed);
    return 0;
}

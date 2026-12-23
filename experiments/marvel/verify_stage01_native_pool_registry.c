/* UNIT-ONLY native registry checks. Fixture providers below are not
 * authenticated character assets, native materialization or gameplay.
 * Never link into product. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "marvel_stage01_native_pool_registry.h"

enum { TID=41,LEASE=42,CHAR=43 };
typedef struct Harness {
    Player *body;
    SceneObject *members[2];
    ScenePool native_pool;
    bool pool_exists,template_valid,materialized;
    int descriptor;
    uint64_t allocation;
    int64_t disposed_time;
} Harness;
static const uint8_t key[]="Fixture\\ActualSelected";
static bool template_input(void *ctx,const MarvelStage01PoolTemplateRow *t)
{
    Harness *h=ctx; return h->template_valid && t->template_id==TID &&
        t->template_lease==LEASE && t->typed_input==&h->descriptor &&
        marvel_cooked_string_equals(t->actor_template_key,"Fixture\\ActualSelected");
}
static bool actual_pool(void *ctx,MarvelSceneIdentity id,const ScenePool **out)
{
    Harness *h=ctx; if (id!=TID) return false;
    *out=h->pool_exists?&h->native_pool:NULL;
    return true;
}
static bool native_generation(void *ctx,const Player *body,uint64_t *out)
{
    Harness *h=ctx; if (body!=h->body) return false;
    *out=h->allocation; return true;
}
static bool materialized(void *ctx,const MarvelStage01PoolTemplateRow *t,
                         const Player *body,uint64_t generation)
{
    Harness *h=ctx;
    return h->materialized && t->typed_input==&h->descriptor && body==h->body &&
           generation==h->allocation;
}
static bool disposed_time(void *ctx,const Player *body,int64_t *out)
{
    Harness *h=ctx; if (body!=h->body) return false; *out=h->disposed_time; return true;
}
static bool selected_key(void *ctx,MarvelSceneIdentity character,MarvelCookedBytes name,
    bool beyond,const MarvelStage01PoolTemplateRow *t)
{
    return template_input(ctx,t) && character==CHAR && !beyond &&
        marvel_cooked_string_equals(name,"Fixture\\ActualSelected");
}
int main(void)
{
    Harness h={0};
    h.body=calloc(1,sizeof *h.body); assert(h.body);
    h.body->c.obj=(SceneObject){.kind=OBJ_PLAYER,.pooled=true,.disposed=true,.initialized=true};
    h.members[0]=&h.body->c.obj;
    h.native_pool=(ScenePool){.key="Fixture\\ActualSelected",.objects=h.members,.count=1};
    h.allocation=71; h.disposed_time=12345; h.template_valid=true; h.materialized=true;
    const MarvelStage01NativePoolProofOps proof={
        .ctx=&h,.owns_template_input=template_input,.read_original_pool=actual_pool,
        .read_native_allocation_generation=native_generation,.owns_materialized_body=materialized,
        .read_original_disposed_time=disposed_time,.owns_selected_template_key=selected_key};
    MarvelStage01PoolTemplateRow templates[2]={0};
    MarvelStage01PoolBodyRow players[2]={0};
    MarvelStage01NativePoolRegistry registry={&proof,templates,2,players,2};
    MarvelStage01PoolTemplateRow t={TID,LEASE,{key,sizeof key-1},&h.descriptor,NULL};
    MarvelStage01PlacementPool view;
    assert(marvel_stage01_native_pool_publish_template(&registry,&t));
    assert(marvel_stage01_native_pool_view(&registry,TID,&view)&&!view.native_pool);
    assert(!marvel_stage01_native_pool_publish_body(&registry,TID,h.body,h.allocation));
    h.pool_exists=true; t.native_pool=&h.native_pool;
    assert(!marvel_stage01_native_pool_view(&registry,TID,&view)); // new pool not published
    assert(marvel_stage01_native_pool_publish_template(&registry,&t));
    assert(marvel_stage01_native_pool_view(&registry,TID,&view)&&view.native_pool==&h.native_pool);
    MarvelSceneIdentity selected=0;
    assert(marvel_stage01_native_pool_resolve_selected_template(&registry,CHAR,
        (MarvelCookedBytes){key,sizeof key-1},false,&selected)&&selected==TID);
    assert(!marvel_stage01_native_pool_resolve_selected_template(&registry,CHAR+1,
        (MarvelCookedBytes){key,sizeof key-1},false,&selected));
    h.materialized=false;
    assert(!marvel_stage01_native_pool_publish_body(&registry,TID,h.body,h.allocation));
    h.materialized=true;
    assert(marvel_stage01_native_pool_publish_body(&registry,TID,h.body,h.allocation));
    assert(!marvel_stage01_native_pool_publish_body(&registry,TID,h.body,h.allocation));
    assert(marvel_stage01_native_pool_owns_body(&registry,&view,h.body));
    int64_t time=0;
    assert(marvel_stage01_native_pool_disposed_time(&registry,h.body,&time)&&time==12345);
    h.disposed_time=8; // a previous local clock value can legitimately go backwards
    assert(!marvel_stage01_native_pool_disposed_time(&registry,h.body,&time));
    assert(marvel_stage01_native_pool_note_disposed(&registry,h.body,h.allocation));
    assert(marvel_stage01_native_pool_disposed_time(&registry,h.body,&time)&&time==8);
    h.members[1]=h.members[0]; h.native_pool.count=2;
    assert(!marvel_stage01_native_pool_owns_body(&registry,&view,h.body));
    h.members[1]=NULL; h.native_pool.count=1;
    h.template_valid=false;
    assert(!marvel_stage01_native_pool_owns_body(&registry,&view,h.body));
    h.template_valid=true;
    h.allocation=72; // same address, new native factory allocation identity
    assert(!marvel_stage01_native_pool_owns_body(&registry,&view,h.body));
    assert(!marvel_stage01_native_pool_retire_body(&registry,h.body,72));
    assert(!marvel_stage01_native_pool_retire_template(&registry,TID,LEASE));
    assert(marvel_stage01_native_pool_retire_body(&registry,h.body,71));
    assert(marvel_stage01_native_pool_publish_body(&registry,TID,h.body,72));
    assert(!marvel_stage01_native_pool_retire_body(&registry,h.body,71));
    assert(marvel_stage01_native_pool_retire_body(&registry,h.body,72));
    assert(marvel_stage01_native_pool_retire_template(&registry,TID,LEASE));
    assert(!marvel_stage01_native_pool_view(&registry,TID,&view));
    free(h.body);
    puts("unit-only native template lease/pool/allocation/retirement membership checks PASS");
}

#include "marvel_stage01_instanced_group_pool.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <limits.h>
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool zero(MarvelCookedGuid a){return eq(a,(MarvelCookedGuid){0});}
static bool fail(MarvelStage01InstancedPoolOwner *o)
{ if(o){o->failed=true;if(o->ops&&o->ops->cancel_clone_init_proof)o->ops->cancel_clone_init_proof(o->ops->ctx);
    if(o->ops&&o->ops->fault)o->ops->fault(o->ops->ctx);}return false; }
static bool live(const MarvelStage01InstancedPoolOwner *o)
{
    return o&&o->prepared&&!o->failed&&o->room&&o->room->scene&&o->factory&&o->factory->room==o->room&&
           o->room->plan&&o->room->plan->catalog&&o->rows&&o->count<=o->capacity&&o->allocation_serial;
}
static void guid_text(MarvelCookedGuid g,char out[37])
{
    static const char hex[]="0123456789abcdef";size_t n=0;
    for(size_t i=0;i<16;++i){if(i==4||i==6||i==8||i==10)out[n++]='-';out[n++]=hex[g.identity[i]>>4];out[n++]=hex[g.identity[i]&15];}
    out[n]=0;
}
static bool key_name(MarvelCookedGuid guid,char key[64],char name[64],size_t ordinal)
{
    char g[37];guid_text(guid,g);
    int a=snprintf(key,64,"SceneInstance:%s",g);
    /* Source target .NET Framework 4.7 Windows Path.GetFileNameWithoutExtension
     * treats the volume separator ':' as a path separator. D3 is minimum
     * three decimal digits, not a modulo operation. */
    int b=snprintf(name,64,"POOLED_%s_%03zu",g,ordinal);
    return a==50&&b>0&&b<64;
}
static bool group_ref(const MarvelStage01TypedCatalog *c,const MarvelStage01TypedGroup *g)
{
    if(!c||!g||!c->groups||!c->members)return false;
    for(size_t i=0;i<c->group_count;++i)if(c->groups+i==g)
        return g->first_member<=c->member_count&&g->member_count<=c->member_count-g->first_member;
    return false;
}
static const MarvelCookedRoleField *scalar(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,
    const char*owner,const char*field,MarvelCookedRoleValueKind kind,size_t w)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,owner,field);
    return f&&f->kind==kind&&f->width==w?f:NULL;
}
bool marvel_stage01_boss_pool_plan(const MarvelStage01TypedCatalog*c,size_t boss,MarvelStage01BossPoolPlanRow out[6],size_t *total)
{
    if(!c||!out||!total||boss>=c->object_count||c->objects[boss].type!=MARVEL_COOKED_STAGE_BEETLE)return false;
    const MarvelStage01TypedActor*a=c->objects+boss;
    const MarvelCookedRoleField *mf=scalar(c,a,"Boss","SummonMaxCount",MARVEL_ROLE_I32,1),
        *gf=scalar(c,a,"Boss","SummonMaxCountGainPerAdditionalPlayer",MARVEL_ROLE_I32,1);
    if(!mf||!gf||mf->value.intv[0]<0||gf->value.intv[0]<0||gf->value.intv[0]>(INT_MAX-mf->value.intv[0])/3)return false;
    const char*lists[]={"Summons1p","Summons2p","Summons4p"};const int factors[]={0,2,3};
    MarvelStage01BossPoolPlanRow plan[6]={0};size_t n=0,all=0;
    for(size_t k=0;k<3;++k){
        const MarvelCookedRoleField*l=scalar(c,a,"Boss",lists[k],MARVEL_ROLE_LIST_COUNT,0),*ref=NULL;
        if(!l||l->value.count!=1)return false;
        for(size_t z=0;z<a->field_count;++z){const MarvelCookedRoleField*f=c->fields+a->first_field+z;
            if(f->depth==1&&f->list[0]&&!strcmp(f->list[0],lists[k])&&!f->index[0]&&
               !strcmp(f->owner,"BossSummonInfo")&&!strcmp(f->name,"SpawnGroup")){
                if(ref)return false;
                ref=f;}}
        if(!ref||ref->kind!=MARVEL_ROLE_STRING||ref->width!=1)return false;
        const MarvelStage01TypedGroup*g=NULL;
        for(size_t i=0;i<c->group_count;++i)if(c->groups[i].name.size==ref->value.text[0].size&&
           !memcmp(c->groups[i].name.data,ref->value.text[0].data,c->groups[i].name.size)){
            if(g)return false;
            g=c->groups+i;}
        if(!group_ref(c,g))return false;
        size_t requested=(size_t)(mf->value.intv[0]+factors[k]*gf->value.intv[0]);
        for(size_t i=0;i<g->member_count;++i){
            MarvelCookedGuid guid=c->members[g->first_member+i];const MarvelStage01TypedActor*v=marvel_stage01_typed_actor(c,guid);
            if(!v||v->is_texture||v->type!=MARVEL_COOKED_STAGE_ENEMY)return false;
            size_t j=0;while(j<n&&!eq(plan[j].guid,guid))++j;
            if(j==n){if(n==6)return false;plan[n++]=(MarvelStage01BossPoolPlanRow){.source_ordinal=(size_t)(v-c->objects),.guid=guid};}
            /* Original AddPool if current count < size; AddPoolInternal
             * loops size iterations, not (size-currentCount). */
            if(plan[j].final_count<requested){
                if(requested>SIZE_MAX-plan[j].final_count||requested>SIZE_MAX-all)return false;
                plan[j].final_count+=requested;all+=requested;
            }
        }
    }
    if(n!=6||all!=100)return false;
    memcpy(out,plan,sizeof plan);*total=all;return true;
}
static MarvelStage01InstancedPoolEntry *find_pool(const MarvelStage01InstancedPoolOwner *o,MarvelCookedGuid key)
{ for(size_t i=0;i<o->count;++i)if(eq(o->rows[i].template_guid,key))return o->rows+i;return NULL; }
static MarvelStage01InstancedBody *find_body(const MarvelStage01InstancedPoolOwner *o,const MarvelStage01LiveCharacter *actor)
{
    for(size_t i=0;i<o->count;++i)for(size_t j=0;j<o->rows[i].count;++j){
        MarvelStage01InstancedBody*b=o->rows[i].bodies[j];if(b&&b->actor==actor)return b;}
    return NULL;
}
static bool template_actor(const MarvelStage01InstancedPoolOwner *o,MarvelCookedGuid key,
    const MarvelStage01ActorJoin **join,const LvlObject **row,MarvelStage01LiveCharacter **actor)
{
    SceneObject*actual=NULL;
    if(!o->ops->read_active_template(o->ops->ctx,o->room,key,&actual)||!actual)return false;
    for(size_t i=0;i<o->factory->slot_count;++i){
        const MarvelStage01ActorJoin*j=o->room->plan->joins+i;
        const MarvelStage01LiveFactorySlot*s=o->factory->slots+i;
        const MarvelStage01ActorReceipt*r=o->room->storage.receipts+i;
        if(!eq(j->source_guid,key))continue;
        if(j->native_kind!=OBJ_ENEMY||s->cls!=MARVEL_FACTORY_CHARACTER||s->actor!=actual||!r->admitted_row||
           s->index>=o->factory->character_count)return false;
        /* Original Boss.Init precedes the six later source template
         * virtual Init visits. The physical source shells, exact native
         * row and actual source registry identity already exist. */
        if(o->room->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF){
            SceneObject*current=NULL;
            if(!r->actor_id||!marvel_scene_identity_resolve(&o->room->identities,r->actor_id,&current)||current!=actual||
               actual->kind!=OBJ_ENEMY||actual->pooled||actual->transient)return false;
        }else if(!marvel_stage01_room_verify_actor_join(o->room,o->room->scene,i,r->admitted_row,actual))return false;
        MarvelStage01LiveCharacter *a=o->factory->characters+s->index;
        if(!marvel_stage01_live_character_matches(a,actual))return false;
        *join=j;*row=r->admitted_row;*actor=a;return true;
    }
    return false;
}
static bool clone_proof(void *opaque,const MarvelStage01LiveCharacter *actor)
{
    const MarvelStage01InstancedPoolOwner *o=opaque;
    if(!live(o)||!actor||!actor->pool_allocated||actor->pool_proof!=&o->clone_proof)return false;
    MarvelStage01InstancedBody*b=find_body(o,actor);
    if(!b||!b->prepared||!b->pool||!b->allocation_generation||!eq(b->id,actor->instance_guid)||
       actor->instance_name!=b->name||actor->join!=b->pool->join||actor->native_row!=b->pool->row||
       actor->room!=o->room||!o->ops->owns_clone_source(o->ops->ctx,b,b->pool->template_actor))return false;
    if(actor->admitted){
        if(!b->admission_registered||!b->live_id)return false;
        SceneObject *member=NULL;
        return marvel_scene_identity_resolve(&o->room->identities,b->live_id,&member)&&member==&actor->native.common.obj;
    }
    return !b->admission_registered&&!b->live_id&&actor->native.common.obj.index==-1;
}
static bool has_guid(const MarvelStage01InstancedPoolOwner *o,MarvelCookedGuid id)
{
    if(zero(id)||marvel_stage01_typed_actor(o->room->plan->catalog,id))return true;
    for(size_t i=0;i<o->count;++i)for(size_t j=0;j<o->rows[i].count;++j)
        if(o->rows[i].bodies[j]&&eq(o->rows[i].bodies[j]->id,id))return true;
    return false;
}
bool marvel_stage01_instanced_pool_guid_exists(const MarvelStage01InstancedPoolOwner*o,MarvelCookedGuid id,bool*out)
{ if(!live(o)||!out)return false;*out=has_guid(o,id);return true; }
bool marvel_stage01_instanced_pool_prepare(MarvelStage01InstancedPoolOwner *o,MarvelStage01RoomOwner *room,
    MarvelStage01LiveFactoryOwner *f,const MarvelStage01InstancedPoolOps *ops,MarvelStage01InstancedPoolEntry *rows,
    size_t cap,uint64_t *serial)
{
    if(!o||o->prepared||!room||!room->scene||!f||f->room!=room||!f->configured||!ops||!ops->ctx||
       !ops->read_active_template||!ops->new_original_guid||!ops->read_disposed_transition_time||!ops->owns_clone_source||
       !ops->set_disposed||!ops->register_pending||!ops->register_spawned||!ops->rebind_spawned||!ops->unregister_spawned||!ops->load_and_just_spawned||
       !ops->begin_add_pool||!ops->finish_add_pool||!ops->owns_registered_pool||!ops->retire_clone||!ops->fault||
       ((ops->begin_clone_init_proof!=NULL)!=(ops->end_clone_init_proof!=NULL))||
       ((ops->begin_clone_init_proof!=NULL)!=(ops->cancel_clone_init_proof!=NULL))||
       !rows||cap<6||!serial)return false;
    for(size_t i=0;i<cap;++i)if(rows[i].owner||rows[i].count||rows[i].native)return false;
    o->room=room;o->factory=f;o->ops=ops;o->rows=rows;o->capacity=cap;o->allocation_serial=serial;
    o->clone_proof=(MarvelStage01LiveCharacterPoolProof){.ctx=o,.owns_original_allocation=clone_proof};
    o->prepared=true;return live(o);
}
static bool grow(MarvelStage01InstancedPoolOwner*o,MarvelStage01InstancedPoolEntry*p,size_t requested)
{
    if(!live(o)||!p||!requested||requested>INT_MAX-p->count||requested>SIZE_MAX-o->body_count||
       !o->ops->begin_add_pool(o->ops->ctx,p->key,false))return fail(o);
    if(o->progress)*o->progress=(uint32_t)(o->body_count*16+1);
    const size_t first=p->count,end=first+requested;
    if(end>p->capacity){
        if(end>SIZE_MAX/sizeof *p->bodies||end>SIZE_MAX/sizeof *p->objects)return fail(o);
        MarvelStage01InstancedBody**bodies=calloc(end,sizeof *bodies);SceneObject**objects=calloc(end,sizeof *objects);
        if(!bodies||!objects){free(bodies);free(objects);return fail(o);}
        if(first){memcpy(bodies,p->bodies,first*sizeof *bodies);memcpy(objects,p->objects,first*sizeof *objects);}
        free(p->bodies);free(p->objects);p->bodies=bodies;p->objects=objects;p->capacity=end;
        if(p->native)p->native->objects=objects;
    }
    for(size_t i=first;i<end;++i){
        MarvelStage01InstancedBody*b=calloc(1,sizeof *b);
        if(!b||*o->allocation_serial==UINT64_MAX){free(b);return fail(o);}
        b->actor=sceneObjectsAlloc(1,sizeof *b->actor);
        if(!b->actor){free(b);return fail(o);}
        b->pool=p;b->allocation_generation=++*o->allocation_serial;
        if(!o->ops->new_original_guid(o->ops->ctx,&b->id)||has_guid(o,b->id)){
            free(b->actor);free(b);return fail(o);}
        char key[64];
        if(!key_name(p->template_guid,key,b->name,i)||strcmp(key,p->key)){
            free(b->actor);free(b);return fail(o);}
        b->prepared=true;p->bodies[i]=b;p->objects[i]=&b->actor->native.common.obj;p->count=i+1;++o->body_count;
        MarvelStage01LiveCharacter*a=b->actor;
        if(o->ops->begin_clone_init_proof&&!o->ops->begin_clone_init_proof(o->ops->ctx,b,p->template_actor))return fail(o);
        if(o->progress)*o->progress=(uint32_t)(o->body_count*16+2);
        if(!marvel_stage01_live_character_construct_pool(a,o->room,p->join,p->row,o->factory->character_ops,
            &o->clone_proof,b->id,b->name))return fail(o);
        if(o->progress)*o->progress=(uint32_t)(o->body_count*16+3);
        if(!marvel_stage01_live_character_init(a)||!marvel_stage01_live_character_pool_matches(a)||a->admitted||
           !a->native.common.obj.initialized)return fail(o);
        if(o->progress)*o->progress=(uint32_t)(o->body_count*16+4);
        if(!o->ops->set_disposed(o->ops->ctx,b,true)||!a->native.common.obj.disposed||
           !marvel_stage01_common_actor_set_active(&a->base,false)||a->native.common.obj.active||
           !o->ops->read_disposed_transition_time(o->ops->ctx,&a->native.common.obj,&b->disposed_time))return fail(o);
        if(o->ops->end_clone_init_proof&&!o->ops->end_clone_init_proof(o->ops->ctx,b,p->template_actor))return fail(o);
        if(o->progress)*o->progress=(uint32_t)(o->body_count*16+5);
        b->initialized=true;b->disposed_recorded=true;
    }
    if(!p->native){
        Scene*s=o->room->scene;
        if(s->poolCount>=SCENE_MAX_POOLS)return fail(o);
        p->native=s->pools+s->poolCount++;
        *p->native=(ScenePool){.key=p->key,.objects=p->objects,.count=(int)p->count,
            .sceneObject=(int)p->join->emitted_index,.ownsObjects=false};
    }else p->native->count=(int)p->count;
    p->max_count=p->count;
    if(o->progress)*o->progress=(uint32_t)(o->body_count*16+6);
    if(!o->ops->finish_add_pool(o->ops->ctx,p->key,p->native)||
       !o->ops->owns_registered_pool(o->ops->ctx,p->key,p->native,false))return fail(o);
    p->registered=true;if(o->progress)*o->progress=(uint32_t)(o->body_count*16+7);return true;
}
static bool member_add(MarvelStage01InstancedPoolOwner *o,MarvelCookedGuid key,int requested)
{
    if(requested<=0)return fail(o);
    const MarvelStage01ActorJoin*j=NULL;const LvlObject*row=NULL;MarvelStage01LiveCharacter*original=NULL;
    if(!template_actor(o,key,&j,&row,&original))return fail(o); /* source actual group members all exist */
    MarvelStage01InstancedPoolEntry*p=find_pool(o,key);
    if(!p){
        if(o->count>=o->capacity)return fail(o);
        p=o->rows+o->count++;
        p->owner=o;p->template_guid=key;p->join=j;p->row=row;p->template_actor=original;p->open=true;
        char n[64];if(!key_name(key,p->key,n,0))return fail(o);
    }else if(p->join!=j||p->row!=row||p->template_actor!=original)return fail(o);
    if(p->count>=(size_t)requested)return p->registered&&o->ops->owns_registered_pool(o->ops->ctx,p->key,p->native,false);
    return grow(o,p,(size_t)requested);
}
bool marvel_stage01_instanced_pool_add_group(MarvelStage01InstancedPoolOwner*o,const MarvelStage01TypedGroup*g,int requested)
{
    if(!live(o)||!group_ref(o->room->plan->catalog,g)||requested<=0)return fail(o);
    for(size_t i=0;i<g->member_count;++i)
        if(!member_add(o,o->room->plan->catalog->members[g->first_member+i],requested))return fail(o);
    return true;
}
bool marvel_stage01_instanced_pool_owns_group(const MarvelStage01InstancedPoolOwner*o,const MarvelStage01TypedGroup*g,int requested)
{
    if(!live(o)||!group_ref(o->room->plan->catalog,g)||requested<=0)return false;
    for(size_t i=0;i<g->member_count;++i){
        MarvelStage01InstancedPoolEntry*p=find_pool(o,o->room->plan->catalog->members[g->first_member+i]);
        if(!p||!p->registered||p->count<(size_t)requested||!p->native||p->native->count!=(int)p->count||
           p->native->objects!=p->objects||!o->ops->owns_registered_pool(o->ops->ctx,p->key,p->native,false))return false;
        for(size_t j=0;j<p->count;++j){MarvelStage01InstancedBody*b=p->bodies[j];
            if(!b||!b->initialized||b->actor->native.common.obj.initialized==false||
               p->objects[j]!=&b->actor->native.common.obj||!marvel_stage01_live_character_pool_matches(b->actor))return false;}
    }
    return true;
}
bool marvel_stage01_instanced_pool_boss_ready(const MarvelStage01InstancedPoolOwner*o,size_t boss)
{
    MarvelStage01BossPoolPlanRow plan[6];size_t total=0;
    if(!live(o)||!marvel_stage01_boss_pool_plan(o->room->plan->catalog,boss,plan,&total)||o->count!=6||o->body_count!=total)return false;
    for(size_t i=0;i<6;++i){MarvelStage01InstancedPoolEntry*p=find_pool(o,plan[i].guid);
        if(!p||p->join->source_ordinal!=plan[i].source_ordinal||p->count!=plan[i].final_count||!p->registered||
           !o->ops->owns_registered_pool(o->ops->ctx,p->key,p->native,false))return false;
        for(size_t j=0;j<p->count;++j){MarvelStage01InstancedBody*b=p->bodies[j];SceneObject*a=p->objects[j];
            if(!b||!b->initialized||!b->disposed_recorded||b->actor->admitted||a!=&b->actor->native.common.obj||
               !a->initialized||!a->pooled||a->active||!a->disposed||a->index!=-1||
               !marvel_stage01_live_character_pool_matches(b->actor))return false;}
    }
    return true;
}
bool marvel_stage01_instanced_pool_spawn(MarvelStage01InstancedPoolOwner*o,MarvelCookedGuid key,Vec3 pos,SceneObject**out)
{
    if(!live(o)||!out||!isfinite(pos.x)||!isfinite(pos.y)||!isfinite(pos.z))return fail(o);
    MarvelStage01InstancedPoolEntry*p=find_pool(o,key);
    if(!p){
        /* Original missing SceneInstance pool AddPoolInternal(...,5). */
        if(!member_add(o,key,5))return fail(o);
        p=find_pool(o,key);
    }
    if(!p||!p->registered||!o->ops->owns_registered_pool(o->ops->ctx,p->key,p->native,false))return fail(o);
    MarvelStage01InstancedBody*b=NULL;
    for(size_t i=0;i<p->count;++i){MarvelStage01InstancedBody*v=p->bodies[i];SceneObject*a=p->objects[i];
        if(!v||!a||!marvel_stage01_live_character_pool_matches(v->actor))return fail(o);
        if(a->disposed&&v->disposed_recorded&&!v->actor->admitted&&(!b||v->disposed_time<b->disposed_time))b=v;}
    if(!b){
        size_t n=(p->max_count+4u)/5u;
        if(!n||!grow(o,p,n))return fail(o);
        return marvel_stage01_instanced_pool_spawn(o,key,pos,out);
    }
    MarvelStage01LiveCharacter*a=b->actor;SceneObject*m=&a->native.common.obj;Scene*s=o->room->scene;
    if(s->objectCount>=SCENE_MAX_OBJECTS||a->admitted||m->index!=-1||!m->disposed)return fail(o);
    a->scene=s;a->native.common.scene=s;
    if(!o->ops->register_pending(o->ops->ctx,b,s))return fail(o);
    sceneAddTransient(s,m);
    if(!marvel_scene_identity_bind(&o->room->identities,m,&b->live_id)||!b->live_id)return fail(o);
    b->admission_registered=true;a->admitted=true;
    if(!o->ops->register_spawned(o->ops->ctx,b,s,b->live_id)||!o->ops->set_disposed(o->ops->ctx,b,false)||m->disposed)return fail(o);
    b->disposed_recorded=false;m->initialPos=pos;m->startActive=true;a->native.enemy.creator=NULL;
    if(!o->ops->rebind_spawned(o->ops->ctx,b,s,b->live_id))return fail(o);
    if(!m->vt||!m->vt->reset||!m->vt->postReset)return fail(o);
    m->vt->reset(m,s);m->vt->postReset(m,s);
    if(a->failed||!a->reset_done||!a->post_reset_done||!o->ops->load_and_just_spawned(o->ops->ctx,b)||
       !marvel_stage01_live_character_matches(a,m))return fail(o);
    *out=m;return true;
}
bool marvel_stage01_instanced_pool_owns_actor(const MarvelStage01InstancedPoolOwner*o,const SceneObject*a,MarvelStage01LiveCharacter**out)
{
    if(!live(o)||!a||!out)return false;
    for(size_t i=0;i<o->count;++i)for(size_t j=0;j<o->rows[i].count;++j){
        MarvelStage01InstancedBody*b=o->rows[i].bodies[j];
        if(a==&b->actor->native.common.obj&&b->admission_registered&&b->actor->admitted&&marvel_stage01_live_character_matches(b->actor,a)){
           *out=b->actor;return true;}}
    return false;
}
bool marvel_stage01_instanced_pool_unspawn(MarvelStage01InstancedPoolOwner*o,SceneObject*m)
{
    MarvelStage01LiveCharacter*a=NULL;
    if(!marvel_stage01_instanced_pool_owns_actor(o,m,&a))return fail(o);
    MarvelStage01InstancedBody*b=find_body(o,a);
    if(!b||!b->live_id||!o->ops->unregister_spawned(o->ops->ctx,b,o->room->scene,b->live_id)||
       !o->ops->set_disposed(o->ops->ctx,b,true)||!m->disposed||
       !marvel_stage01_common_actor_set_active(&a->base,false)||
       !o->ops->read_disposed_transition_time(o->ops->ctx,m,&b->disposed_time))return fail(o);
    const MarvelSceneIdentity retired=b->live_id;
    sceneRemoveObject(o->room->scene,m);
    SceneObject*stale=NULL;
    if(m->index!=-1||marvel_scene_identity_resolve(&o->room->identities,retired,&stale))return fail(o);
    a->admitted=false;a->native.common.scene=NULL;b->live_id=0;b->admission_registered=false;b->disposed_recorded=true;
    return marvel_stage01_live_character_pool_matches(a)||fail(o);
}
bool marvel_stage01_instanced_pool_dispose(MarvelStage01InstancedPoolOwner*o,
    bool (*teardown)(void *,const MarvelStage01InstancedPoolOwner *),void*ctx)
{
    if(!o||!o->prepared||!teardown||!teardown(ctx,o))return false;
    /* Source owner must withdraw all registry/native scene references and
     * complete native Level free before retiring actual allocation backing. */
    for(size_t i=0;i<o->count;++i){MarvelStage01InstancedPoolEntry*p=o->rows+i;
        for(size_t j=0;j<p->count;++j){MarvelStage01InstancedBody*b=p->bodies[j];
            if(!b||b->admission_registered||!o->ops->retire_clone(o->ops->ctx,b))return false;
            free(b->actor);free(b);}
        free(p->bodies);free(p->objects);p->bodies=NULL;p->objects=NULL;p->native=NULL;
    }
    o->prepared=false;return true;
}

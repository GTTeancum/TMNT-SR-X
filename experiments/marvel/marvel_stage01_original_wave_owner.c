#include "marvel_stage01_original_wave_owner.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelStage01OriginalWaveOwner*o)
{ if(o){o->failed=true;if(o->source&&o->source->fault)o->source->fault(o->source->ctx);}return false; }
static bool live(const MarvelStage01OriginalWaveOwner*o,Scene*s)
{
    return o&&o->configured&&!o->failed&&o->room&&o->room->scene==s&&s&&
        s->nativeMembership==&o->room->membership&&!o->room->membership.fault&&
        o->room->membership.originalWaveOps==&o->native;
}
static bool member(const MarvelStage01OriginalWaveOwner*o,const SceneObject*a,const MarvelStage01SourceRegistryRow**r)
{ return a&&marvel_stage01_source_registry_find_body(o->registry,a,r); }
static MarvelStage01LiveCharacter *character(MarvelStage01OriginalWaveOwner*o,const SceneObject*a)
{
    if(!a||(a->kind!=OBJ_ENEMY&&a->kind!=OBJ_BREAKABLE))return NULL;
    for(size_t i=0;i<o->factory->character_count;++i){
        MarvelStage01LiveCharacter*v=o->factory->characters+i;
        if(a==&v->native.common.obj)return marvel_stage01_live_character_matches(v,a)?v:NULL;
    }
    MarvelStage01LiveCharacter*v=NULL;
    return marvel_stage01_instanced_pool_owns_actor(o->instances,a,&v)?v:NULL;
}
static MarvelStage01SubtypeActor *subtype(const MarvelStage01OriginalWaveOwner*o,const MarvelStage01LiveCharacter*a)
{
    for(size_t i=0;i<o->subtypes->capacity;++i)if(o->subtypes->actors[i].actor==a)return o->subtypes->actors+i;
    return NULL;
}
static MarvelStage01LiveSpawner *spawner(const MarvelStage01OriginalWaveOwner*o,const SceneObject*a)
{
    if(!a||a->kind!=OBJ_MARVEL_ENEMY_SPAWNER)return NULL;
    for(size_t i=0;i<o->factory->spawner_count;++i){
        MarvelStage01LiveSpawner*v=o->factory->spawners+i;
        if(&v->obj==a)return marvel_stage01_live_spawner_matches(v,a)?v:NULL;
    }
    return NULL;
}
static MarvelStage01LivePickup *pickup(const MarvelStage01OriginalWaveOwner*o,const SceneObject*a)
{
    if(!a||a->kind!=OBJ_PICKUP)return NULL;
    for(size_t i=0;i<o->factory->pickup_count;++i){
        MarvelStage01LivePickup*v=o->factory->pickups+i;
        if(&v->native.obj==a)return marvel_stage01_live_pickup_matches(v,a)?v:NULL;
    }
    return NULL;
}
static bool set_active(void*ctx,Scene*s,SceneObject*a,bool active)
{
    MarvelStage01OriginalWaveOwner*o=ctx;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!live(o,s)||!member(o,a,&r))return fail(o);
    MarvelStage01LiveCharacter*c=character(o,a);
    if(c)return marvel_stage01_common_actor_set_active(&c->base,active)||fail(o);
    MarvelStage01LiveSpawner*sp=spawner(o,a);
    if(sp)return sp->base.ops->set_active&&sp->base.ops->set_active(sp->base.ops->ctx,&sp->base,active);
    MarvelStage01LivePickup*p=pickup(o,a);
    if(p)return p->base.ops->set_active&&p->base.ops->set_active(p->base.ops->ctx,&p->base,active);
    if(a->kind==OBJ_ENEMY||a->kind==OBJ_BREAKABLE||a->kind==OBJ_PICKUP||a->kind==OBJ_MARVEL_ENEMY_SPAWNER)return fail(o);
    return o->source->set_other_active(o->source->ctx,a,active)||fail(o);
}
static bool reset(void*ctx,Scene*s,SceneObject*a,bool post)
{
    MarvelStage01OriginalWaveOwner*o=ctx;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!live(o,s)||!member(o,a,&r)||!a->initialized||!a->vt)return fail(o);
    MarvelStage01LiveCharacter*c=character(o,a);
    MarvelStage01LiveSpawner*sp=spawner(o,a);
    MarvelStage01LivePickup*p=pickup(o,a);
    if(c||sp||p){
        if(post){if(a->vt->postReset)a->vt->postReset(a,s);}else{if(!a->vt->reset)return fail(o);a->vt->reset(a,s);}
        return ((c&&!c->failed)||(sp&&!sp->failed)||(p&&!p->failed))||fail(o);
    }
    bool reached=false;
    if(!o->source->qualify_other_reset(o->source->ctx,a,post,&reached))return fail(o);
    if(reached){if(post){if(!a->vt->postReset)return fail(o);a->vt->postReset(a,s);}
        else {if(!a->vt->reset)return fail(o);a->vt->reset(a,s);}}
    return o->source->verify_other_reset(o->source->ctx,a,post)||fail(o);
}
static bool flag(const MarvelStage01OriginalWaveOwner*o,const MarvelStage01TypedActor*a,
    const char*owner,const char*name,bool*out)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(o->room->plan->catalog,a,owner,name);
    if(!f||f->kind!=MARVEL_ROLE_BOOL||f->width!=1)return false;
    *out=f->value.flag;return true;
}
static bool enemy_spawner_blocking(MarvelStage01OriginalWaveOwner*o,MarvelStage01LiveCharacter*a,bool*out)
{
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(o->room->plan->catalog,a->source,"Enemy","SpawnerHandle");
    if(!f||f->kind!=MARVEL_ROLE_GUID||f->width!=1)return false;
    static const uint8_t zero[16]={0};
    if(!memcmp(f->value.guid[0].identity,zero,16)){*out=false;return true;}
    SceneObject*actual=NULL;
    if(!marvel_stage01_source_registry_read(o->registry,f->value.guid[0],&actual))return false;
    if(!actual){*out=false;return true;} /* genuine source unresolved handle */
    MarvelStage01LiveSpawner*sp=spawner(o,actual);
    if(!sp||sp->enemy!=a)return false;
    return marvel_stage01_live_spawner_blocking(sp,out);
}
static bool count_blocking(void*ctx,Scene*s,const SceneObject*a,bool*out)
{
    MarvelStage01OriginalWaveOwner*o=ctx;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!out||!live(o,s))return fail(o);
    if(!a){*out=false;return true;}
    if(!member(o,a,&r))return fail(o);
    MarvelStage01LiveCharacter*c=character(o,a);
    if(a->kind==OBJ_ENEMY){
        bool sp=false;if(!c||!enemy_spawner_blocking(o,c,&sp))return fail(o);
        *out=(a->active||sp)&&(c->native.enemy.isActiveInWave||sp);return true;
    }
    if(a->kind==OBJ_BREAKABLE){
        if(!c)return fail(o);
        if(!a->active){*out=false;return true;}
        bool block=false,ko=false;
        MarvelStage01SubtypeActor*sub=subtype(o,c);
        if(!sub||!flag(o,c->source,"Breakable","BlockWaveCompletion",&block))return fail(o);
        if((block||sub->is_autoscroll)&&!o->source->read_breakable_ko(o->source->ctx,c,&ko))return fail(o);
        *out=(block||sub->is_autoscroll)&&!ko;return true;
    }
    if(a->kind==OBJ_ROOM_EXIT){*out=a->active;return true;} /* original interface always true if active */
    if(a->kind==OBJ_CUTSCENE){
        if(!r->source)return fail(o);
        bool block=false;const CutscenePlayer*cp=(const CutscenePlayer*)a;
        if(!flag(o,r->source,"CutscenePlayer","BlockWaveCompletion",&block)||!cp->authoredDriver||
           cutscenePlayerAuthoredFailed(cp))return fail(o);
        *out=a->active&&block&&!cutscenePlayerIsDone(cp);return true;
    }
    /* Authoritative original InterfaceImpl census: Stage01 remaining
     * roles Basic, spawner, pickup, particle, marker, camera block/camera,
     * sound and curve do not implement ICameraBlockWaveObject. */
    if(!r->source&&!r->external)return fail(o);
    if(r->source&&!r->source->is_texture)switch(r->source->type){
        case MARVEL_COOKED_STAGE_BASIC_ANIMATED:case MARVEL_COOKED_STAGE_BASIC_SHADOW:
        case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:case MARVEL_COOKED_STAGE_HEALTH_PICKUP:
        case MARVEL_COOKED_STAGE_ENERGY_PICKUP:case MARVEL_COOKED_STAGE_CUBE_PICKUP:
        case MARVEL_COOKED_STAGE_PARTICLE_FX:case MARVEL_COOKED_STAGE_CUTSCENE_NODE:
        case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:
        case MARVEL_COOKED_STAGE_WAYPOINTS:case MARVEL_COOKED_STAGE_CAMERA_BLOCK:
        case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA:case MARVEL_COOKED_STAGE_SOUND_TRIGGER:
        case MARVEL_COOKED_STAGE_CURVE:*out=false;return true;
        default:return fail(o);
    }
    return fail(o);
}
static bool wander(void*ctx,Scene*s,float top,float middle,float bottom)
{
    MarvelStage01OriginalWaveOwner*o=ctx;
    if(!live(o,s)||!isfinite(top)||!isfinite(middle)||!isfinite(bottom)||
       !o->source->store_wander_offsets(o->source->ctx,s,top,middle,bottom))return fail(o);
    o->top=top;o->middle=middle;o->bottom=bottom;return true;
}
static bool send(void*ctx,Scene*s,SceneObject*from,SceneObject*to,int id)
{
    MarvelStage01OriginalWaveOwner*o=ctx;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!live(o,s)||!member(o,from,&r)||!member(o,to,&r))return fail(o);
    /* Only the copied native Wave interface translates legacy call-site
     * IDs. Original NPC.Reset source Trigger=10 remains exact. */
    if(from->kind==OBJ_CAMBLOCK){if(id==MSG_WAVE_RESET)id=35;else if(id==MSG_WAVE_START)id=36;else return fail(o);}
    else if(id!=10)return fail(o);
    return o->source->send_original(o->source->ctx,s,from,to,id)||fail(o);
}
static bool broadcast(void*ctx,Scene*s,SceneObject*from,int id)
{
    MarvelStage01OriginalWaveOwner*o=ctx;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!live(o,s)||!member(o,from,&r)||from->kind!=OBJ_CAMBLOCK)return fail(o);
    if(id==MSG_CAMBLOCK_ACTIVE_START)id=21;else if(id==MSG_CAMBLOCK_ACTIVE_END)id=22;else return fail(o);
    return o->source->broadcast_original(o->source->ctx,s,from,id)||fail(o);
}
static bool repeat_group(void*ctx,Scene*s,SceneObject*block,const LvlGroup*g,SceneObject**out,size_t cap,size_t*count)
{
    MarvelStage01OriginalWaveOwner*o=ctx;const MarvelStage01SourceRegistryRow*r=NULL;bool authority=false;
    if(!live(o,s)||!member(o,block,&r)||block->kind!=OBJ_CAMBLOCK||!g||!out||!count||
       !o->source->read_authority(o->source->ctx,s,block,&authority)||!authority)return fail(o);
    const void*level=o->room->plan->admission->admitted;size_t extent=o->room->plan->admission->admitted_size;
    MarvelProductLevelView v;
    if(!marvel_product_level_profile_parse(level,extent,&v))return fail(o);
    const LvlGroup*groups=(const LvlGroup*)((const uint8_t*)level+v.header->groupsOffset);
    const MarvelStage01TypedCatalog*c=o->room->plan->catalog;
    size_t ordinal=0;while(ordinal<c->group_count&&groups+ordinal!=g)++ordinal;
    if(ordinal==c->group_count)return fail(o);
    const MarvelStage01TypedGroup*source=c->groups+ordinal;
    if(g->memberCount<0||(size_t)g->memberCount!=source->member_count||source->member_count>cap)return fail(o);
    const int32_t*members=(const int32_t*)((const uint8_t*)level+v.header->groupMembersOffset);
    for(size_t i=0;i<source->member_count;++i){
        MarvelCookedGuid id=c->members[source->first_member+i];SceneObject*original=NULL;
        const int emitted=members[g->firstMember+i];
        if(emitted<0||(size_t)emitted>=o->room->receipt_count||
           memcmp(o->room->plan->joins[emitted].source_guid.identity,id.identity,16)||
           !marvel_stage01_source_registry_read(o->registry,id,&original)||!original||
           !character(o,original))return fail(o);
    }
    /* No partial source group admission when any known role is unsupported.
     * Generic SceneInstance physical factory currently handles Enemy only. */
    for(size_t i=0;i<source->member_count;++i){
        MarvelCookedGuid id=c->members[source->first_member+i];SceneObject*original=NULL;
        if(!marvel_stage01_source_registry_read(o->registry,id,&original)||!original||original->kind!=OBJ_ENEMY)return fail(o);
    }
    for(size_t i=0;i<source->member_count;++i){
        MarvelCookedGuid id=c->members[source->first_member+i];SceneObject*original=NULL;
        if(!marvel_stage01_source_registry_read(o->registry,id,&original)||
           !marvel_stage01_instanced_pool_spawn(o->instances,id,original->initialPos,out+i))return fail(o);
    }
    *count=source->member_count;return true;
}
static bool cutscene_sender(void*ctx,Scene*s,SceneObject*from,bool*controller,bool*takeover)
{
    MarvelStage01OriginalWaveOwner*o=ctx;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!live(o,s)||!controller||!takeover)return fail(o);
    *controller=*takeover=false;
    if(!from)return true;
    if(!member(o,from,&r))return fail(o);
    if(from->kind!=OBJ_CUTSCENE)return true; /* actual Stage01 sole original controller type */
    CutscenePlayer*cp=(CutscenePlayer*)from;
    if(!r->source||!cp->authoredDriver||cutscenePlayerAuthoredFailed(cp)||
       !flag(o,r->source,"CutscenePlayer","TakeoverCamera",takeover))return fail(o);
    *controller=true;return true;
}
bool marvel_stage01_original_wave_owner_prepare(MarvelStage01OriginalWaveOwner*o,MarvelStage01RoomOwner*r,
    MarvelStage01LiveFactoryOwner*f,MarvelStage01SubtypeRuntime*sub,MarvelStage01InstancedPoolOwner*p,
    MarvelStage01SourceRegistry*registry,const MarvelStage01OriginalWaveSourceOps*ops)
{
    if(!o||o->configured||!r||!f||!sub||!p||!registry||!ops||!ops->ctx||
       !ops->set_other_active||!ops->qualify_other_reset||!ops->verify_other_reset||!ops->read_breakable_ko||
       !ops->send_original||!ops->broadcast_original||!ops->store_wander_offsets||!ops->read_authority||!ops->fault)return false;
    o->room=r;o->factory=f;o->subtypes=sub;o->instances=p;o->registry=registry;o->source=ops;
    o->native=(SceneOriginalWaveOps){.ctx=o,.set_active=set_active,.reset=reset,.count_blocking=count_blocking,
        .wander_offsets=wander,.send_message=send,.broadcast=broadcast,.spawn_repeated_group=repeat_group,.cutscene_sender=cutscene_sender};
    o->configured=true;return true;
}

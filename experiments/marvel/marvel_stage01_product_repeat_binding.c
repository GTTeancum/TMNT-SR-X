#include "marvel_stage01_product_repeat_binding.h"
static bool live(const MarvelStage01ProductRepeatBinding*b,const MarvelStage01RoomOwner*r)
{return b&&b->prepared&&!b->failed&&b->stage&&b->session&&b->stage->session==b->session&&r==&b->session->room&&
 !r->failed&&!b->session->common->class_only&&b->session->actors->registry==b->stage->registry&&
 b->overlays&&b->overlays->room==r&&!b->overlays->class_scope&&b->newspaper&&b->newspaper->spawn.registry==b->stage->registry&&
 b->dumpsters&&b->dumpsters->registry==b->stage->registry&&b->heroes&&b->heroes->registry==b->stage->registry;}
static bool outer(void*u,const MarvelStage01RoomOwner*r,unsigned visit)
{MarvelStage01ProductRepeatBinding*b=u;return live(b,r)&&marvel_stage01_product_stage_owns_repeat(b->stage,r,visit);}
static bool prefix(void*u,const MarvelStage01SourceRegistry*r)
{MarvelStage01ProductRepeatBinding*b=u;return b&&r==b->stage->registry&&outer(b,r->room,2)&&
 r->room->repeated_reset_running&&b->session->phases.phase_count==MARVEL_ROOM_RESET_BIND_ALL_SOURCE_SCENE;}
static bool clear(void*u,const MarvelStage01SourceRegistry*r,uint64_t gen)
{MarvelStage01ProductRepeatBinding*b=u;return prefix(b,r)&&marvel_level01_product_overlay_clear_registry(b->overlays,r,gen);}
static bool set_overlay(void*u,const MarvelStage01SourceRegistry*r,size_t i,uint64_t gen)
{MarvelStage01ProductRepeatBinding*b=u;return prefix(b,r)&&marvel_level01_product_overlay_set_scene(b->overlays,r,i,gen);}
static bool same_scene(void*u,MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{
    MarvelStage01ProductRepeatBinding*b=u;if(!prefix(b,r)||!v)return false;
    if(!v->external&&!v->pooled)return marvel_stage01_repeat_registry_authored_set_same_scene(&b->session->phases.repeat_registry,r,v);
    if(v->external_owner==&b->newspaper->spawn)return marvel_stage01_newspaper_product_rebind_current(b->newspaper,v);
    if(v->external_owner==b->dumpsters)return marvel_stage01_dumpster_scene_rebind_current(b->dumpsters,v);
    if(b->cube_sparks&&v->external_owner==b->cube_sparks)return marvel_stage01_dumpster_scene_rebind_current(b->cube_sparks,v);
    if(v->external_owner==b->heroes)return marvel_source_hero_runtime_rebind_current(b->heroes,v);
    return b->other->rebind_other&&b->other->rebind_other(b->other->ctx,v);
}
static bool owns_set(void*u,const MarvelStage01SourceRegistry*r,const MarvelStage01SourceRegistryRow*v)
{
    MarvelStage01ProductRepeatBinding*b=u;if(!prefix(b,r)||!v)return false;
    if(!v->external&&!v->pooled)return marvel_stage01_repeat_registry_authored_owns_set_scene(&b->session->phases.repeat_registry,r,v);
    const MarvelStage01SourceRegistryRow*actual=NULL;
    return marvel_stage01_source_registry_find_body(r,v->body,&actual)&&actual==v;
}
static bool owns_base(void*u,const MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRepeatBinding*b=u;
    return outer(b,r,2)&&r->repeated_reset_running&&
       b->session->phases.phase_count==MARVEL_ROOM_RESET_GO_LAYER_RESET_OVERLAYS&&
       b->session->phase_source->verify_repeat_original_layer_base_reset(b->session->phase_source->ctx,r);
}
static bool read_saveable(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01SourceRegistryRow*v,bool*out)
{
    MarvelStage01ProductRepeatBinding*b=u;const MarvelStage01SourceRegistryRow*again=NULL;
    if(!owns_base(b,r)||!v||!out||!v->body||!marvel_stage01_source_registry_find_body(b->stage->registry,v->body,&again)||again!=v)return false;
    /* GameObjectData.Saveable is independent of PoolObject and native
       transient. Authored GameObjectData constructor defaults true; actual
       source dynamic SpawnObject constructor supplies false. Consult the
       concrete layer-data owner for any non-authored occurrence. */
    if(!v->external&&!v->pooled){*out=true;return true;}
    return b->other->read_actual_saveable&&b->other->read_actual_saveable(b->other->ctx,r,v,out);
}
static bool unspawn(void*u,MarvelStage01RoomOwner*r,const MarvelStage01SourceRegistryRow*v)
{
    MarvelStage01ProductRepeatBinding*b=u;
    if(!owns_base(b,r)||!v||!v->body||!v->body->pooled)return false;
    if(v->external_owner==&b->newspaper->spawn)return marvel_stage01_newspaper_product_unspawn(b->newspaper,v->body);
    if(v->external_owner==b->dumpsters)return marvel_stage01_dumpster_scene_unspawn(b->dumpsters,v->body);
    if(b->cube_sparks&&v->external_owner==b->cube_sparks)return marvel_stage01_dumpster_scene_unspawn(b->cube_sparks,v->body);
    if(v->external_owner==b->heroes)return marvel_source_hero_runtime_unspawn_for_repeat(b->heroes,v->body,b->other->ctx,b->other->retire_actual_participant_member);
    return b->other->unspawn_other&&b->other->unspawn_other(b->other->ctx,v);
}
static bool uninit(void*u,MarvelStage01RoomOwner*r,const MarvelStage01SourceRegistryRow*v)
{MarvelStage01ProductRepeatBinding*b=u;return owns_base(b,r)&&v&&v->body&&!v->body->pooled&&
 b->other->uninit_other&&b->other->uninit_other(b->other->ctx,v);}
static bool finish_removed(void*u,MarvelStage01RoomOwner*r)
{
    MarvelStage01ProductRepeatBinding*b=u;return owns_base(b,r)&&
      marvel_stage01_dumpster_scene_begin_repeat(b->dumpsters)&&
      (!b->other->finish_removed||b->other->finish_removed(b->other->ctx,r));
}
static bool overlay_visits(void*u,const MarvelStage01RoomOwner*r,uint64_t gen,size_t*reset,size_t*pp,size_t*vis)
{
    MarvelStage01ProductRepeatBinding*b=u;
    if(!live(b,r)||!reset||!pp||!vis||b->overlays->registry_generation!=gen||b->overlays->registry_visits!=2)return false;
    *reset=*pp=*vis=0;
    for(size_t i=0;i<2;++i){const MarvelLevel01ProductOverlay*x=b->overlays->items+i;
       if(x->reset_visits!=2||x->postreset_visits!=2||x->visibility_visits!=2||x->reset_generation!=gen||
          x->postreset_generation!=gen||x->visibility_generation!=gen||x->registration_generation!=gen)return false;
       ++*reset;++*pp;++*vis;
    }return true;
}
bool marvel_stage01_product_repeat_binding_prepare(MarvelStage01ProductRepeatBinding*b,MarvelStage01ProductStageContextOwner*stage,
 MarvelStage01ProductRoomSession*s,MarvelLevel01ProductOverlayOwner*ov,MarvelStage01NewspaperProductOwner*n,MarvelStage01DumpsterSceneOwner*d,
 MarvelStage01DumpsterSceneOwner*cube,MarvelSourceHeroRuntime*h,const MarvelStage01ProductRepeatDynamicOps*other,MarvelStage01SourceRegistryRow*scratch,size_t cap)
{
    if(!b||b->prepared||!stage||!s||!ov||!n||!d||!h||!other||!other->ctx||!other->read_actual_saveable||!scratch||cap<432)return false;
    *b=(MarvelStage01ProductRepeatBinding){.stage=stage,.session=s,.overlays=ov,.newspaper=n,.dumpsters=d,.cube_sparks=cube,.heroes=h,.other=other,.prepared=true};
    b->registry_ops=(MarvelStage01RepeatRegistryOps){b,prefix,clear,set_overlay,same_scene,owns_set};
    b->source=(MarvelStage01ProductRoomRepeatSource){b,outer,owns_base,read_saveable,unspawn,uninit,finish_removed,overlay_visits,&b->registry_ops,scratch,cap};
    return live(b,&s->room)&&marvel_stage01_product_room_session_bind_repeat(s,&b->source);
}

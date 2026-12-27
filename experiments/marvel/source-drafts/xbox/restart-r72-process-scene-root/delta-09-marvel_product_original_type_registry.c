#include "marvel_product_original_type_registry.h"
/* Original Game.exe Paris.ctor MethodDef36 offsets 025b–02bf.
 * Actual ParisEngine setter MethodDefs each ldarg.0/stsfld/ret.
 * The tokens are exact original metadata identities, never C pointers. */
static const MarvelProductOriginalType original[MARVEL_TYPE_SLOT_COUNT]={
 {MARVEL_TYPE_PLAYER_INFO,0x02000045,0x040019c4,10289,"Paris.Game.GamePlayerInfo"},
 {MARVEL_TYPE_SAVE_GAME,0x0200003f,0x040019bf,10294,"Paris.Game.SaveGame"},
 {MARVEL_TYPE_LOCAL_CONTROLLER,0x020000f2,0x040019c1,10295,"Paris.Game.Controller.GamePlayerController"},
 {MARVEL_TYPE_NETWORK_CONTROLLER,0x020000f1,0x040019c0,10298,"Paris.Game.Controller.NetworkController"},
 {MARVEL_TYPE_SCENE_INFO,0x02000014,0x04001f15,13025,"Paris.Game.GameSceneInfo"},
 {MARVEL_TYPE_DAMAGE_INFO,0x020000ef,0x0400295d,18743,"Paris.Game.Damage.DamageInfoEx"},
 {MARVEL_TYPE_ATTACK_RESULT,0x020000f3,0x04002923,18696,"Paris.Game.Combat.AttackResultEx"}
};
/* The token is ParisEngine TypeDef, not Game.exe; it is retained only
 * at the actual .cctor default store before original game setter. */
static const MarvelProductOriginalType scene_default={MARVEL_TYPE_SCENE_INFO,0x02000a1c,0x04001f15,13252,"Paris.Engine.Scene.SceneInfo"};
static bool live(const MarvelProductOriginalTypeRegistry*r)
{return r&&r->prepared&&!r->failed&&r->globals&&r->globals->prepared&&!r->globals->failed&&
 r->globals->generation==r->generation&&r->globals->serial==r->serial&&r->generation;}
static bool fail(MarvelProductOriginalTypeRegistry*r){if(r)r->failed=true;return false;}
bool marvel_product_original_types_prepare(MarvelProductOriginalTypeRegistry*r,MarvelProductGlobalServices*g,uint64_t generation,uint64_t*serial)
{
    if(!r||r->prepared||!g||g->constructed||g->constructor_live||!generation||!serial||
       (g->prepared&&(g->generation!=generation||g->serial!=serial)))return false;
    *r=(MarvelProductOriginalTypeRegistry){.globals=g,.generation=generation,.serial=serial,.prepared=true};return true;
}
bool marvel_product_original_types_bind_scene_static(MarvelProductOriginalTypeRegistry*r,const MarvelProductSceneTypeStaticOps*o){
 if(!live(r)||r->stores||r->scene_static||!o||!o->ctx||!o->initialize||!o->owns||r->globals->constructor_live||r->globals->constructed)return false;
 r->scene_static=o;return true;
}
bool marvel_product_original_types_scene_default(MarvelProductOriginalTypeRegistry*r){
 if(!live(r)||!r->scene_static||!r->scene_static_inflight||r->scene_static_complete||r->stores!=4||r->slots[MARVEL_TYPE_SCENE_INFO]||
 !marvel_product_global_services_ctor_current(r->globals,MARVEL_CTOR_SCENE_TYPES))return false;
 r->slots[MARVEL_TYPE_SCENE_INFO]=&scene_default;return true;
}
bool marvel_product_original_types_owns_scene_default(const MarvelProductOriginalTypeRegistry*r){
 return live(r)&&r->scene_static&&r->scene_static_inflight&&!r->scene_static_complete&&r->stores==4&&r->slots[MARVEL_TYPE_SCENE_INFO]==&scene_default&&
 marvel_product_global_services_ctor_current(r->globals,MARVEL_CTOR_SCENE_TYPES);
}
bool marvel_product_original_types_ctor(void*u,MarvelProductCtorStep s,MarvelCookedBytes bytes,uint64_t*out)
{
    MarvelProductOriginalTypeRegistry*r=u;
    if(!live(r)||!out||*out||bytes.data||bytes.size||!marvel_product_global_services_ctor_current(r->globals,s)||
       *r->serial==UINT64_MAX)return fail(r);
    size_t first,end;uint64_t*visit;
    if(s==MARVEL_CTOR_PLAYER_TYPES){first=0;end=4;visit=&r->player_type_visit;}
    else if(s==MARVEL_CTOR_SCENE_TYPES){first=4;end=7;visit=&r->scene_type_visit;if(!r->player_type_visit)return fail(r);}
    else return fail(r);
    if(r->stores!=first||*visit)return fail(r);
    for(size_t i=first;i<end;++i){
       if(r->slots[i]||original[i].slot!=(MarvelProductOriginalTypeSlot)i)return fail(r);
       if(i==MARVEL_TYPE_SCENE_INFO&&r->scene_static){
          if(r->scene_static_inflight||r->scene_static_complete)return fail(r);
          r->scene_static_inflight=true;
          if(!r->scene_static->initialize(r->scene_static->ctx,r)||
             !marvel_product_original_types_owns_scene_default(r))return fail(r);
          r->scene_static_inflight=false;r->scene_static_complete=true;
       }
       /* Original #36 actual static type setter after .cctor, replacing
          the same source SceneInfoType slot, not a second type backing. */
       r->slots[i]=original+i;++r->stores;
    }
    *visit=++*r->serial;*out=*visit;
    return marvel_product_original_types_owns(r,s,*out)||fail(r);
}
bool marvel_product_original_types_owns(void*u,MarvelProductCtorStep s,uint64_t id)
{
    const MarvelProductOriginalTypeRegistry*r=u;
    if(!live(r)||!id)return false;
    size_t end;
    if(s==MARVEL_CTOR_PLAYER_TYPES){end=4;if(id!=r->player_type_visit)return false;}
    else if(s==MARVEL_CTOR_SCENE_TYPES){end=7;if(id!=r->scene_type_visit||!r->player_type_visit)return false;}
    else return false;
    if(r->stores<end||r->stores>MARVEL_TYPE_SLOT_COUNT||
       (r->scene_static&&r->stores>MARVEL_TYPE_SCENE_INFO&&(!r->scene_static_complete||r->scene_static_inflight||!r->scene_static->owns(r->scene_static->ctx,r))))return false;
    for(size_t i=0;i<r->stores;++i)if(r->slots[i]!=original+i)return false;
    for(size_t i=r->stores;i<MARVEL_TYPE_SLOT_COUNT;++i)if(r->slots[i])return false;
    return true;
}
bool marvel_product_original_types_lookup(const MarvelProductOriginalTypeRegistry*r,MarvelProductOriginalTypeSlot s,const MarvelProductOriginalType**out)
{
    if(!live(r)||!out||(unsigned)s>=MARVEL_TYPE_SLOT_COUNT||r->slots[s]!=original+s||
       !marvel_product_original_types_owns((void*)r,s<MARVEL_TYPE_SCENE_INFO?MARVEL_CTOR_PLAYER_TYPES:MARVEL_CTOR_SCENE_TYPES,
       s<MARVEL_TYPE_SCENE_INFO?r->player_type_visit:r->scene_type_visit))return false;
    *out=r->slots[s];return true;
}
bool marvel_product_original_types_bind_factory(MarvelProductOriginalTypeRegistry*r,MarvelProductOriginalTypeSlot s,
    const MarvelProductOriginalTypeFactory*f)
{
    if(!r||!r->prepared||r->failed||(unsigned)s>=MARVEL_TYPE_SLOT_COUNT||!f||!f->ctx||
       !f->owns_reached_create||!f->construct||!f->owns_instance||r->factories[s].ctx)return false;
    r->factories[s]=*f;return true;
}
bool marvel_product_original_types_construct(MarvelProductOriginalTypeRegistry*r,MarvelProductOriginalTypeSlot s,const void*args,void**out)
{
    const MarvelProductOriginalType*t=NULL;
    if(!out||!marvel_product_original_types_lookup(r,s,&t))return false;
    const MarvelProductOriginalTypeFactory*f=r->factories+s;void*actual=NULL;
    if(!f->ctx||!f->owns_reached_create(f->ctx,t,args)||!f->construct(f->ctx,t,args,&actual)||!actual||
       !f->owns_instance(f->ctx,t,actual))return false;
    *out=actual;return true;
}

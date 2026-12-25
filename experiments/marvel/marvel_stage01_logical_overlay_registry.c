#include "marvel_stage01_logical_overlay_registry.h"
#include <string.h>
static bool same(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool fail(MarvelStage01LogicalOverlayRegistry*o){if(o)o->failed=true;return false;}
static bool live(const MarvelStage01LogicalOverlayRegistry*o,const MarvelStage01RoomOwner*r)
{return o&&o->prepared&&!o->failed&&o->registry&&o->registry->room==r&&!o->registry->failed&&r&&!r->failed&&r->scene&&
   r->scene->nativeMembership==&r->membership&&!r->membership.fault&&o->registry->logical_guid_ctx==o&&o->registry->logical_guid_exists==marvel_stage01_logical_overlay_guid_exists;}
static bool reached(const MarvelStage01LogicalOverlayRegistry*o,const MarvelStage01RoomOwner*r,unsigned ordinal)
{return live(o,r)&&o->owns_actual_phase(o->ctx,r,ordinal);}
bool marvel_stage01_logical_overlay_registry_prepare(MarvelStage01LogicalOverlayRegistry*o,MarvelStage01SourceRegistry*r,MarvelSourceNewGuidOwner*g,uint64_t*serial,void*ctx,bool(*owns)(void*,const MarvelStage01RoomOwner*,unsigned))
{
    if(!o||o->prepared||!r||!r->prepared||r->failed||!r->room||!r->room->scene||!g||!g->source_session||!g->guid_exists||
       !serial||!ctx||!owns||r->logical_guid_exists||r->logical_guid_ctx)return false;
    *o=(MarvelStage01LogicalOverlayRegistry){.registry=r,.guid=g,.serial=serial,.ctx=ctx,.owns_actual_phase=owns,
       .items={{.native=&r->room->scene->backgroundOverlay},{.native=&r->room->scene->foregroundOverlay}},.prepared=true};
    if(!marvel_stage01_source_registry_attach_logical_guids(r,o,marvel_stage01_logical_overlay_guid_exists))return fail(o);
    return true;
}
bool marvel_stage01_logical_overlay_construct(MarvelStage01LogicalOverlayRegistry*o,bool bg,uint64_t*out)
{
    const MarvelStage01RoomOwner*r=o&&o->registry?o->registry->room:NULL;
    if(!reached(o,r,1)||!out||o->inserted>=2||bg!=(o->inserted==0)||(!bg&&o->registered!=1)||!o->serial||*o->serial==UINT64_MAX)return false;
    MarvelStage01LogicalOverlayEntry*x=o->items+(bg?0:1);MarvelCookedGuid id;
    if(x->allocation||!marvel_source_new_guid(o->guid,&id)||same(id,(MarvelCookedGuid){0})||
       (!bg&&same(id,o->items[0].id)))return fail(o);
    x->id=id;x->allocation=++*o->serial;x->inserted=true;
    /* Original non-editor new ColorOverlay inherits base ctor
       StartActive true, Active true; source Reset later applies it. */
    x->source_active=true;
    ++o->inserted;*out=x->allocation;return true;
}
static const MarvelStage01LogicalOverlayEntry*by_native(const MarvelStage01LogicalOverlayRegistry*o,const MarvelStage01RoomOwner*r,const ColorOverlay*n,uint64_t allocation)
{
    if(!live(o,r)||!n||!allocation)return NULL;
    for(size_t i=0;i<o->inserted;++i){
      const MarvelStage01LogicalOverlayEntry*x=o->items+i;
      if(x->native==n&&x->allocation==allocation&&x->inserted&&n==(i?&r->scene->foregroundOverlay:&r->scene->backgroundOverlay))return x;
    }return NULL;
}
bool marvel_stage01_logical_overlay_read_guid(void*u,const MarvelStage01RoomOwner*r,const ColorOverlay*n,uint64_t a,MarvelCookedGuid*out)
{const MarvelStage01LogicalOverlayEntry*x=by_native(u,r,n,a);if(!x||!out)return false;*out=x->id;return true;}
bool marvel_stage01_logical_overlay_owns_insert(void*u,const MarvelStage01RoomOwner*r,const ColorOverlay*n,const char*name,const char*priority,uint64_t a,bool bg)
{
    MarvelStage01LogicalOverlayRegistry*o=u;
    return name&&priority&&by_native(o,r,n,a)==o->items+(bg?0:1)&&
      !strcmp(name,bg?"OVERLAY_BackgroundColorOverlay":"OVERLAY_ForegroundColorOverlay")&&
      !strcmp(priority,bg?"BackgroundFlash":"AboveForegroundVFX");
}
bool marvel_stage01_logical_overlay_clear(void*u,const MarvelStage01SourceRegistry*r,uint64_t old,uint64_t next)
{
    MarvelStage01LogicalOverlayRegistry*o=u;
    if(!o||r!=o->registry||!reached(o,r->room,3)||r->count||o->inserted!=2||o->registered!=2||
       o->generation!=old||old>=next||r->generation!=next||o->clear_visits==UINT64_MAX)return fail(o);
    for(size_t i=0;i<2;++i){MarvelStage01LogicalOverlayEntry*x=o->items+i;
      if(x->source_scene!=r->room->scene||x->registration_generation!=old)return fail(o);
      x->registration_generation=0;
    }
    o->generation=next;o->registered=0;++o->clear_visits;return true;
}
bool marvel_stage01_logical_overlay_set_scene(void*u,const MarvelStage01SourceRegistry*r,const ColorOverlay*n,uint64_t a,MarvelCookedGuid id,uint64_t gen)
{
    MarvelStage01LogicalOverlayRegistry*o=u;
    if(!o||r!=o->registry||!reached(o,r->room,2)||!o->inserted||o->registered>=o->inserted||o->registered>=2||
       gen!=r->generation||!gen||(o->generation&&gen!=o->generation))return fail(o);
    MarvelStage01LogicalOverlayEntry*x=(MarvelStage01LogicalOverlayEntry*)by_native(o,r->room,n,a);
    if(!x||x->registration_generation||!same(id,x->id)||x!=o->items+(o->clear_visits?1-o->registered:o->registered)||
       (x->source_scene&&x->source_scene!=r->room->scene))return fail(o);
    for(size_t i=0;i<r->count;++i)if(same(id,r->rows[i].id))return fail(o);
    x->source_scene=r->room->scene;x->registration_generation=gen;
    o->generation=gen;++o->registered;return true;
}
bool marvel_stage01_logical_overlay_guid_exists(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelStage01LogicalOverlayRegistry*o=u;const MarvelStage01RoomOwner*r=o&&o->registry?o->registry->room:NULL;
    if(!out||!live(o,r))return false;*out=false;
    for(size_t i=0;i<o->inserted;++i){const MarvelStage01LogicalOverlayEntry*x=o->items+i;
      if(by_native(o,r,x->native,x->allocation)!=x)return false;
      if(same(id,x->id))*out=true;
    }return true;
}
bool marvel_stage01_logical_overlay_read_active(void*u,const MarvelStage01RoomOwner*r,uint64_t a,bool*out)
{
    MarvelStage01LogicalOverlayRegistry*o=u;if(!out||!live(o,r)||o->registered!=2||o->generation!=o->registry->generation)return false;
    for(size_t i=0;i<2;++i){const MarvelStage01LogicalOverlayEntry*x=o->items+i;
      if(x->allocation==a&&x->source_scene==r->scene&&x->registration_generation==o->generation){*out=x->source_active;return true;}
    }return false;
}

bool marvel_stage01_logical_overlay_owns_registered(void*u,const MarvelStage01SourceRegistry*r,const ColorOverlay*n,uint64_t a)
{
    MarvelStage01LogicalOverlayRegistry*o=u;
    if(!o||r!=o->registry||o->registered!=2||o->generation!=r->generation)return false;
    const MarvelStage01LogicalOverlayEntry*x=by_native(o,r->room,n,a);
    return x&&x->source_scene==r->room->scene&&x->registration_generation==o->generation;
}

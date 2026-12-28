#include "marvel_stage01_product_player_ground.h"
static bool bound(const MarvelStage01ProductPlayerGround*o){
 const MarvelSourceHeroRuntime*r=o?o->runtime:NULL;
 const MarvelStage01OriginalFrameOwner*f=o?o->frame:NULL;
 const MarvelStage01RoomOwner*room=r&&r->registry?r->registry->room:NULL;
 return o&&r&&r->prepared&&!r->failed&&r->room_hooks&&r->product&&r->product->prepared&&!r->product->failed&&
  !r->product->class_only&&!r->product->pre_context&&!r->product->class_local_scene&&
  r->registry&&r->registry->prepared&&!r->registry->failed&&!r->registry->class_proof&&room&&
  r->product->room==room&&room->phase==MARVEL_STAGE01_ROOM_PUBLISHED&&!room->failed&&
  room->selection.original_story_handoff&&room->room_generation==o->room_generation&&
  f&&f->configured&&!f->failed&&f->room==room&&r->roster.players&&!r->roster.players->class_empty_only;
}
bool marvel_stage01_product_player_ground_prepare(MarvelStage01ProductPlayerGround*o,
 MarvelSourceHeroRuntime*r,const MarvelStage01OriginalFrameOwner*f){
 if(!o||o->runtime||o->frame||o->room_generation||!r||!r->registry||!r->registry->room||!f)return false;
 MarvelStage01ProductPlayerGround v={r,f,r->registry->room->room_generation};
 if(!bound(&v))return false;*o=v;return true;
}
static bool current(MarvelStage01ProductPlayerGround*o,MarvelStage01DetachedBody*b){
 if(!bound(o)||!b||!b->player_info||!b->fixed_hero||!b->source_character_info||
    !b->allocation_generation||!b->common.body_present||!marvel_stage01_common_actor_is_live(&b->common))return false;
 MarvelSourceHeroRuntime*r=o->runtime;const MarvelStage01RoomOwner*room=r->registry->room;Scene*s=room->scene;
 const MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(r,b);
 const MarvelStage01SourceRegistryRow*row=NULL;
 const MarvelSourcePlayer*p=marvel_source_player(r->roster.players,b->player_info);
 MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&r->product->common,&b->player.c);
 MarvelCommonContext c;
 return s&&b->player.c.scene==s&&b->common.character==&b->player.c&&e&&e->registered&&!e->pending&&e->member&&
   e->body==b&&e->allocation==b->allocation_generation&&p&&p->live&&p->local&&p->id==b->player_info&&
   p->current_hero<p->hero_limit&&p->current_hero<MARVEL_SOURCE_HERO_LIMIT&&
   p->heroes[p->current_hero].id==b->fixed_hero&&
   marvel_source_player_character(r->roster.players,p,p->current_hero)==b->source_character_info&&
   a&&a->registered&&a->hero==b&&a->common==&b->common&&a->allocation_generation==b->allocation_generation&&
   marvel_stage01_source_registry_active_scene(r->registry,s)&&
   marvel_stage01_source_registry_find_body(r->registry,&b->player.c.obj,&row)&&row&&row->external&&!row->pending&&
   row->external_owner==r&&row->member_id==e->member&&
   marvel_stage01_product_common_read_context(r->product,&c)&&!c.editor&&!c.network_connected&&
   c.active_scene==s&&c.room_generation==o->room_generation&&
   marvel_stage01_original_frame_actor_current(o->frame,s,&b->player.c.obj,MARVEL_ACTOR_FRAME_TICK);
}
typedef struct GroundVisit {MarvelStage01ProductPlayerGround*owner;MarvelStage01DetachedBody*body;} GroundVisit;
static bool read_base(void*u,bool*out){
 GroundVisit*v=u;
 return current(v->owner,v->body)&&marvel_stage01_common_actor_is_on_ground(&v->body->common,out);
}
static bool read_flight(void*u,bool*out){
 GroundVisit*v=u;
 if(!out||!current(v->owner,v->body))return false;
 /* Actual original Game #9497 simply reads the same materialized
    selected Player's backing field. No authored capability, forced
    selection, or FlightHelper side effect substitutes for this read. */
 *out=v->body->source_is_flying;return true;
}
bool marvel_stage01_product_player_ground_read(void*u,MarvelStage01DetachedBody*b,bool*out){
 MarvelStage01ProductPlayerGround*o=u;GroundVisit v={o,b};
 return marvel_source_player_ground_order(&v,read_base,read_flight,out);
}

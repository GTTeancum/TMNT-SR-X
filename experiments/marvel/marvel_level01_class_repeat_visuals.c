#include "marvel_level01_class_repeat_visuals.h"
#include <string.h>
static bool live(MarvelLevel01ClassRepeatVisuals*v,const MarvelStage01RoomOwner*r)
{return v&&v->prepared&&v->scope&&v->scope->proof&&r==&v->scope->proof->room&&r->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&
 v->scope->common&&v->scope->common->class_local_scene&&v->scope->common->class_loading&&gContextLoading&&v->scope->init_active&&v->scope->registry.room==r&&!v->scope->registry.failed;}
static bool phase(void*u,const MarvelStage01RoomOwner*r,unsigned p){MarvelLevel01ClassRepeatVisuals*v=u;return live(v,r)&&v->phase==p;}
static bool guid(void*u,const MarvelStage01RoomOwner*r,const ColorOverlay*n,uint64_t a,MarvelCookedGuid*out)
{MarvelLevel01ClassRepeatVisuals*v=u;return live(v,r)&&marvel_stage01_logical_overlay_read_guid(&v->registry,r,n,a,out);}
static bool insert(void*u,const MarvelStage01RoomOwner*r,const ColorOverlay*n,const char*name,const char*priority,uint64_t a,bool bg)
{MarvelLevel01ClassRepeatVisuals*v=u;return live(v,r)&&marvel_stage01_logical_overlay_owns_insert(&v->registry,r,n,name,priority,a,bg);}
static bool clear_source(void*u,const MarvelStage01SourceRegistry*r,uint64_t old,uint64_t next)
{MarvelLevel01ClassRepeatVisuals*v=u;return phase(u,r->room,3)&&marvel_stage01_logical_overlay_clear(&v->registry,r,old,next);}
static bool scene(void*u,const MarvelStage01SourceRegistry*r,const ColorOverlay*n,uint64_t a,MarvelCookedGuid id,uint64_t g)
{MarvelLevel01ClassRepeatVisuals*v=u;return phase(u,r->room,2)&&marvel_stage01_logical_overlay_set_scene(&v->registry,r,n,a,id,g);}
static bool visit(void*u,const MarvelStage01RoomOwner*r,uint64_t a,MarvelLevel01BasicSourceVisit source){
 MarvelLevel01ClassRepeatVisuals*v=u;if(!live(v,r)||!a||v->phase!=10u+(unsigned)source)return false;
 if(source==MARVEL_BASIC_SOURCE_INIT)return !v->scope->reset_active&&v->scope->common->active_scene_stores==1;
 return v->scope->reset_active&&v->scope->common->active_scene_stores==(v->repeat_begun?3u:2u);
}
static bool ambient(void*u,const MarvelStage01RoomOwner*r,uint64_t a,uint8_t rgba[4]){
 MarvelLevel01ClassRepeatVisuals*v=u;bool active;if(!visit(u,r,a,MARVEL_BASIC_SOURCE_RESET)||!marvel_stage01_logical_overlay_read_active(&v->registry,r,a,&active))return false;
 /* Original ColorOverlay and Playfield constructors no InitialAmbientColor
  * write, source CLR transparent. This reset-only class scope reaches no
  * subsequent source runtime ambient setter. */
 memset(rgba,0,4);return true;
}
static bool invalidate(void*u,const MarvelStage01RoomOwner*r,uint64_t a,const ColorOverlay*n)
{MarvelLevel01ClassRepeatVisuals*v=u;return visit(u,r,a,MARVEL_BASIC_SOURCE_RESET)&&v->collision&&marvel_source_gameobject_invalidate_overlay(v->collision,n,a,v->scope->common->collision_invalidation_disabled);}
static bool active(void*u,const MarvelStage01RoomOwner*r,uint64_t a,bool*out)
{MarvelLevel01ClassRepeatVisuals*v=u;return live(v,r)&&marvel_stage01_logical_overlay_read_active(&v->registry,r,a,out);}
static bool visibility(void*u,const Scene*s,Rect r,bool*out){MarvelLevel01ClassRepeatVisuals*v=u;return v&&marvel_stage01_class_local_scope_visible_rect(v->scope,s,r,out);}
static bool no_focus(void*u,const MarvelStage01RoomOwner*r,uint64_t a,MarvelLevel01SourceFocusVisit v){(void)u;(void)r;(void)a;(void)v;return false;}
static bool collision_owns(void*u,const MarvelStage01SourceRegistry*r,const ColorOverlay*n,uint64_t a)
{MarvelLevel01ClassRepeatVisuals*v=u;return v&&marvel_stage01_logical_overlay_owns_registered(&v->registry,r,n,a);}
static bool no_query(void*u,const MarvelStage01SourceRegistry*r,const ColorOverlay*n,uint64_t a,bool*active,bool*authority)
{(void)u;(void)r;(void)n;(void)a;(void)active;(void)authority;return false; /* true Reset-only source scope no attack query */}
bool marvel_level01_class_repeat_visuals_clear(MarvelLevel01ClassRepeatVisuals*v,const MarvelStage01SourceRegistry*r,uint64_t g){
 if(!v||!r||!live(v,r->room)||v->phase||v->scope->common->active_scene_stores<2)return false;
 v->phase=3;bool ok=marvel_level01_product_overlay_clear_registry(&v->overlays,r,g);v->phase=0;return ok;
}
bool marvel_level01_class_repeat_visuals_set(MarvelLevel01ClassRepeatVisuals*v,const MarvelStage01SourceRegistry*r,size_t order,uint64_t g){
 if(!v||!r||!live(v,r->room)||v->phase)return false;
 v->phase=2;bool ok=marvel_level01_product_overlay_set_scene(&v->overlays,r,order,g);v->phase=0;return ok;
}
static bool first_clear(void*u,const MarvelStage01SourceRegistry*r,uint64_t old,uint64_t next){
 MarvelLevel01ClassRepeatVisuals*v=u;
 return v&&old==v->overlays.registry_generation&&v->scope->common->active_scene_stores==2&&
   marvel_level01_class_repeat_visuals_clear(v,r,next)&&marvel_level01_class_repeat_visuals_set(v,r,0,next)&&marvel_level01_class_repeat_visuals_set(v,r,1,next);
}
static bool logical_visit(MarvelLevel01ClassRepeatVisuals*v,size_t order,MarvelLevel01BasicSourceVisit s){
 if(!v||order>=2||v->phase||!v->scope||!live(v,&v->scope->proof->room))return false;
 v->phase=10u+(unsigned)s;bool ok=marvel_level01_product_overlay_visit(&v->overlays,v->overlays.items[1-order].allocation,s);v->phase=0;
 if(ok){if(s==MARVEL_BASIC_SOURCE_INIT)v->overlay_inits++;else if(s==MARVEL_BASIC_SOURCE_RESET)v->overlay_resets++;else if(s==MARVEL_BASIC_SOURCE_POSTRESET)v->overlay_postresets++;else if(s==MARVEL_BASIC_SOURCE_VISIBILITY)v->overlay_visibility++;}return ok;
}
bool marvel_level01_class_repeat_visuals_prepare(MarvelLevel01ClassRepeatVisuals*v,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,
 MarvelLevel01ClassBasicOwner*b,MarvelLevel01TextureResetOwner*t,MarvelSourceNewGuidOwner*g,uint64_t*serial,MarvelSourceGameObjectCollisionCache*cache){
 if(!v||v->prepared||!s||!s->proof||!k||!b||!t||!g||!serial||!cache||!cache->prepared||!cache->reset_only||cache->registry!=&s->registry||
    !s->init_active||s->reset_active||s->common->active_scene_stores!=1||s->proof->initialized||!gContextLoading)return false;
 *v=(MarvelLevel01ClassRepeatVisuals){.scope=s,.visual=k,.basics=b,.textures=t,.collision=cache,.prepared=true};
 if(!marvel_stage01_logical_overlay_registry_prepare(&v->registry,&s->registry,g,serial,v,phase))return false;
 MarvelLevel01ProductOverlayOps ops={.ctx=v,.read_actual_overlay_guid=guid,.owns_actual_insert=insert,.owns_actual_lifecycle=visit,
  .read_original_initial_ambient=ambient,.record_original_overlay_invalidation=invalidate,.owns_actual_overlay_registry_clear=clear_source,
  .owns_actual_overlay_set_scene=scene,.read_actual_overlay_active=active,.read_actual_visible_rect=visibility,.owns_actual_focus=no_focus};
 v->collision_ops=(MarvelSourceOverlayCollisionOps){v,collision_owns,no_query};
 if(!marvel_level01_class_overlay_prepare(&v->overlays,s,ops)||!marvel_level01_product_overlay_bind_registry(&v->overlays,&s->registry)||
    !marvel_stage01_source_registry_set_logical_rebuild(&s->registry,v,first_clear)||!marvel_source_gameobject_collision_bind_overlays(cache,&v->collision_ops))return false;
 /* Original Playfield.Init inserts BG and immediately SetScene,
  * then FG and immediately SetScene; Layer.Init FG then BG. */
 for(size_t i=0;i<2;i++){uint64_t a=0;v->phase=1;bool ok=marvel_stage01_logical_overlay_construct(&v->registry,i==0,&a)&&
    marvel_level01_product_overlay_insert(&v->overlays,i==0,a);v->phase=0;
    if(!ok||!marvel_level01_class_repeat_visuals_set(v,&s->registry,1-i,s->registry.generation))return false;}
 if(!logical_visit(v,0,MARVEL_BASIC_SOURCE_INIT)||!logical_visit(v,1,MARVEL_BASIC_SOURCE_INIT))return false;
 v->first_ready=true;return true;
}
bool marvel_level01_class_repeat_visuals_first_reset_tail(MarvelLevel01ClassRepeatVisuals*v,const MarvelStage01NativeClassBatch*b)
{return v&&b&&b->proof==v->scope->proof&&v->first_ready&&!v->repeat_begun&&!v->overlay_resets&&b->reset==412&&
 logical_visit(v,1,MARVEL_BASIC_SOURCE_RESET)&&logical_visit(v,0,MARVEL_BASIC_SOURCE_RESET);}
bool marvel_level01_class_repeat_visuals_first_postreset_tail(MarvelLevel01ClassRepeatVisuals*v)
{return v&&v->first_ready&&!v->repeat_begun&&v->overlay_resets==2&&!v->overlay_postresets&&logical_visit(v,1,MARVEL_BASIC_SOURCE_POSTRESET)&&logical_visit(v,0,MARVEL_BASIC_SOURCE_POSTRESET);}
bool marvel_level01_class_repeat_visuals_visibility(MarvelLevel01ClassRepeatVisuals*v)
{return v&&v->overlay_resets==v->overlay_postresets&&v->overlay_visibility+2==v->overlay_resets&&logical_visit(v,0,MARVEL_BASIC_SOURCE_VISIBILITY)&&logical_visit(v,1,MARVEL_BASIC_SOURCE_VISIBILITY);}
bool marvel_level01_class_repeat_visuals_begin(MarvelLevel01ClassRepeatVisuals*v,MarvelStage01ClassRepeatReset*r){
 if(!v||!r||v->repeat||!v->first_ready||v->overlay_resets!=2||v->overlay_postresets!=2||v->overlay_visibility!=2||!marvel_stage01_class_repeat_owns_reset(r,v->scope,2))return false;
 if(!marvel_level01_class_basic_begin_repeat(v->basics,v->scope,r,marvel_stage01_class_repeat_owns_reset)||
    !marvel_level01_texture_repeat_begin(v->textures,v->scope,v->visual,r,marvel_stage01_class_repeat_owns_reset))return false;
 v->repeat=r;v->repeat_begun=true;return true;
}
bool marvel_level01_class_repeat_visuals_finish(MarvelLevel01ClassRepeatVisuals*v,size_t physical)
{return v&&v->repeat_begun&&v->overlay_resets==4&&marvel_level01_class_basic_finish_repeat(v->basics)&&marvel_level01_texture_repeat_finish(v->textures,v->scope,v->visual,physical);}
bool marvel_level01_class_repeat_visuals_texture(MarvelLevel01ClassRepeatVisuals*v,size_t i)
{return v&&v->repeat_begun&&marvel_level01_texture_repeat_one(v->textures,v->scope,v->visual,i);}
bool marvel_level01_class_repeat_visuals_overlay_reset(MarvelLevel01ClassRepeatVisuals*v,size_t i)
{return v&&v->repeat_begun&&marvel_stage01_class_repeat_owns_reset(v->repeat,v->scope,2)&&logical_visit(v,i,MARVEL_BASIC_SOURCE_RESET);}
bool marvel_level01_class_repeat_visuals_overlay_postreset(MarvelLevel01ClassRepeatVisuals*v,size_t i)
{return v&&v->repeat_begun&&marvel_stage01_class_repeat_owns_reset(v->repeat,v->scope,2)&&logical_visit(v,i,MARVEL_BASIC_SOURCE_POSTRESET);}

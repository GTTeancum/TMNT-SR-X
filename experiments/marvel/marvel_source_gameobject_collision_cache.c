#include "marvel_source_gameobject_collision_cache.h"
#include <stdlib.h>
#include <string.h>
static bool fail(MarvelSourceGameObjectCollisionCache*c){if(c)c->failed=true;return false;}
static bool same(MarvelSourceGameObjectRef a,MarvelSourceGameObjectRef b){
 return a.physical==b.physical&&a.texture==b.texture&&a.overlay==b.overlay&&a.lifetime==b.lifetime&&a.room_generation==b.room_generation;
}
static size_t find(const MarvelSourceGameObjectList*l,MarvelSourceGameObjectRef r){for(size_t i=0;i<l->count;i++)if(same(l->rows[i],r))return i;return l->count;}
static bool add(MarvelSourceGameObjectList*l,MarvelSourceGameObjectRef r){if(find(l,r)!=l->count)return true;if(l->count>=l->capacity)return false;l->rows[l->count++]=r;return true;}
static void remove_ref(MarvelSourceGameObjectList*l,MarvelSourceGameObjectRef r){size_t i=find(l,r);if(i==l->count)return;
 memmove(l->rows+i,l->rows+i+1,(l->count-i-1)*sizeof(*l->rows));--l->count;}
static bool live(const MarvelSourceGameObjectCollisionCache*c){return c&&c->prepared&&!c->failed&&c->registry&&c->registry->prepared&&!c->registry->failed&&
 c->registry->room&&c->registry->room->scene==c->scene&&c->registry->room->room_generation==c->room_generation;}
static bool active(const MarvelSourceGameObjectCollisionCache*c){return live(c)&&marvel_stage01_source_registry_active_scene(c->registry,c->scene);}
static bool prepare(MarvelSourceGameObjectCollisionCache*c,const MarvelStage01SourceRegistry*r,
 const MarvelSourceGameObjectCacheOps*ops,size_t cap,bool reset_only){
 if(!c||c->prepared||!r||!r->prepared||r->failed||!r->room||!r->room->scene||!r->room->room_generation||!ops||
   (reset_only?(!r->class_proof||!ops->read_actual_allocation_lifetime):
    (!ops->read_physical||!ops->read_texture_active_authority||!ops->default_type||!ops->box_count||!ops->box_type||!ops->box_empty))||
   !cap||cap>SIZE_MAX/5u/sizeof(MarvelSourceGameObjectRef))return false;
 MarvelSourceGameObjectRef*p=calloc(5u*cap,sizeof(*p));if(!p)return false;
 *c=(MarvelSourceGameObjectCollisionCache){.registry=r,.scene=r->room->scene,.room_generation=r->room->room_generation,
  .ops=ops,.storage=p,.prepared=true,.reset_only=reset_only,
  .invalidated={p,0,cap},.defender={p+cap,0,cap},.enemy={p+2*cap,0,cap},.friendly={p+3*cap,0,cap},.attacker={p+4*cap,0,cap}};
 return true;
}
bool marvel_source_gameobject_collision_prepare(MarvelSourceGameObjectCollisionCache*c,const MarvelStage01SourceRegistry*r,
 const MarvelSourceGameObjectCacheOps*ops,size_t cap){return prepare(c,r,ops,cap,false);}
bool marvel_source_gameobject_collision_prepare_reset_only(MarvelSourceGameObjectCollisionCache*c,const MarvelStage01SourceRegistry*r,
 const MarvelSourceGameObjectCacheOps*ops,size_t cap){return prepare(c,r,ops,cap,true);}
bool marvel_source_gameobject_collision_bind_bodies(MarvelSourceGameObjectCollisionCache*c,MarvelSourceCollisionCache*b){
 if(!live(c)||c->bodies||!b||!b->prepared||b->failed||b->active_scene!=c->scene||b->scene_generation!=c->room_generation)return false;
 c->bodies=b;return true;
}
static bool physical_lifetime(const MarvelSourceGameObjectCollisionCache*c,const SceneObject*o,uint64_t*out){
 if(!active(c)||!o||!out)return false;
 const MarvelStage01SourceRegistryRow*r=NULL;uint64_t incarnation=0;
 const bool member=o->index>=0&&o->index<c->scene->objectCount&&c->scene->objects[o->index]==o&&c->scene->nativeMembership&&
   marvel_stage01_source_registry_find_body(c->registry,o,&r)&&r&&r->body==o&&!r->texture&&
   sceneNativeMembershipRead(c->scene->nativeMembership,c->scene,o,&incarnation)&&incarnation;
 if(member&&!r->external&&!r->pooled&&!o->pooled){*out=incarnation;return true;}
 /* Original CLR reference stays same across pool detach/reattach;
  * native membership incarnation may change. Authenticate actual
  * stable allocation owner for any external/pool/withdrawn object,
  * not a new numeric source identity from each registration. */
 return c->ops->read_actual_allocation_lifetime&&c->ops->read_actual_allocation_lifetime(c->ops->ctx,o,out)&&*out;
}
static bool texture(const MarvelSourceGameObjectCollisionCache*c,size_t i,const MarvelStage01TypedActor**out){
 if(!active(c)||!out||!c->registry->room->plan||!c->registry->room->plan->catalog||
   i>=c->registry->room->plan->catalog->object_count||!c->registry->owns_static_texture)return false;
 const MarvelStage01TypedActor*a=c->registry->room->plan->catalog->objects+i;
 if(!a->is_texture||!c->registry->owns_static_texture(c->registry->texture_ctx,c->registry->room,i,a))return false;
 size_t matches=0;
 for(size_t j=0;j<c->registry->count;j++){
  const MarvelStage01SourceRegistryRow*r=c->registry->rows+j;
  if(r->source==a){if(!r->texture||r->body||r->member_id||r->external||r->pending||r->pooled)return false;++matches;}
 }
 if(matches!=1)return false;*out=a;return true;
}
bool marvel_source_gameobject_collision_bind_overlays(MarvelSourceGameObjectCollisionCache*c,const MarvelSourceOverlayCollisionOps*o)
{
 if(!live(c)||c->overlay_ops||!o||!o->ctx||!o->owns_actual_overlay||(!c->reset_only&&!o->read_active_authority))return false;
 c->overlay_ops=o;return true;
}
bool marvel_source_gameobject_invalidate_overlay(MarvelSourceGameObjectCollisionCache*c,const ColorOverlay*o,uint64_t life,bool disable)
{
 if(!live(c)||c->updating)return false;
 if(disable)return true; /* original early DisableInvalidate */
 if(!active(c)||!o||!life||!c->overlay_ops||
    !c->overlay_ops->owns_actual_overlay(c->overlay_ops->ctx,c->registry,o,life))return fail(c);
 return add(&c->invalidated,(MarvelSourceGameObjectRef){.lifetime=life,.room_generation=c->room_generation,.overlay=o})||fail(c);
}
bool marvel_source_gameobject_invalidate_physical(MarvelSourceGameObjectCollisionCache*c,SceneObject*o,bool disable){
 if(!live(c)||c->updating)return false;if(disable)return true;
 uint64_t life;
 if(!physical_lifetime(c,o,&life))return fail(c);
 /* Original HashSet Add retains first insertion order, same source
  * object pointer/lifetime unaffected by source Registry GUID rebind. */
 return add(&c->invalidated,(MarvelSourceGameObjectRef){.physical=o,.lifetime=life,.room_generation=c->room_generation})||fail(c);
}
bool marvel_source_gameobject_invalidate_texture(MarvelSourceGameObjectCollisionCache*c,size_t i,bool disable){
 if(!live(c)||c->updating)return false;if(disable)return true;
 const MarvelStage01TypedActor*a=NULL;if(!texture(c,i,&a))return fail(c);
 return add(&c->invalidated,(MarvelSourceGameObjectRef){.texture=a,.texture_ordinal=i,.lifetime=c->room_generation,.room_generation=c->room_generation})||fail(c);
}
bool marvel_source_gameobject_collision_reset_lists(MarvelSourceGameObjectCollisionCache*c){
 if(!active(c)||c->updating||c->reset_visits==UINT64_MAX)return false;
 c->defender.count=c->enemy.count=c->friendly.count=c->attacker.count=0;
 ++c->reset_visits;return true; /* source _invalidatedObjects untouched */
}
static bool read_state(MarvelSourceGameObjectCollisionCache*c,const MarvelSourceGameObjectRef*r,MarvelSourceGameObjectState*out){
 if(!r||!out||r->room_generation!=c->room_generation)return false;
 memset(out,0,sizeof(*out));
 if(r->overlay){
  return !r->physical&&!r->texture&&r->lifetime&&c->overlay_ops&&c->overlay_ops->read_active_authority&&
    c->overlay_ops->owns_actual_overlay(c->overlay_ops->ctx,c->registry,r->overlay,r->lifetime)&&
    c->overlay_ops->read_active_authority(c->overlay_ops->ctx,c->registry,r->overlay,r->lifetime,&out->active,&out->authority);
 }
 if(r->texture){
  const MarvelStage01TypedActor*a=NULL;
  /* Actual original TextureGameObject inherits GameObject2d non-body,
   * no dynamic boxes and base Attack/VulnerabilityBoxCount returns0.
   * Actual retained logical source state still supplies Active/authority. */
  return !r->physical&&!r->overlay&&r->lifetime==c->room_generation&&texture(c,r->texture_ordinal,&a)&&a==r->texture&&
    c->ops->read_texture_active_authority(c->ops->ctx,r,&out->active,&out->authority);
 }
 uint64_t life;
 return r->physical&&physical_lifetime(c,r->physical,&life)&&life==r->lifetime&&
  c->ops->read_physical(c->ops->ctx,r,out)&&(!out->has_body||(out->body.actual_body&&out->body.object==r->physical&&out->body.allocation));
}
static bool boxes(MarvelSourceGameObjectCollisionCache*c,const MarvelSourceGameObjectRef*r,const MarvelSourceGameObjectState*s,bool attack,uint32_t*type,bool*empty){
 *type=0;*empty=true;
 if(!s->authority&&(!s->local_players_authoritative||s->is_player))return true;
 if(r->texture||r->overlay)return true; /* actual inherited base count0, non-body */
 if(s->has_dynamic_boxes){*empty=false;return c->ops->default_type(c->ops->ctx,r,attack,type);}
 size_t n;
 if(!c->ops->box_count(c->ops->ctx,r,attack,&n)||n>INT32_MAX)return false;
 for(size_t i=0;i<n;i++){
  uint32_t mask;
  if(!c->ops->box_type(c->ops->ctx,r,attack,i,&mask))return false;
  *type|=mask;
  /* Source only queries actual box Rectangle.GetIsEmpty while all
   * preceding boxes were empty; type visit always occurs. */
  if(*empty&&!c->ops->box_empty(c->ops->ctx,r,attack,i,true,empty))return false;
 }
 return true;
}
bool marvel_source_gameobject_update_attack_cache(MarvelSourceGameObjectCollisionCache*c){
 if(!active(c)||c->reset_only||c->updating||!c->bodies||c->update_visits==UINT64_MAX)return false;
 c->updating=true;
 for(size_t i=0;i<c->invalidated.count;i++){
  MarvelSourceGameObjectRef r=c->invalidated.rows[i];MarvelSourceGameObjectState s;bool disabled=false,empty;uint32_t type;
  if(!read_state(c,&r,&s))return fail(c);
  if(s.has_body){
   MarvelSourceCollisionBodyState b;
   if(!marvel_source_collision_cache_read(c->bodies,&s.body,&b)||
      !marvel_source_collision_cache_invalidate(c->bodies,s.body,false))return fail(c);
   disabled=!b.enabled;
  }
  if(!boxes(c,&r,&s,false,&type,&empty))return fail(c);
  if(!s.active||!type||empty){
   remove_ref(&c->defender,r);remove_ref(&c->enemy,r);remove_ref(&c->friendly,r);
  }else{
   /* Original source cache adds category on matching bits. It does
    * NOT remove a previously stored category on active opposite-type
    * invalidation; removes all on actual inactive/type0/empty. */
   if(!add(&c->defender,r)||((type&132u)&&!add(&c->enemy,r))||((type&2u)&&!add(&c->friendly,r)))return fail(c);
  }
  if(!boxes(c,&r,&s,true,&type,&empty))return fail(c);
  if(!s.active||disabled||!type||empty)remove_ref(&c->attacker,r);
  else if(!add(&c->attacker,r))return fail(c);
 }
 c->invalidated.count=0;c->updating=false;++c->update_visits;return true;
}
void marvel_source_gameobject_collision_release(MarvelSourceGameObjectCollisionCache*c){if(c){free(c->storage);memset(c,0,sizeof(*c));}}


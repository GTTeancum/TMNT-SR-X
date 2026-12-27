#include "marvel_prologue_collision_manager.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
#include <limits.h>
static bool fail(MarvelPrologueCollisionManager*r){if(r)r->failed=true;return false;}
static bool live(const MarvelPrologueCollisionManager*r,MarvelPrologueCollisionVisit v,unsigned round){
 return r&&r->prepared&&!r->failed&&r->ops&&r->scene&&r->stage_owner&&r->registry&&r->actual_collision_manager&&r->context&&r->ticket&&r->scene_id&&r->generation&&
   r->thread_lock&&r->body_cache&&r->body_cache->prepared&&!r->body_cache->failed&&r->body_cache->active_scene==r->scene&&r->body_cache->scene_generation==r->generation&&
   r->ops->owns_actual_body_cache(r->ops->ctx,r,r->body_cache,r->thread_lock)&&r->ops->owns_actual_visit(r->ops->ctx,r,v,round);
}
static bool dictionary(MarvelPrologueCollisionManager*r){
 return r->initialized&&r->none.count==0&&r->all.count==0&&r->ops->owns_original_type_dictionary(r->ops->ctx,r,r->keys,r->type_lists,13);
}
static bool body(MarvelPrologueCollisionManager*r,const MarvelSourceCollisionBodyRef*b){
 return b&&b->actual_body&&b->object&&b->allocation&&r->ops->owns_actual_body(r->ops->ctx,r,b);
}
static bool list(MarvelPrologueCollisionManager*r,const MarvelSourceCollisionList*l){
 if(l->count>l->capacity||(!l->rows&&l->count))return false;
 for(size_t i=0;i<l->count;i++)if(!body(r,l->rows+i))return false;
 return true;
}
bool marvel_prologue_collision_manager_prepare(MarvelPrologueCollisionManager*r,const MarvelPrologueCollisionManagerOps*o,const void*stage,const void*registry,const void*manager,Scene*s,uint64_t c,uint64_t t,uint64_t id,uint64_t gen,SDL_mutex*lock,MarvelSourceCollisionCache*b)
{
 if(!r||r->prepared||!o||!stage||!registry||!manager||!s||!c||!t||!id||!gen||!lock||!b||!b->prepared||b->reset_visits||
    !o->owns_actual_visit||!o->owns_actual_body_cache||!o->owns_actual_body||!o->read_disable_invalidate||!o->clear_original_type_dictionary||
    !o->add_original_type_list||!o->owns_original_type_dictionary||!o->owns_actual_damage_reset||!o->read_logical_pending_count||
    !o->clear_actual_logical_list||!o->owns_cleared_logical_list||!o->read_editor||!o->read_pose||
    !o->read_displacement_position||!o->set_body_position||!o->set_displacement_position||!o->read_same_owner_body_component||
    !o->set_owner_position||!o->on_collision||!o->solve_collision)return false;
 *r=(MarvelPrologueCollisionManager){.ops=o,.stage_owner=stage,.registry=registry,.actual_collision_manager=manager,.scene=s,.context=c,.ticket=t,.scene_id=id,.generation=gen,.thread_lock=lock,.body_cache=b,.prepared=true};
 return live(r,MPCM_INIT,0)||fail(r);
}
bool marvel_prologue_collision_manager_init(MarvelPrologueCollisionManager*r){
 if(!live(r,MPCM_INIT,0)||r->initialized||!r->ops->clear_original_type_dictionary(r->ops->ctx,r))return fail(r);
 /* Original Enum.GetValues sorted unsigned: NONE, eleven 1-bit enum
    values, ALL. None/All are actual separate empty list objects, never
    populated by source bit iteration. Actual registration callbacks
    retain native source dictionary membership, no synthetic appearance. */
 r->keys[0]=0;r->type_lists[0]=&r->none;
 for(unsigned i=0;i<11;i++){r->keys[i+1]=(uint16_t)(1u<<i);r->type_lists[i+1]=&r->body_cache->type[i];}
 r->keys[12]=65535;r->type_lists[12]=&r->all;
 for(unsigned i=0;i<13;i++)if(r->type_lists[i]->count||!r->ops->add_original_type_list(r->ops->ctx,r,r->keys[i],r->type_lists[i]))return fail(r);
 r->initialized=true;return dictionary(r)&&live(r,MPCM_INIT,0)||fail(r);
}
bool marvel_prologue_collision_manager_bind_playfield(MarvelPrologueCollisionManager*r,MarvelProloguePlayfieldRuntime*p){
 if(!live(r,MPCM_BIND_PLAYFIELD,0)||!dictionary(r)||r->playfield||!p||!p->prepared||p->failed||p->scene!=r->scene||
    p->stage_owner!=r->stage_owner||p->actual_registry!=r->registry||p->context!=r->context||p->ticket!=r->ticket||p->scene_id!=r->scene_id)return fail(r);
 r->playfield=p;return true;
}
bool marvel_prologue_collision_manager_invalidate(MarvelPrologueCollisionManager*r,MarvelSourceCollisionBodyRef b){
 if(!live(r,MPCM_INVALIDATE,0))return fail(r);bool disabled;
 if(!r->ops->read_disable_invalidate(r->ops->ctx,&disabled))return fail(r);
 if(disabled)return true; /* #13558 original early flag */
 if(!b.actual_body)return true; /* original null RigidBody early return */
 if(!body(r,&b)||SDL_LockMutex(r->thread_lock))return fail(r);
 bool ok=marvel_source_collision_cache_invalidate(r->body_cache,b,false);
 if(SDL_UnlockMutex(r->thread_lock))ok=false;
 return ok||fail(r);
}
static bool pose(void*u,const MarvelSourceCollisionBodyRef*b,MarvelSourceBodyCollisionPose*out){MarvelPrologueCollisionManager*r=u;return body(r,b)&&r->ops->read_pose(r->ops->ctx,b,out);}
static bool displacement(void*u,const MarvelSourceCollisionBodyRef*b,Vec3*out){MarvelPrologueCollisionManager*r=u;return body(r,b)&&r->ops->read_displacement_position(r->ops->ctx,b,out);}
static bool commit(void*u,const MarvelSourceCollisionBodyRef*b,Vec3 p){MarvelPrologueCollisionManager*r=u;bool same;
 return body(r,b)&&r->ops->set_body_position(r->ops->ctx,b,p)&&r->ops->set_displacement_position(r->ops->ctx,b,p)&&
    r->ops->read_same_owner_body_component(r->ops->ctx,b,&same)&&(!same||r->ops->set_owner_position(r->ops->ctx,b,p));
}
static bool hit(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,bool*out){MarvelPrologueCollisionManager*r=u;return body(r,a)&&body(r,b)&&r->ops->on_collision(r->ops->ctx,a,b,out);}
static bool solve(void*u,const MarvelSourceCollisionBodyRef*a,const MarvelSourceCollisionBodyRef*b,Vec3*p,Vec3 d,bool y,bool*s,Vec3*cor,uint32_t*n){MarvelPrologueCollisionManager*r=u;return body(r,a)&&body(r,b)&&r->ops->solve_collision(r->ops->ctx,a,b,p,d,y,s,cor,n);}
bool marvel_prologue_collision_manager_reset(MarvelPrologueCollisionManager*r,unsigned round,MarvelPrologueCollisionResetReceipt*out){
 if(!out||!round||!live(r,MPCM_RESET,round)||!dictionary(r)||r->reset_live||r->last.round==UINT_MAX||round!=r->last.round+1||
    !r->playfield||!marvel_prologue_playfield_runtime_owns_collision_reset(r->playfield,round)||r->playfield->native.map!=r->scene->map||
    !r->ops->owns_actual_damage_reset(r->ops->ctx,r,round))return fail(r);
 MarvelSourceCollisionCache*c=r->body_cache;const MarvelPrologueCollisionManagerOps*o=r->ops;void*u=o->ctx;
 if(c->reset_visits!=r->last.round||c->update_visits==UINT64_MAX||c->updating||!list(r,&c->active)||!list(r,&c->need_test)||!list(r,&c->invalidated))return fail(r);
 MarvelPrologueCollisionResetReceipt v={.round=round,.pending_rigid_before=c->invalidated.count};
 uint64_t update_before=c->update_visits;size_t need=c->need_test.count;if(!o->read_logical_pending_count(u,r,&v.pending_objects_before))return fail(r);
 r->reset_live=true;
 /* Exact #13534 active first, actual dictionary.Values list order,
    then four distinct source logical lists and timing. */
 c->active.count=0;
 for(unsigned i=0;i<13;i++){if(!list(r,r->type_lists[i]))return fail(r);r->type_lists[i]->count=0;}
 for(unsigned i=0;i<4;i++)if(!o->clear_actual_logical_list(u,r,(MarvelPrologueLogicalList)i)||!o->owns_cleared_logical_list(u,r,(MarvelPrologueLogicalList)i))return fail(r);
 size_t pending=0;if(!o->read_logical_pending_count(u,r,&pending)||pending!=v.pending_objects_before||c->invalidated.count!=v.pending_rigid_before||
    c->need_test.count!=need||!marvel_source_collision_cache_reset_timing(c,r->scene,r->generation))return fail(r);
 bool editor;if(!o->read_editor(u,&editor)||editor)return fail(r);
 /* Actual #13559 lock bracket around retained invalidated rigid body
    set, original existing source kernel does not remove need_test. */
 if(SDL_LockMutex(r->thread_lock))return fail(r);
 bool ok=marvel_source_collision_cache_update(c,r->scene,r->generation);
 if(SDL_UnlockMutex(r->thread_lock))ok=false;
 if(!ok||c->reset_visits!=round||c->update_visits!=update_before+1||!dictionary(r)||!list(r,&c->active)||!list(r,&c->need_test))return fail(r);
 /* #13540 counters cleared independently, source solver first Y then X,
    actual Displacement.Position distinct from RigidBody.Position. */
 c->body_collision_tests=c->body_collision_count=0;
 const MarvelSourceBodyCollisionOps ops={.ctx=r,.read_pose=pose,.commit_position=commit,.on_collision=hit,.solve=solve,.read_original_displacement_position=displacement};
 MarvelSourceBodyCollisionStats stats={0};
 if(!marvel_source_body_collisions(c,&ops,&stats)||!live(r,MPCM_RESET,round)||!dictionary(r))return fail(r);
 c->body_collision_tests=stats.tests;c->body_collision_count=stats.contacts;
 v.tests=stats.tests;v.contacts=stats.contacts;v.body_updates=c->update_visits;v.pending_rigid_after=c->invalidated.count;
 if(!o->read_logical_pending_count(u,r,&v.pending_objects_after))return fail(r);
 v.need_test=c->need_test.count;v.active=c->active.count;
 for(unsigned i=0;i<13;i++)v.types[i]=r->type_lists[i]->count;
 v.complete=true;r->last=v;r->reset_live=false;*out=v;return true;
}
#endif

#include "marvel_product_scene_open_owner.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>
static bool fail(MarvelProductSceneOpenOwner*o){if(o)o->failed=true;return false;}
static bool root(const MarvelProductSceneOpenOwner*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->process&&o->process->prepared&&!o->process->failed&&
   o->process->generation==o->generation&&o->common&&!o->common->class_only&&!o->common->class_local_scene&&
   o->ops->owns_actual_process(o->ops->ctx,o->process);
}
static bool live(const MarvelProductSceneOpenOwner*o){return root(o)&&o->list_ready&&o->monitor&&o->list_identity;}
static bool null_ref(const MarvelProductSceneOpenRef*r){
 return r&&marvel_scene_open_key_null(r->key)&&!r->scene&&!r->native_lifetime;
}
static bool equal(const MarvelProductSceneOpenRef*a,const MarvelProductSceneOpenRef*b){
 return a&&b&&marvel_scene_open_key_equal(a->key,b->key)&&a->scene==b->scene&&a->native_lifetime==b->native_lifetime;
}
static bool actual(const MarvelProductSceneOpenOwner*o,const MarvelProductSceneOpenRef*r){
 return root(o)&&r&&r->key.object&&r->key.lifetime&&r->scene&&r->native_lifetime&&o->ops->owns_actual_scene(o->ops->ctx,r);
}
static bool visit(const MarvelProductSceneOpenOwner*o,MarvelProductSceneOpenVisit p,const MarvelProductSceneOpenRef*r){
 return root(o)&&o->ops->owns_actual_visit(o->ops->ctx,o,p,r);
}
static bool enter(MarvelProductSceneOpenOwner*o){return live(o)&&!SDL_LockMutex(o->monitor);}
static bool leave(MarvelProductSceneOpenOwner*o,bool ok){return !SDL_UnlockMutex(o->monitor)&&ok;}
static bool grow(MarvelProductSceneOpenRef**rows,size_t*cap,size_t n){
 if(n<=*cap)return true;
 if(n>SIZE_MAX/sizeof **rows)return false;
 size_t next=*cap?*cap:4;
 while(next<n){if(next>SIZE_MAX/2)return false;next*=2;}
 if(next>SIZE_MAX/sizeof **rows)return false;
 void*p=realloc(*rows,next*sizeof **rows);if(!p)return false;*rows=p;*cap=next;return true;
}
static const MarvelProductSceneOpenRef*find_key(const MarvelProductSceneOpenRef*rows,size_t n,MarvelSceneOpenKey key){
 for(size_t i=0;i<n;++i)if(marvel_scene_open_key_equal(rows[i].key,key))return rows+i;
 return NULL;
}
static bool contains(const MarvelProductSceneOpenRef*rows,size_t n,const MarvelProductSceneOpenRef*r){
 const MarvelProductSceneOpenRef*found=find_key(rows,n,r->key);
 return found&&equal(found,r);
}
static bool append(MarvelProductSceneOpenRef**rows,size_t*n,size_t*cap,const MarvelProductSceneOpenRef*r){
 if(*n==SIZE_MAX||!grow(rows,cap,*n+1))return false;(*rows)[(*n)++]=*r;return true;
}
bool marvel_product_scene_open_prepare(MarvelProductSceneOpenOwner*o,MarvelProductProcessCtor*p,MarvelStage01ProductCommonOwner*c,const MarvelProductSceneOpenOps*h){
 if(!o||o->prepared||o->failed||!p||!p->prepared||!c||!h||!h->ctx||!h->owns_actual_process||
   !h->owns_actual_visit||!h->allocate_actual_list_identity||!h->owns_actual_scene||
   !h->read_actual_loading_base_scenes||!h->read_actual_serializing||!h->read_actual_active||!h->store_actual_active||
   !h->owns_actual_find||!h->read_actual_scene_info||!h->visit_actual_uninit)return false;
 *o=(MarvelProductSceneOpenOwner){.ops=h,.process=p,.common=c,.generation=p->generation,.prepared=true};
 return root(o)||fail(o);
}
bool marvel_product_scene_open_cctor_list(MarvelProductSceneOpenOwner*o){
 if(!root(o)||o->list_ready||o->monitor||o->list_identity||o->count||o->rows||
    !visit(o,MARVEL_SCENE_OPEN_CCTOR_LIST,NULL))return false;
 uint64_t id=0;
 if(!o->ops->allocate_actual_list_identity(o->ops->ctx,&id)||!id||!visit(o,MARVEL_SCENE_OPEN_CCTOR_LIST,NULL))return fail(o);
 o->monitor=SDL_CreateMutex();if(!o->monitor)return fail(o);
 o->list_identity=id;o->list_ready=true;return true;
}
bool marvel_product_scene_open_cctor_forced(MarvelProductSceneOpenOwner*o){
 if(!live(o)||o->forced_ready||!visit(o,MARVEL_SCENE_OPEN_CCTOR_FORCED,NULL))return false;
 o->forced_spawn_position=(Vec3){0};o->forced_ready=true;return true;
}
static bool active_store(MarvelProductSceneOpenOwner*o,MarvelProductSceneActiveOccurrence p,const MarvelProductSceneOpenRef*r){
 if((!null_ref(r)&&!actual(o,r))||o->active_writes==UINT_MAX||o->active_store_live||!SDL_ThreadID())return false;
 o->active_store_ref=*r;o->active_store_occurrence=p;o->active_store_thread=SDL_ThreadID();o->active_store_live=true;
 bool ok=o->ops->store_actual_active(o->ops->ctx,o,p,r)&&o->common->active==r->scene;
 o->active_store_live=false;o->active_store_thread=0;o->active_store_occurrence=0;
 o->active_store_ref=(MarvelProductSceneOpenRef){0};
 /* The callback writes actual common Active, never this list owner.
    Verify same native backing without inventing an extra source getter. */
 if(ok)++o->active_writes;return ok;
}
typedef struct ConstructorProof {MarvelProductSceneOpenOwner*owner;const MarvelProductSceneOpenRef*ref;} ConstructorProof;
static bool owns_constructor_store(void*u,const MarvelStage01RoomOwner*r){
 ConstructorProof*p=u;MarvelProductSceneOpenOwner*o=p?p->owner:NULL;
 return live(o)&&r&&p->ref&&actual(o,p->ref)&&r->scene==p->ref->scene&&o->common->room==r&&
    o->active_store_live&&o->active_store_occurrence==MARVEL_SCENE_ACTIVE_CTOR_STORE&&
    o->active_store_thread==SDL_ThreadID()&&equal(&o->active_store_ref,p->ref)&&
    contains(o->constructed,o->constructed_count,p->ref)&&contains(o->rows,o->count,p->ref)&&
    visit(o,MARVEL_SCENE_OPEN_CTOR,p->ref);
}
bool marvel_product_scene_open_store_constructor_active(MarvelProductSceneOpenOwner*o,MarvelStage01RoomOwner*r,const MarvelProductSceneOpenRef*ref){
 ConstructorProof p={o,ref};
 if(!owns_constructor_store(&p,r))return false;
 return marvel_stage01_product_common_constructor_active(o->common,r,&p,owns_constructor_store);
}
bool marvel_product_scene_open_ctor(MarvelProductSceneOpenOwner*o,const MarvelProductSceneOpenRef*r){
 if(!live(o)||!o->forced_ready||!actual(o,r)||o->ctor_visits==UINT_MAX||
   !visit(o,MARVEL_SCENE_OPEN_CTOR,r)||!enter(o))return false;
 bool base=false,serializing=false,ok=false;
 if(find_key(o->constructed,o->constructed_count,r->key))goto end;
 /* Original short circuit: ContextManager.Singleton.Serializing
    is reached only if actual LoadingBaseScenes=false. */
 if(!o->ops->read_actual_loading_base_scenes(o->ops->ctx,&base))goto end;
 if(!base&&!o->ops->read_actual_serializing(o->ops->ctx,&serializing))goto end;
 if(!append(&o->constructed,&o->constructed_count,&o->constructed_capacity,r))goto end;
 if(!base&&!serializing){
    if(!append(&o->rows,&o->count,&o->capacity,r)||!active_store(o,MARVEL_SCENE_ACTIVE_CTOR_STORE,r))goto end;
 }
 ++o->ctor_visits;ok=true;
end:return leave(o,ok)||fail(o);
}
bool marvel_product_scene_open_init_list(MarvelProductSceneOpenOwner*o,const MarvelProductSceneOpenRef*r){
 if(!live(o)||!o->forced_ready||!actual(o,r)||o->init_visits==UINT_MAX||
    !visit(o,MARVEL_SCENE_OPEN_INIT,r)||!enter(o))return false;
 bool ok=contains(o->constructed,o->constructed_count,r);
 const MarvelProductSceneOpenRef*existing=find_key(o->rows,o->count,r->key);
 if(ok)ok=existing?equal(existing,r):append(&o->rows,&o->count,&o->capacity,r);
 if(ok)++o->init_visits;
 /* Exact Monitor.Exit before source Init Active store (existing CommonPhase). */
 return leave(o,ok)||fail(o);
}
bool marvel_product_scene_open_uninit(MarvelProductSceneOpenOwner*o,const MarvelProductSceneOpenRef*r){
 if(!live(o)||!actual(o,r)||o->uninit_visits==UINT_MAX||!visit(o,MARVEL_SCENE_OPEN_UNINIT,r)||!enter(o))return false;
 bool ok=contains(o->constructed,o->constructed_count,r);
 /* Original IL initializes reverse counter from Count-1, but reads
    actual LAST item each iteration, not counter index. Do not reinterpret. */
 const size_t n=o->count;
 for(size_t k=n;ok&&k;--k){
    if(!o->count){ok=false;break;}
    const MarvelProductSceneOpenRef*t=o->rows+o->count-1;
    if(!null_ref(t)&&!actual(o,t)){ok=false;break;}
    if(marvel_scene_open_tail_remove(t->key,r->key)){
       if(!null_ref(t)&&!equal(t,r)){ok=false;break;}
       o->rows[--o->count]=(MarvelProductSceneOpenRef){0};
    }
 }
 if(ok)++o->uninit_visits;
 return leave(o,ok)||fail(o);
}
bool marvel_product_scene_open_find(MarvelProductSceneOpenOwner*o,const void*info,MarvelProductSceneOpenRef*out){
 if(!live(o)||!out||o->find_visits==UINT_MAX||!visit(o,MARVEL_SCENE_OPEN_FIND,NULL)||!o->ops->owns_actual_find(o->ops->ctx,o,info))return false;
 /* Source #13199 has no Monitor.Enter. Source visit authority must
    guarantee actual safe current source thread/list lifetime. */
 for(size_t i=0;i<o->count;++i){
    const MarvelProductSceneOpenRef*r=o->rows+i;const void*actual_info=NULL;
    if(null_ref(r))continue;
    if(!actual(o,r)||!o->ops->read_actual_scene_info(o->ops->ctx,r,&actual_info))return fail(o);
    if(actual_info==info){*out=*r;++o->find_visits;return true;}
 }
 *out=(MarvelProductSceneOpenRef){0};++o->find_visits;return true;
}
bool marvel_product_scene_open_contains(const MarvelProductSceneOpenOwner*o,const MarvelProductSceneOpenRef*r){
 /* Read-only native ownership proof (not an additional original method).
    Actual source context callers authenticate their synchronized visit. */
 return live(o)&&actual(o,r)&&contains(o->rows,o->count,r);
}
bool marvel_product_scene_open_can_retire(const MarvelProductSceneOpenOwner*o,const MarvelProductSceneOpenRef*r){
 /* CLR List can retain an uninitialized source object when a different
    tail blocks removal. Native destruction must not free that reference. */
 return live(o)&&actual(o,r)&&!find_key(o->rows,o->count,r->key)&&o->common->active!=r->scene;
}
bool marvel_product_scene_open_clear(MarvelProductSceneOpenOwner*o){
 if(!live(o)||o->clearing||o->clear_visits==UINT_MAX||!visit(o,MARVEL_SCENE_OPEN_CLEAR,NULL))return false;
 MarvelProductSceneOpenRef backup={0};
 if(!o->ops->read_actual_active(o->ops->ctx,o,MARVEL_SCENE_ACTIVE_CLEAR_BACKUP,&backup)||(!null_ref(&backup)&&!actual(o,&backup))||
    o->common->active!=backup.scene||!enter(o))return false;
 o->clearing=true;bool ok=false;
 /* #13198 actual forward index and re-read Count. Actual virtual Uninit
    may recursively acquire same recursive source Monitor and remove tail. */
 for(size_t i=0;i<o->count;++i){
    MarvelProductSceneOpenRef r=o->rows[i];
    if(!active_store(o,MARVEL_SCENE_ACTIVE_CLEAR_ITEM_STORE,&r)||(!null_ref(&r)&&!o->ops->visit_actual_uninit(o->ops->ctx,&r)))goto end;
 }
 if(o->count)memset(o->rows,0,o->count*sizeof *o->rows);o->count=0;
 if(!active_store(o,MARVEL_SCENE_ACTIVE_CLEAR_RESTORE,&backup))goto end;
 /* Source volatile Active test, then distinct actual read for Uninit
    receiver only if nonnull. Do not fold into the stored local backup. */
 MarvelProductSceneOpenRef test={0},receiver={0};
 if(!o->ops->read_actual_active(o->ops->ctx,o,MARVEL_SCENE_ACTIVE_CLEAR_TEST,&test)||!equal(&test,&backup))goto end;
 if(!null_ref(&test)&&(!o->ops->read_actual_active(o->ops->ctx,o,MARVEL_SCENE_ACTIVE_CLEAR_GET,&receiver)||
    !equal(&receiver,&test)||!o->ops->visit_actual_uninit(o->ops->ctx,&receiver)))goto end;
 MarvelProductSceneOpenRef empty={0};
 if(!active_store(o,MARVEL_SCENE_ACTIVE_CLEAR_NULL,&empty))goto end;
 ++o->clear_visits;ok=true;
end:o->clearing=false;return leave(o,ok)||fail(o);
}
bool marvel_product_scene_open_read_forced(MarvelProductSceneOpenOwner*o,Vec3*out){
 if(!live(o)||!o->forced_ready||!out||!visit(o,MARVEL_SCENE_OPEN_FORCED_READ,NULL))return false;
 *out=o->forced_spawn_position;return true;
}
bool marvel_product_scene_open_write_forced(MarvelProductSceneOpenOwner*o,Vec3 p){
 if(!live(o)||!o->forced_ready||!visit(o,MARVEL_SCENE_OPEN_FORCED_WRITE,NULL))return false;
 o->forced_spawn_position=p;return true;
}
static bool stage_live(const MarvelProductStageOpenSceneBinding*b,const MarvelStage01RoomOwner*r){
 if(!b||!b->prepared||!b->source||!b->phase||!b->phase->prepared||b->phase->failed||b->phase->room!=r||!r||r->failed||
   !b->info||!b->info->prepared||!b->info->attached||b->info->failed||b->info->room!=r||b->info->bound_scene!=r->scene||
   b->info->room_generation!=r->room_generation||b->info->native_scene_id!=r->scene_id||
   b->room_generation!=r->room_generation||!r->selection_observed||!r->selection.original_story_handoff||
   b->source->common!=b->phase->common||b->ref.scene!=r->scene||b->native_scene_id!=r->scene_id)return false;
 return live(b->source)&&actual(b->source,&b->ref)&&b->info->stage&&b->info->stage->session&&
   &b->info->stage->session->room==r;
}
bool marvel_product_stage_open_scene_bind(MarvelProductStageOpenSceneBinding*b,MarvelProductSceneOpenOwner*o,MarvelStage01ProductRoomPhaseOwner*p,MarvelStage01ProductStageInfoOwner*i,const MarvelProductSceneOpenRef*r){
 if(!b||b->prepared||!o||!p||!p->room||!i||!r||p->phase_count||o->common!=p->common||
   o->common->active_scene_stores||!contains(o->constructed,o->constructed_count,r)||
   !marvel_stage01_product_common_constructor_active_owns(o->common,p->room)||
   !contains(o->rows,o->count,r))return false;
 /* Original ordinary top-level Stage.Init first loads/unloads actual
    Scene2d; the fresh reader constructor registered and activated it
    before StageRoom construction/Scene.Init. The same real membership is
    verified here, never a fabricated suppression/zero Active. */
 *b=(MarvelProductStageOpenSceneBinding){.source=o,.phase=p,.info=i,.ref=*r,.room_generation=p->room->room_generation,
    .native_scene_id=p->room->scene_id,.prepared=true,.constructor_opened=true};
 return stage_live(b,p->room);
}
bool marvel_product_stage_open_scene_init(void*u,MarvelStage01RoomOwner*r){
 MarvelProductStageOpenSceneBinding*b=u;
 if(!stage_live(b,r)||!b->constructor_opened||b->opened||r->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||
   b->phase->phase_count!=MARVEL_ROOM_INIT_OPEN_ACTIVE_CONTEXT||r->scene->started||
   b->source->common->active_scene_stores||!marvel_stage01_product_common_constructor_active_owns(b->source->common,r)||
   !contains(b->source->rows,b->source->count,&b->ref))return false;
 if(!marvel_product_scene_open_init_list(b->source,&b->ref))return false;
 b->opened=true;return true;
}
bool marvel_product_stage_open_scene_owns(void*u,const MarvelStage01RoomOwner*r){
 const MarvelProductStageOpenSceneBinding*b=u;
 if(!stage_live(b,r)||!b->constructor_opened||
    !marvel_stage01_product_common_constructor_active_owns(b->source->common,r))return false;
 if(!b->opened&&(b->phase->phase_count||b->source->common->active_scene_stores))return false;
 return marvel_product_scene_open_contains(b->source,&b->ref);
}
bool marvel_product_stage_open_scene_resolve(void*u,const MarvelStage01RoomOwner*r,Scene**out){
 MarvelProductStageOpenSceneBinding*b=u;MarvelProductSceneOpenRef found={0};
 if(!out||!marvel_product_stage_open_scene_owns(b,r)||!b->info->registered_first||
   !marvel_product_scene_open_find(b->source,b->info,&found)||!equal(&found,&b->ref))return false;
 *out=found.scene;return true;
}

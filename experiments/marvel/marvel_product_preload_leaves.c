#include "marvel_product_preload_leaves.h"
#include <string.h>
static bool live(MarvelProductPreloadLeaves*p){return p&&p->ready&&!p->failed&&p->ops&&p->workers&&p->global&&p->global->prepared&&
 p->global->source_product_mode&&p->global->dictionary.source_generation==p->plan.generation&&
 p->ops->owns_globals(p->ops->ctx,p->plan.engine,p->plan.game,p->plan.generation);}
bool marvel_product_pool_lock_prepare(MarvelProductPoolLock*p){return p&&!p->mutex&&(p->mutex=SDL_CreateMutex())!=NULL;}
bool marvel_product_pool_lock_prepare_shared(MarvelProductPoolLock*p,SDL_mutex*m){if(!p||p->mutex||!m)return false;p->mutex=m;return true;}
bool marvel_product_pool_lock_begin(void*u){MarvelProductPoolLock*p=u;return p&&p->mutex&&!SDL_LockMutex(p->mutex);}
bool marvel_product_pool_lock_end(void*u){MarvelProductPoolLock*p=u;return p&&p->mutex&&!SDL_UnlockMutex(p->mutex);}
static bool identity(MarvelProductPreloadLeaves*p,const MarvelSourcePreloadWorker*w){
 return live(p)&&w&&w->owner==p->workers&&w->role<MARVEL_PRELOAD_ROLE_COUNT&&w==p->workers->workers+w->role&&w->id;}
static bool current(MarvelProductPreloadLeaves*p,const MarvelSourcePreloadWorker*w){
 return identity(p,w)&&w->native_thread==SDL_ThreadID()&&p->ops->owns_worker(p->ops->ctx,w);}
static bool gameinfo_worker(void*u,const MarvelGameInfoPreloadPlan*plan){
 MarvelProductPreloadLeaves*p=u;return live(p)&&plan==&p->plan&&p->gameinfo_worker&&
   p->gameinfo_worker->role==MARVEL_PRELOAD_GAME_INFO&&current(p,p->gameinfo_worker)&&
   (SDL_AtomicGet(&p->workers->bits)&4);}
static bool settings(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen){
 MarvelProductPreloadLeaves*p=u;return live(p)&&gen==p->plan.generation&&e.data==p->plan.engine.data&&e.size==p->plan.engine.size&&
    g.data==p->plan.game.data&&g.size==p->plan.game.size;}
static bool pool_owns(void*u,const MarvelGameInfoPreloadVisit*v){
 MarvelProductPreloadLeaves*p=u;if(!live(p)||!v||!v->persistent)return false;
 if(v->kind==MARVEL_PRELOAD_FALLEN_HERO)return v->count==4&&p->fallen->registered&&
   p->fallen->global==p->global&&marvel_fallen_hero_pool_owns_class(p->fallen,&p->fallen->pool,p->fallen->pool_generation)&&
   marvel_original_global_pool_runtime_owns(p->global,&p->fallen->pool,p->fallen->pool_generation);
 if(v->kind==MARVEL_PRELOAD_SLOWED||v->kind==MARVEL_PRELOAD_COSMIC_HOLD)
    return p->global->ordinary==p->ordinary&&marvel_attack_fx_runtime_owns_gameinfo_pool(p->ordinary,v->key,v->count,v->persistent);
 return p->hits->global==p->global&&marvel_gameinfo_hit_owner_owns(p->hits,v);
}
static void game_trace(MarvelProductPreloadLeaves*p,const MarvelGameInfoPreloadVisit*v,unsigned phase)
{
 if(p&&p->gameinfo_progress&&v){p->gameinfo_progress[0]=phase;p->gameinfo_progress[1]=p->gameinfo.visits;p->gameinfo_progress[2]=v->kind;p->gameinfo_progress[3]=v->count;}
}
static bool pool_add(void*u,const MarvelGameInfoPreloadVisit*v){
 MarvelProductPreloadLeaves*p=u;game_trace(p,v,1);if(!gameinfo_worker(p,&p->plan)||!v||!v->persistent||
    !marvel_original_global_pool_runtime_begin(p->global))return false;game_trace(p,v,2);
 bool ok=true;const MarvelOriginalGlobalPoolEntry*existing=marvel_original_global_pool_find(&p->global->dictionary,v->key);
 /* Existing original AddPool count>=request does not enter AddPoolInternal. */
 if(existing&&existing->actual_pool->count>=v->count){game_trace(p,v,3);ok=pool_owns(p,v);}
 else if(!p->ops->ensure_gameinfo_dependencies(p->ops->ctx,v)){game_trace(p,v,4);ok=false;}
 else if(v->kind==MARVEL_PRELOAD_FALLEN_HERO){game_trace(p,v,5);
    ok=marvel_fallen_hero_pool_add_original(p->fallen,"FX\\FallenHero",v->count,v->persistent);}
 else{
    /* Existing physical source class allocation only inside genuine
     * original AddPoolInternal global content/invalidate scope. */
    game_trace(p,v,6);ok=p->ops->begin_add_scope(p->ops->ctx,v);
    if(ok){
       game_trace(p,v,7);
       if(v->kind==MARVEL_PRELOAD_SLOWED||v->kind==MARVEL_PRELOAD_COSMIC_HOLD)
          ok=marvel_attack_fx_runtime_add_gameinfo_pool(p->ordinary,v->key,v->count,v->persistent);
       else ok=marvel_gameinfo_hit_owner_add(p->hits,v);
       if(!p->ops->end_add_scope(p->ops->ctx,v)){if(ok)game_trace(p,v,8);ok=false;}
    }
 }
 if(!marvel_original_global_pool_runtime_end(p->global)){if(ok)game_trace(p,v,9);ok=false;}
 if(ok){game_trace(p,v,10);ok=pool_owns(p,v);}
 if(ok)game_trace(p,v,100);return ok;
}
static bool pool_preload_worker(void*u,const MarvelOriginalGlobalPoolRuntime*g){
 MarvelProductPreloadLeaves*p=u;return live(p)&&g==p->global&&current(p,p->workers->workers+MARVEL_PRELOAD_POOL)&&
    (SDL_AtomicGet(&p->workers->bits)&1);}
bool marvel_product_preload_leaves_prepare(MarvelProductPreloadLeaves*p,const MarvelProductPreloadLeavesOps*o,MarvelSourcePreloadOwner*w,
 MarvelOriginalGlobalPoolRuntime*g,MarvelAttackFXRuntime*a,MarvelGameInfoHitOwner*h,MarvelFallenHeroPoolOwner*f,MarvelProductCharacterSetup*c,
 MarvelNativeSpawnSequenceOwner*s,MarvelProductSourceReflectionCache*r,MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t gen){
 if(!p||p->ready||p->failed||!o||!w||!g||!a||!h||!f||!c||!s||!r||!r->prepared||r->generation!=gen||
    !o->owns_worker||!o->owns_globals||!o->bind_json_cache||!o->owns_json_cache||!o->owns_empty_global_names||
    !o->visit_dlc_load||!o->owns_dlc_load||!o->audio_init||!o->owns_audio_init||!o->ensure_gameinfo_dependencies||
    !o->begin_add_scope||!o->end_add_scope||!o->read_singleton||!o->attack_setup||!o->owns_attack_setup||!o->prepare_character_setup||
    (!!o->complete_character_setup!=!!o->owns_character_setup_completion)||
    !g->prepared||!g->source_product_mode||!marvel_gameinfo_preload_plan_read(engine,game,gen,&p->plan))return false;
 p->ops=o;p->workers=w;p->global=g;p->ordinary=a;p->hits=h;p->fallen=f;p->characters=c;p->spawn=s;p->reflection=r;
 p->gameinfo_ops=(MarvelGameInfoPreloadOps){p,gameinfo_worker,settings,pool_add,pool_owns};p->ready=true;return live(p);
}
bool marvel_product_preload_leaves_read_singleton(void*u,MarvelOriginalPreloadRole r,bool*out){
 MarvelProductPreloadLeaves*p=u;if(!live(p)||!out||(r!=MARVEL_PRELOAD_ATTACK_LIST&&r!=MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST))return false;
 bool ready;if(!p->ops->read_singleton(p->ops->ctx,r,&ready))return false;
 if(ready&&(r==MARVEL_PRELOAD_ATTACK_LIST?!p->ordinary->attack_catalog_attached:!p->spawn->catalog.source.data))return false;
 *out=ready;return true;
}
bool marvel_product_preload_leaves_visit(void*u,const MarvelSourcePreloadWorker*w,size_t i,MarvelOriginalPreloadResult*res,uint64_t*receipt){
 MarvelProductPreloadLeaves*p=u;if(!current(p,w)||!res||!receipt||p->completion[w->role])return false;
 uint64_t id=0;bool ok=false;*res=MARVEL_PRELOAD_FINISHED;
 if(w->role==MARVEL_PRELOAD_REFLECTION){
    if(i<p->reflection->count){*res=MARVEL_PRELOAD_ROW;return marvel_product_source_reflection_visit(p->reflection,i,receipt);}
    ok=marvel_product_source_reflection_finish(p->reflection,&id);
 }else if(i!=0)return false;
 else switch(w->role){
 case MARVEL_PRELOAD_AUDIO:ok=p->ops->audio_init(p->ops->ctx,&id)&&id&&p->ops->owns_audio_init(p->ops->ctx,id);break;
 case MARVEL_PRELOAD_JSON:
    ok=!p->json_dictionary.identity&&!p->json_dictionary.count&&p->ops->bind_json_cache(p->ops->ctx,&p->json_dictionary,&id)&&id;
    if(ok)p->json_dictionary.identity=id;break;
 case MARVEL_PRELOAD_POOL:
    ok=marvel_original_global_pool_runtime_preload_empty_snapshot(p->global,p,pool_preload_worker);id=p->global->pool_maxes_revision;break;
 case MARVEL_PRELOAD_GLOBAL_CONTENT:
    ok=p->ops->owns_empty_global_names(p->ops->ctx,&p->names_receipt)&&p->names_receipt&&
        p->ops->visit_dlc_load(p->ops->ctx,&id)&&id&&p->ops->owns_dlc_load(p->ops->ctx,id);break;
 case MARVEL_PRELOAD_GAME_INFO:
    p->gameinfo_worker=w;ok=marvel_gameinfo_preload_run(&p->gameinfo,&p->plan,&p->gameinfo_ops);p->gameinfo_worker=NULL;id=w->id;break;
 case MARVEL_PRELOAD_ATTACK_LIST:
    /* Source global AttackList.Load publishes before original Init;
     * worker can observe published source singleton and Setup now. */
    ok=p->ordinary->global_pools&&p->ordinary->attack_catalog_attached&&
       p->ops->attack_setup(p->ops->ctx,&id)&&id&&p->ops->owns_attack_setup(p->ops->ctx,id);break;
 case MARVEL_PRELOAD_CHARACTER_MANAGER:
    ok=p->ops->prepare_character_setup(p->ops->ctx,p->characters)&&marvel_product_character_setup_run(p->characters);
    if(ok&&p->ops->complete_character_setup)ok=p->ops->complete_character_setup(p->ops->ctx,p->characters,&p->character_completion)&&p->character_completion&&
        p->ops->owns_character_setup_completion(p->ops->ctx,p->characters,p->character_completion);
    id=ok?p->characters->catalog->manager:0;break;
 case MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST:
    ok=marvel_native_spawn_sequence_setup_source(p->spawn);id=p->spawn->lease;break;
 default:return false;
 }
 if(!ok||!id){p->failed=true;return false;}
 p->completion[w->role]=id;*receipt=id;return true;
}
bool marvel_product_preload_leaves_owns_completed(void*u,const MarvelSourcePreloadWorker*w,size_t rows,uint64_t id){
 MarvelProductPreloadLeaves*p=u;if(!identity(p,w)||!id||p->completion[w->role]!=id)return false;
 if(w->role==MARVEL_PRELOAD_REFLECTION)return marvel_product_source_reflection_owns(p->reflection,rows,true,id);
 if(rows)return false;
 switch(w->role){
 case MARVEL_PRELOAD_AUDIO:return p->ops->owns_audio_init(p->ops->ctx,id);
 case MARVEL_PRELOAD_JSON:return id==p->json_dictionary.identity&&!p->json_dictionary.count&&p->ops->owns_json_cache(p->ops->ctx,&p->json_dictionary,id);
 case MARVEL_PRELOAD_POOL:return p->global->source_preload_snapshot&&p->global->pool_maxes_revision==id;
 case MARVEL_PRELOAD_GLOBAL_CONTENT:{uint64_t names=0;return p->ops->owns_empty_global_names(p->ops->ctx,&names)&&names==p->names_receipt&&p->ops->owns_dlc_load(p->ops->ctx,id);}
 case MARVEL_PRELOAD_GAME_INFO:return id==w->id&&marvel_gameinfo_preload_still_live(&p->gameinfo);
 case MARVEL_PRELOAD_ATTACK_LIST:return p->ops->owns_attack_setup(p->ops->ctx,id);
 case MARVEL_PRELOAD_CHARACTER_MANAGER:return p->characters->catalog&&id==p->characters->catalog->manager&&marvel_product_character_setup_still_live(p->characters)&&
    (!p->ops->owns_character_setup_completion||(p->character_completion&&p->ops->owns_character_setup_completion(p->ops->ctx,p->characters,p->character_completion)));
 case MARVEL_PRELOAD_SPAWN_SEQUENCE_LIST:return id==p->spawn->lease&&marvel_native_spawn_sequence_live(p->spawn);
 default:return false;
 }
}
bool marvel_product_preload_leaves_owns_result(void*u,const MarvelSourcePreloadWorker*w,size_t i,MarvelOriginalPreloadResult r,uint64_t id){
 MarvelProductPreloadLeaves*p=u;if(!current(p,w))return false;
 return r==MARVEL_PRELOAD_FINISHED?marvel_product_preload_leaves_owns_completed(p,w,i,id):
    r==MARVEL_PRELOAD_ROW&&w->role==MARVEL_PRELOAD_REFLECTION&&marvel_product_source_reflection_owns(p->reflection,i,false,id);
}

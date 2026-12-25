#include "marvel_product_character_preload_runtime.h"
#include <math.h>
static bool fail(MarvelProductCharacterPreloadRuntime*r,const char*m){if(r&&!r->failed){r->failed=true;if(r->ops&&r->ops->fault)r->ops->fault(r->ops->ctx,m);}return false;}
static bool live(MarvelProductCharacterPreloadRuntime*r)
{
 return r&&r->prepared&&!r->failed&&r->ops&&r->globals&&r->globals->constructed&&!r->globals->failed&&
    r->workers&&r->workers->prepared&&!r->workers->failed&&r->workers->globals==r->globals&&
    r->session&&r->globals->preload==&r->workers->source&&r->workers->leaves==r->leaves&&r->leaves&&r->leaves->ready&&!r->leaves->failed&&
    r->leaves->workers==&r->workers->source&&r->leaves->global==r->pools&&r->leaves->characters==&r->session->setup&&
    r->pools&&r->pools->prepared&&r->pools->source_product_mode&&r->pools->dictionary.source_generation==r->globals->generation&&
    r->renderer&&r->renderer->prepared&&!r->renderer->failed&&r->renderer->services==r->globals&&
    r->renderer->generation==r->globals->generation&&r->globals->data&&r->globals->frontend&&
    r->globals->data->serial==r->globals->serial;
}
static MarvelSourcePreloadWorker*actual_worker(MarvelProductCharacterPreloadRuntime*r)
{return r&&r->workers?r->workers->source.workers+MARVEL_PRELOAD_CHARACTER_MANAGER:NULL;}
bool marvel_product_character_preload_runtime_owns_current(void*u)
{MarvelProductCharacterPreloadRuntime*r=u;return live(r)&&marvel_product_boot_worker_owner_current(r->workers,actual_worker(r));}
static bool worker(void*u,const MarvelSourcePreloadWorker*w,const MarvelStage01ProductGlobalData*d)
{MarvelProductCharacterPreloadRuntime*r=u;return marvel_product_character_preload_runtime_owns_current(r)&&w==actual_worker(r)&&d==r->globals->data;}
static bool main_thread(void*u){MarvelProductCharacterPreloadRuntime*r=u;return live(r)&&SDL_ThreadID()==r->main_thread;}
static bool difficulty(void*u,int32_t*out){MarvelProductCharacterPreloadRuntime*r=u;return marvel_product_character_preload_runtime_owns_current(r)&&out&&r->ops->read_original_game_info_difficulty(r->ops->ctx,out);}
static bool renderer_size(void*u,float*w,float*h)
{
 MarvelProductCharacterPreloadRuntime*r=u;
 if(!marvel_product_character_preload_runtime_owns_current(r)||!w||!h||
    !marvel_product_boot_renderer_owns_init(r->renderer,r->globals->renderer_prefix,r->globals->renderer_tail,r->globals->buttons)||
    !r->renderer->original_context_targets||!r->renderer->post||!r->renderer->display||r->renderer->post==r->renderer->display||
    !r->renderer->post->frameBuf.colorBuf||!r->renderer->display->frameBuf.colorBuf)return false;
 *w=r->renderer->settings.logical_resolution[0];*h=r->renderer->settings.logical_resolution[1];
 return isfinite(*w)&&isfinite(*h)&&*w>0&&*h>0&&*w==r->globals->data->engine.logical_resolution[0]&&*h==r->globals->data->engine.logical_resolution[1];
}
static bool peers(void*u,MarvelCookedGuid id,bool*out){MarvelProductCharacterPreloadRuntime*r=u;return live(r)&&out&&r->ops->guid_exists_other_global(r->ops->ctx,id,out);}
static bool attach_rocket(void*u,MarvelOriginalGlobalPoolRuntime*g,MarvelRocketParticleOwner*p){MarvelProductCharacterPreloadRuntime*r=u;return marvel_product_character_preload_runtime_owns_current(r)&&g==r->pools&&p&&r->ops->attach_actual_rocket_owner(r->ops->ctx,g,p);}
static bool owns_draw(void*u,const MarvelStage01BodyInput*d,const AnimSet*a,unsigned v,unsigned c){MarvelProductCharacterPreloadRuntime*r=u;return live(r)&&r->ops->owns_reached_draw&&r->ops->owns_reached_draw(r->ops->ctx,d,a,v,c);}
static bool rocket_admitted(void*u,const MarvelLooseParticlePoolOwner*p,const MarvelParticleFXNative*b,const Scene*s){MarvelProductCharacterPreloadRuntime*r=u;return live(r)&&r->ops->owns_admitted_rocket&&r->ops->owns_admitted_rocket(r->ops->ctx,p,b,s);}
static bool prepare_reached_common(void*u,MarvelStage01ProductCommonOwner*c)
{
 MarvelProductCharacterPreloadRuntime*r=u;
 if(!marvel_product_character_preload_runtime_owns_current(r)||c!=r->common||
    !r->pools->ordinary||r->pools->ordinary!=r->leaves->ordinary||!marvel_attack_fx_runtime_published_attack_owner(r->pools->ordinary))return false;
 MarvelStage01ProductGlobalData*d=r->globals->data;
 /* Exact actual source first PreloadActors.AddPool only. Original
  * CharacterInfo.Init can run while AttackList.Load proceeds separately. */
 if(!c->prepared&&!marvel_stage01_product_common_prepare_precontext_published(c,d->engine_source,d->game_source,r->common_hooks,
    r->pools->ordinary,r->pools->particle,r->globals->frontend->master,r->common_rows,r->common_capacity,r->globals->serial,r->links,r->link_capacity))return false;
 return c->prepared&&!c->failed&&c->pre_context&&!c->class_only&&!c->room&&!c->active&&c->hooks==r->common_hooks;
}
static bool body_resources(void*u){
 MarvelProductCharacterPreloadRuntime*r=u;return marvel_product_character_preload_runtime_owns_current(r)&&
    r->ops->prepare_actual_body_resources&&r->ops->prepare_actual_body_resources(r->ops->ctx);
}
static bool unlink_global(void*u,MarvelStage01DetachedBody*b,bool ctor)
{
 MarvelProductCharacterPreloadRuntime*r=u;
 return live(r)&&r->ops->unlink_global_original_messages&&r->ops->unlink_global_original_messages(r->ops->ctx,b,ctor);
}
static bool next_identity(void*u,uint64_t*out)
{
 MarvelProductCharacterPreloadRuntime*r=u;
 if(!live(r)||!out||(!marvel_product_character_preload_runtime_owns_current(r)&&SDL_ThreadID()!=r->main_thread)||
    !marvel_product_global_services_identity_begin(r->globals))return false;
 bool ok=*r->globals->serial!=UINT64_MAX;
 if(ok)*out=++*r->globals->serial;
 return marvel_product_global_services_identity_end(r->globals)&&ok;
}
static void fault(void*u,const char*m){fail(u,m);}
bool marvel_product_character_preload_runtime_prepare(MarvelProductCharacterPreloadRuntime*r,const MarvelProductCharacterPreloadRuntimeOps*o,
 MarvelProductGlobalServices*g,MarvelProductBootWorkerOwner*w,MarvelProductBootRenderer*renderer,MarvelProductPreloadLeaves*l,
 MarvelStage01ProductCommonOwner*c,const MarvelProductCommonHooks*h,MarvelOriginalGlobalPoolRuntime*p,MarvelProductHeroPreloadSession*s,
 MarvelStage01CommonRuntimeActor*rows,size_t cap,MarvelProductCommonLink*links,size_t link_cap,size_t hero_cap)
{
 if(!r||r->prepared||!o||!o->read_original_game_info_difficulty||!o->guid_exists_other_global||!o->attach_actual_rocket_owner||!o->prepare_actual_body_resources||!o->unlink_global_original_messages||!o->fault||
    !g||!w||!renderer||!l||!c||!h||!p||!s||s->prepared||!rows||cap<hero_cap||hero_cap<60||!links||!link_cap)return false;
 *r=(MarvelProductCharacterPreloadRuntime){.ops=o,.globals=g,.workers=w,.renderer=renderer,.leaves=l,.common=c,.common_hooks=h,
    .pools=p,.session=s,.common_rows=rows,.common_capacity=cap,.links=links,.link_capacity=link_cap,.hero_capacity=hero_cap,
    .main_thread=SDL_ThreadID(),.prepared=true};
 r->session_ops=(MarvelProductHeroPreloadOps){.ctx=r,.owns_actual_character_worker=worker,.owns_actual_game_thread=main_thread,
   .read_original_difficulty=difficulty,.read_actual_renderer_size=renderer_size,.guid_exists_other_global=peers,
   .attach_actual_rocket_owner=attach_rocket,.owns_reached_draw=owns_draw,.owns_admitted_rocket=rocket_admitted,.fault=fault,
   .worker_common_hooks=h,.prepare_reached_common=prepare_reached_common,.prepare_reached_body_resources=body_resources,.unlink_global_original_messages=unlink_global,.next_identity=next_identity};
 return r->main_thread!=0;
}
bool marvel_product_character_preload_runtime_setup(void*u,MarvelProductCharacterSetup*s)
{
 MarvelProductCharacterPreloadRuntime*r=u;
 if(!marvel_product_character_preload_runtime_owns_current(r)||r->started||s!=&r->session->setup)return false;
 /* Exact source CharacterManagerPreload.GetSingleton: no early PlayerManager
  * ctor, artificial wait, or SpawnBin (hero paths empty). */
 if(!marvel_product_global_services_character_singleton(r->globals))return fail(r,"actual source CharacterManager.GetSingleton");
 MarvelStage01ProductGlobalData*d=r->globals->data;
 if(!marvel_stage01_product_global_owns_catalog(d,&d->catalog))return fail(r,"actual original CharacterManager canonical source");
 /* Metadata source does not invoke any Player/Attack ctor. Actual reached
  * first AddPool callback prepares source common and AttackList later. */
 if(!marvel_product_hero_preload_prepare_catalog(r->session,&r->session_ops,actual_worker(r),d,r->globals->frontend,
    r->common,r->pools,r->hero_capacity,r->globals->serial))return fail(r,"actual source CharacterManager.Setup resources");
 r->started=true;return true; /* Leaves performs actual Setup.run once. */
}
bool marvel_product_character_preload_runtime_complete(void*u,MarvelProductCharacterSetup*s,uint64_t*out)
{
 MarvelProductCharacterPreloadRuntime*r=u;MarvelProductHeroPreloadReceipt v;
 if(!marvel_product_character_preload_runtime_owns_current(r)||!r->started||r->completed||!out||s!=&r->session->setup||
    !marvel_product_hero_preload_finish_actual_setup(r->session,&v)||!v.completed||v.body_count!=60||
    !marvel_product_global_services_identity_begin(r->globals))return false;
 bool ok=*r->globals->serial!=UINT64_MAX;
 if(ok)r->completion=++*r->globals->serial;
 if(!marvel_product_global_services_identity_end(r->globals)||!ok)return fail(r,"actual CharacterManager source completion identity");
 r->completed=true;*out=r->completion;return true;
}
bool marvel_product_character_preload_runtime_owns_completed(void*u,const MarvelProductCharacterSetup*s,uint64_t id)
{
 MarvelProductCharacterPreloadRuntime*r=u;MarvelProductHeroPreloadReceipt v;
 return live(r)&&r->started&&r->completed&&s==&r->session->setup&&id&&id==r->completion&&
    marvel_product_hero_preload_still_live(r->session,&v)&&v.completed&&v.body_count==60&&v.worker_id==actual_worker(r)->id;
}
bool marvel_product_character_preload_runtime_attach_players(MarvelProductCharacterPreloadRuntime*r,void*u,
 bool(*owns)(void*,const MarvelStage01BodyOwner*,const MarvelSourcePlayerManager*))
{
 if(!live(r)||!r->completed||!owns||!SDL_AtomicGet(&actual_worker(r)->finished)||!r->globals->data->players_ready)return false;
 return marvel_product_hero_preload_attach_player_manager(r->session,&r->globals->data->players,u,owns);
}

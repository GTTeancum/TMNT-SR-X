#include "marvel_product_boot_source_owner.h"
static bool fail(MarvelProductBootSourceOwner*b){if(b)b->failed=true;return false;}
static bool live(MarvelProductBootSourceOwner*b){return b&&b->prepared&&!b->failed&&b->globals&&b->globals->constructed&&
 b->workers&&b->workers->prepared&&b->leaves&&b->leaves->ready&&b->workers->leaves==b->leaves&&b->leaves->workers==&b->workers->source&&
 b->globals->preload==&b->workers->source&&b->globals->local==b->local&&b->globals->overlays==b->overlays&&b->globals->achievements==b->achievements;}
bool marvel_product_boot_source_prepare(MarvelProductBootSourceOwner*b,MarvelProductGlobalServices*g,MarvelProductBootWorkerOwner*w,
 MarvelProductPreloadLeaves*l,MarvelProductLocalServices*local,MarvelProductBootOverlays*overlays,MarvelProductAchievementOwner*achievements,
 const MarvelStage01NativeBootRuntimeOps*o,const MarvelStage01NativeBootRuntimeConfig*c){
 if(!b||b->prepared||b->failed||!g||!g->constructed||g->failed||!w||!w->prepared||w->globals!=g||w->leaves!=l||!l||!l->ready||
    !local||!local->prepared||!overlays||!overlays->prepared||!achievements||!achievements->prepared||!o||!c||
    !c->audio_init||!marvel_original_audio_init_owns_prepared(c->audio_init)||c->audio_init->generation!=g->generation||
    /* Normal source must actually verify post-Setup 60 native body proof. */
    !l->ops||!l->ops->complete_character_setup||!l->ops->owns_character_setup_completion)return false;
 if(!g->local&&!marvel_product_global_services_bind_local(g,local))return false;
 if(g->local!=local||((!g->overlays&&!g->achievements)&&!marvel_product_global_services_bind_source_extras(g,overlays,achievements))||
    g->overlays!=overlays||g->achievements!=achievements)return false;
 b->globals=g;b->workers=w;b->leaves=l;b->local=local;b->overlays=overlays;b->achievements=achievements;
 /* Genuine original ordered service callbacks from actual GlobalServices
  * composition; remaining actual renderer/context ops remain independently
  * required by NativeBootRuntime.prepare, no generic callback success. */
 b->ops=*o;b->ops.global=g->boot_ops;b->prepared=true;
 return (live(b)&&marvel_stage01_native_boot_runtime_prepare(&b->runtime,&b->ops,c,g->engine,g->game,g->generation,g->serial))||fail(b);
}
bool marvel_product_boot_source_start(MarvelProductBootSourceOwner*b){
 if(!live(b)||b->started||!marvel_stage01_native_boot_runtime_start(&b->runtime))return fail(b);
 b->started=true;return true;
}
bool marvel_product_boot_source_finish_init(MarvelProductBootSourceOwner*b,bool*out){return (live(b)&&b->started&&marvel_stage01_native_boot_runtime_finish_init(&b->runtime,out))||fail(b);}
bool marvel_product_boot_source_tick(MarvelProductBootSourceOwner*b,uint64_t visit,float dt){return (live(b)&&b->started&&marvel_stage01_native_boot_runtime_tick(&b->runtime,visit,dt))||fail(b);}

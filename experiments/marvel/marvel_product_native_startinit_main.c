/* Actual original Paris source startup, not a synthetic title or Story.
 * Same production owner instances are preserved; this scope ends before
 * original StartInit, until all later native source leaves can be bound.
 * Unsupported future calls fail closed. Never select a player or accept EULA. */
#include "marvel_product_process_ctor.h"
#include "marvel_product_frontend_disc_provider.h"
#include "marvel_product_core_ctor_registration.h"
#include "marvel_product_native_core_services.h"
#include "marvel_product_native_local_services.h"
#include "marvel_product_native_outer_frame.h"
#include "marvel_product_native_preload_bindings.h"
#include "marvel_product_boot_occurrence_root.h"
#include "marvel_product_native_startinit_services.h"
#include "marvel_product_early_settings_services.h"
#include "marvel_product_original_type_registry.h"
#include "marvel_original_product_message_tails.h"
#include "marvel_original_product_audio_app_root.h"
#include "marvel_product_boot_render_root.h"
#include "data.h"
#include "marvel_source_identity_time.h"
#include "tmnx-original-process.h"
#include <nxdk/mount.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>
volatile uint32_t marvel_smoke_record[284];
enum { REC_MARV=0x4d415256,REC_BOOT=0x424f4f54,REC_LOAD=0x4c4f4144,REC_FAIL=0x4641494c };
typedef struct NativeApp {
 uint64_t serial,generation,storage;
 MarvelStage01ProductApplicationOwner app;
 MarvelStage01ProductApplicationSourceOps app_ops;
 MarvelProductGlobalServices globals;
 MarvelStage01ProductGlobalData data;
 MarvelStage01ProductGlobalDataOps data_ops;
 MarvelStage01ProductGlobalContent content;
 MarvelProductGlobalProvider provider;
 MarvelProductGlobalProviderOps provider_ops;
 MarvelProductProcessCtor process;
 MarvelProductProcessCtorOps process_ops;
 MarvelStage01NativeBootRuntime boot;
 MarvelProductNativePlatformCtor platform;
 MarvelProductSettingsCtor settings;
 MarvelProductPlatformController controllers;
 MarvelProductPlatformControllerOps controller_ops;
 MarvelProductBootRenderRegistration render;
 MarvelProductNativeOverlayBoot overlay_root;
 MarvelProductNativeOverlayBootOps overlay_ops;
 MarvelProductBootOverlayRuntime overlay_runtime;
 MarvelProductMenuContext main_menu;
 MarvelOriginalBootCompositionRoot composition_root;
 MarvelOriginalBootCompositionRootSourceOps composition_ops;
 MarvelProductBootRenderRoot render_root;
 AnimMarvelMessageOps early_empty_messages;
 MarvelCookedBytes menu_texture_manifest;
 MarvelProductMultiDashOwner dash;
 MarvelProductFrontendDiscProvider disc;
 MarvelProductFrontendDiscSourceOps disc_ops;
 MarvelProductFrontendContentOwner frontend;
 MarvelProductSourceSingletons singletons;
 MarvelProductSourceSingletonOps singleton_ops;
 MarvelProductPlayerSaveRegistryOps player_save_ops;
 const MarvelSourceSaveGame *registered_save[4];
 uint64_t registered_save_id[4];
 MarvelOriginalProductAudioAppRoot audio_root;
 MarvelProductPlayerSaveRegistry player_saves;
 MarvelProductLocalServices local;
 MarvelProductNativeLocalServices native_local;
 MarvelProductNativeLocalOps native_local_ops;
 MarvelProductBootRenderRegistrationOps render_ops;
 MarvelProductNativeOuterFrame outer;
 MarvelProductParisTick paris;
 MarvelProductLocalNetwork network;
 MarvelProductLocalNetworkOps network_ops;
 MarvelProductBootOverlays overlays;
 MarvelProductAchievementOwner achievements;
 MarvelProductDebugOwner debug;
 MarvelProductAnimationMessageOwner animation;
 MarvelProductAnimationMessageOwnerOps animation_ops;
 MarvelProductAttackLoadOwner attack;
 MarvelNativeSpawnSequenceOwner spawn;
 MarvelNativeSpawnSequenceOps spawn_ops;
 MarvelProductBootWorkerOwner workers;
 MarvelProductPreloadLeaves leaves;
 MarvelProductNativePreloadBindings preload;
 MarvelProductBootOccurrenceRoot occurrence;
 MarvelProductNativeStartInitServices startinit;
 MarvelProductNativeStartInitOps startinit_ops;
 MarvelProductBootContextTailOwner boot_tail;
 MarvelProductNativeBootRouter boot_router;
 MarvelOriginalProductAudio audio;
 MarvelOriginalProductAudioApp audio_app;
 MarvelOriginalProductMessageSystem messages;
 MarvelOriginalProductMessageSystemOps messages_ops;
 MarvelOriginalProductMessageTails tails;
 MarvelOriginalProductMessageTailOps tails_ops;
 MarvelProductOriginalTypeRegistry types;
 MarvelProductInitialSaveOwner initial;
 MarvelProductNativeCoreServices core;
 MarvelProductNativeCoreSourceOps core_ops;
 MarvelProductEarlySettingsServices early;

 MarvelProductInputCtor input;

 MarvelProductDebugEpicCtor debug_epic;

 bool retained,exit_fault;
} NativeApp;
static NativeApp *actual;
static bool root(const NativeApp*a){return a&&a==actual&&a->retained&&a->generation&&a->storage&&nxIsDriveMounted('D')&&tmnxOriginalStorageOwns()&&!a->exit_fault;}
static bool epoch(void*u,uint64_t g){NativeApp*a=u;return root(a)&&g==a->generation;}
static bool process_epoch(void*u,uint64_t g,const MarvelStage01NativeBootRuntime*b){NativeApp*a=u;return epoch(a,g)&&b==&a->boot;}
static bool global_epoch(void*u,const MarvelProductGlobalServices*g,uint64_t gen){NativeApp*a=u;return epoch(a,gen)&&g==&a->globals;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.size&&a.data==b.data&&a.size==b.size;}
static bool key(MarvelCookedBytes k,const char*s){return k.data&&marvel_cooked_string_equals(k,s);}
static bool global_load(void*u,uint64_t gen,MarvelCookedBytes k){NativeApp*a=u;if(!epoch(a,gen)||!a->process.context)return false;
 if(marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_RENDERER_INIT))return key(k,"Global/RenderPriorities");
 if(a->disc.prepared&&marvel_product_frontend_disc_owns_early_global_load(&a->disc,gen,k))return true;
 /* Actual normal worker or exact original main-thread source Load. No
  * generic manifest/key allowlist or early resource adoption. */
 if(a->preload.prepared&&marvel_product_native_preload_owns_global_load(&a->preload,gen,k))return true;
 if(a->occurrence.prepared&&marvel_product_boot_occurrence_global_load(&a->occurrence,gen,k))return true;
 if(a->startinit.prepared&&marvel_product_native_startinit_global_load(&a->startinit,k))return true;
 if(SDL_ThreadID()==a->process.thread&&marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_STAGE_LIST))
   return key(k,"Stages/StageData");
 if(SDL_ThreadID()==a->process.thread&&marvel_product_global_services_step_current(&a->globals,MARVEL_GLOBAL_SPAWN_SEQUENCE_LIST))
   return key(k,"SpawnSequences/SpawnSequences");
 /* Reached source SaveGame.ResetHeroProgression nested actual CharacterManager constructor enumerates the exact original directory row. */
 if(a->player_saves.initializing&&a->player_saves.constructing<4&&a->singletons.character&&a->data.character_manager==a->singletons.character&&!a->data.characters_loaded&&a->data.character_count<64)
   return key(k,a->data.character_keys[a->data.character_count]);
 if(!a->globals.constructor_live)return false;
 switch(a->globals.ctor_current){
 case MARVEL_CTOR_ENGINE_SETTINGS:return key(k,"Global/EngineSettings");
 case MARVEL_CTOR_GAME_SETTINGS:return key(k,"Global/GameSettings");
 case MARVEL_CTOR_MENU_SETTINGS:return key(k,"Global/MenuSettings");
 case MARVEL_CTOR_ACTION_LOAD:return key(k,"Global/InputActionSets")||key(k,"InputActions/Menu")||key(k,"InputActions/Player");
 default:return false;}}
static bool ctor_visit(void*u,MarvelProductCtorStep s){NativeApp*a=u;return root(a)&&marvel_product_global_services_ctor_current(&a->globals,s);}
static bool storage(void*u,uint64_t id,uint64_t gen){NativeApp*a=u;return epoch(a,gen)&&id==a->storage&&tmnxOriginalStorageOwns();}
static bool source_step(void*u,MarvelSourceGlobalBootStep s){NativeApp*a=u;return root(a)&&marvel_product_global_services_step_current(&a->globals,s);}
static bool source_save(void*u,const MarvelProductInitialSaveOwner*s,MarvelInitialSaveKind kind){NativeApp*a=u;return root(a)&&s==&a->initial&&a->globals.constructor_live&&
 a->globals.ctor_current==MARVEL_CTOR_BLOCK_SAVE_LOAD&&s->loading&&s->load_thread_id==SDL_ThreadID()&&s->current==(int)kind;}
static bool initial_filter(void*u,uint64_t id,unsigned mode){NativeApp*a=u;return root(a)&&id==a->process.context&&mode==0&&source_save(a,&a->initial,MARVEL_INITIAL_SAVE_SETTINGS);}
static bool initial_filter_apply(void*u,uint64_t*out){NativeApp*a=u;if(!out||!initial_filter(a,a->process.context,0)||!marvel_product_process_early_filter(&a->process,0))return false;*out=a->process.context;return true;}
static bool initial_filter_owns(void*u,uint64_t id){NativeApp*a=u;return root(a)&&id==a->process.context&&marvel_product_process_initial_filter_owns(&a->process);}
static void source_exit(void*u,uint64_t gen){NativeApp*a=u;if(epoch(a,gen))a->exit_fault=true;/* actual future exit source tear-down is not in this constructor scope */}
static bool source_global_write(void*u,bool v){NativeApp*a=u;return root(a)&&marvel_product_native_preload_owns_global_write(&a->preload,v);}
static bool fresh_settings(void*u,uint64_t id,uint64_t gen){NativeApp*a=u;return epoch(a,gen)&&marvel_product_initial_save_owns_fresh_settings(&a->initial,id,gen);}
static bool settings_id(void*u,uint64_t*out){NativeApp*a=u;return root(a)&&marvel_product_initial_save_read_settings(&a->initial,out);}
static bool owns_source_character(void*u,uint64_t id){NativeApp*a=u;return root(a)&&marvel_product_source_character_construct_owns(&a->singletons,id);}
/* These source requests occur only after this original constructor scope.
 * Explicit fail-closed production boundaries, never fabricate source state. */
static bool later_controller(void*u,uint64_t c,uint64_t x,uint64_t v){(void)u;(void)c;(void)x;(void)v;return false;}
static bool later_controller_tick(void*u,uint64_t c,uint64_t v){(void)u;(void)c;(void)v;return false;}
static bool later_save_req(void*u,unsigned p,unsigned slot){(void)u;(void)p;(void)slot;return false;}
static bool later_missing_save(void*u,const MarvelSourceSaveGame*s){(void)u;(void)s;return false;}
static bool later_save_done(void*u,const MarvelSourceSaveGame*s){NativeApp*a=u;return root(a)&&marvel_original_product_messages_player_save_done9(&a->messages,&a->player_saves,s);}
static bool later_join(void*u,uint64_t visit,unsigned p,uint64_t c,uint64_t s){(void)u;(void)visit;(void)p;(void)c;(void)s;return false;}
static bool later_player(void*u,const MarvelSourcePlayer*p){(void)u;(void)p;return false;}
static bool source_game_mode(void*u,unsigned*out){NativeApp*a=u;return root(a)&&marvel_product_source_game_info_mode(&a->singletons,out);}
static bool later_spawn(void*u,uint64_t s,uint64_t p,MarvelStage01EarlierSpawnView*v){(void)u;(void)s;(void)p;(void)v;return false;}
static bool later_template(void*u,uint64_t c,MarvelCookedBytes k,bool q,uint64_t*out){NativeApp*a=u;return root(a)&&marvel_product_native_preload_resolve_template(&a->preload,c,k,q,out);}
static bool later_dlc(void*u,MarvelCookedBytes k,bool*out){(void)u;(void)k;(void)out;return false;}
static bool later_stage(void*u,const MarvelStageDataObject*r){(void)u;(void)r;return false;}
static bool later_anim_id(void*u,uint64_t*out){NativeApp*a=u;return root(a)&&marvel_product_native_startinit_animation_singleton(&a->startinit,out);}
static bool later_cursor(void*u,uint64_t id,MarvelCookedBytes k){NativeApp*a=u;return root(a)&&marvel_product_native_startinit_cursor_visit(&a->startinit,id,k);}
static const AnimMarvelMessageOps* later_cursor_msg(void*u,const Animator*x){NativeApp*a=u;return root(a)?marvel_product_native_startinit_cursor_messages(&a->startinit,x):NULL;}
static bool spawn_source(void*u,MarvelCookedBytes k,MarvelCookedBytes b,uint64_t gen){NativeApp*a=u;return epoch(a,gen)&&marvel_stage01_product_global_content_owns(&a->content,k,b,gen);}
static bool later_network_channel(void*u,uint64_t id,unsigned ch){NativeApp*a=u;return root(a)&&marvel_product_boot_occurrence_network_channel(&a->occurrence,id,ch);}
static bool later_network_tick(void*u,uint64_t id,uint64_t v,float f){NativeApp*a=u;return root(a)&&marvel_product_boot_occurrence_network_tick(&a->occurrence,id,v,f);}
static bool later_network_login(void*u,uint64_t id,bool request){(void)u;(void)id;(void)request;return false;}
static bool later_network_packet(void*u,uint64_t id,uint64_t v,unsigned p,const void*d,bool rel,const void*r){NativeApp*a=u;return root(a)&&marvel_product_boot_occurrence_network_packet(&a->occurrence,id,v,p,d,rel,r);}
/* Source message list is genuinely empty before early Save9. Actual later
 * source Link/receiver state is not fabricated by this constructor scope. */
static bool later_message_link(void*u,const MarvelOriginalGlobalAudioLink*l,bool add){(void)u;(void)l;(void)add;return false;}
static bool later_message_state(void*u,const MarvelOriginalGlobalAudioLink*l,bool*a,bool*b){(void)u;(void)l;(void)a;(void)b;return false;}
static bool later_message_should(void*u,const MarvelOriginalGlobalAudioLink*l,const MarvelOriginalGlobalMessage*m,bool*out){(void)u;(void)l;(void)m;(void)out;return false;}
static bool later_message_process(void*u,const MarvelOriginalGlobalAudioLink*l,const MarvelOriginalGlobalMessage*m){(void)u;(void)l;(void)m;return false;}
static bool message_context(void*u,const MarvelOriginalGlobalMessage*m,bool*out){NativeApp*a=u;return root(a)&&marvel_original_product_message_context_tail(&a->tails,m,out);}
static bool message_gameinfo(void*u,const MarvelOriginalGlobalMessage*m,bool*out){NativeApp*a=u;return root(a)&&marvel_original_product_message_gameinfo_tail(&a->tails,m,out);}
/* Global content/source actual activation occurs after the original process
 * source ctor and before any EngineSettings source lookup or early message. */
static bool context_ctor(void*u,MarvelProductCtorStep s,MarvelCookedBytes b,uint64_t*out){NativeApp*a=u;return ctor_visit(a,s)&&s==MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT&&
 marvel_product_process_ctor_visit(&a->process,s,b,out)&&marvel_product_frontend_disc_activate_global(&a->disc)&&
 marvel_original_product_message_tails_bind_context_ctor(&a->tails,*out);}
static bool context_ctor_owns(void*u,MarvelProductCtorStep s,uint64_t id){NativeApp*a=u;return root(a)&&s==MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT&&marvel_product_process_ctor_owns(&a->process,s,id)&&a->disc.global_active&&a->tails.context_identity==id;}
static bool later_worker(void*u,uint64_t g){NativeApp*a=u;return epoch(a,g)&&marvel_product_native_preload_owns_worker(&a->preload,g);}
#ifdef MARVEL_PRODUCT_DISC_LOAD_ROUTE_V2
static bool later_route(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductFrontendLoadRoute*out){NativeApp*a=u;
 if(!root(a))return false;
 if(marvel_product_native_preload_owns_worker(&a->preload,a->generation))return marvel_product_native_preload_read_route(&a->preload,c,k,out);
 return marvel_product_native_startinit_route(&a->startinit,c,k,out)||marvel_product_boot_occurrence_cursor_route(&a->occurrence,c,k,out)||marvel_product_native_overlay_boot_load_route(&a->overlay_root,c,k,out);
}
#else
static bool later_route(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k,bool*f,bool*p,bool*w){(void)u;(void)c;(void)k;(void)f;(void)p;(void)w;return false;}
#endif
static bool later_language_change(void*u,int i){NativeApp*a=u;return root(a)&&marvel_product_native_startinit_language_change(&a->startinit,i);}
static bool later_japanese(void*u,bool v){NativeApp*a=u;return root(a)&&marvel_product_native_startinit_set_japanese(&a->startinit,v);}
static bool later_lang_send(void*u){NativeApp*a=u;return root(a)&&marvel_product_native_startinit_language_notice(&a->startinit);}
static bool later_native_load(void*u,const MarvelProductAnimatorSource*s,bool p){NativeApp*a=u;
 if(!root(a))return false;
 if(marvel_product_native_preload_owns_worker(&a->preload,a->generation))return marvel_product_native_preload_owns_native_load(&a->preload,s,p);
 return marvel_product_native_startinit_native_load(&a->startinit,s,p)||marvel_product_boot_occurrence_cursor_native(&a->occurrence,s,p)||marvel_product_native_overlay_boot_native_load(&a->overlay_root,s,p);
}
static bool later_native_existing(void*u,const MarvelProductAnimatorSource*s,const MarvelRetainedAnimAsset*b){NativeApp*a=u;return root(a)&&(marvel_product_native_preload_owns_existing(&a->preload,s,b)||marvel_product_boot_occurrence_cursor_existing(&a->occurrence,s,b));}
static bool later_native_promotion(void*u,const MarvelProductAnimatorSource*s,const MarvelRetainedAnimAsset*a){(void)u;(void)s;(void)a;return false;}
static bool later_view_release(void*u,const MarvelProductContentContext*c,const MarvelFrontendAnimLease*l){NativeApp*a=u;return root(a)&&marvel_product_native_overlay_boot_view_release(&a->overlay_root,c,l);}
static bool later_context_retire(void*u,const MarvelProductContentContext*c,const MarvelRetainedAnimAsset*a){(void)u;(void)c;(void)a;return false;}
static bool later_frame(void*u,uint64_t f){(void)u;(void)f;return false;}
static const MarvelFrontendFontManifestSpec fonts[8]={
 {"manifest/ScopeFontNutshellNews.mfnb","364d02242c23cb990a27ec3bf4e075af7894a5db4e009f3e0cc674996c09bc9a",2360525,5u<<20},
 {"manifest/ScopeFontHUDNumbers.mfnb","1a9e5de16d14f879d49e5de3beb422baefc968e106b97d1685402137e21cb7ff",867,1u<<20},
 {"manifest/ScopeFontAverageJoe.mfnb","b09a27ce412dd7f018bd2530f644914a4c02253cd363483cf822e07b4a2b81a2",2379171,6u<<20},
 {"manifest/ScopeFontGroundhog.mfnb","d3728e72fb6ee8537cf59d0736b4874ac7a1d18bf314764c421abf57a6a16941",2360450,6u<<20},
 {"manifest/ScopeFontPommeTilt.mfnb","b09bb4aa3a801928a2f085bdd78ed897ac9509f48ef7a0121c3e6356196a84b7",2361386,3u<<20},
 {"manifest/ScopeFontPommeTiltThin.mfnb","6cfefe076e58c72d3d41498d9ebd2d3d02de0839ede7fa63709580479e981281",2361462,3u<<20},
 {"manifest/ScopeFontRivet.mfnb","f20bc679528e2e4eb28c3d035e603477247cd65a3aee16040ccdacce5b188acb",2360374,8u<<20},
 {"manifest/ScopeFontVirtue.mfnb","bc3e5a4b41f3e0cc087d9a2a15b5e6484b127370108fca2960885bdec621dbdf",2360375,6u<<20}};
static bool later_current_language(void*u,const MarvelStage01NativeBootRuntime*b,const MarvelNYNativeCurrentContext*c){(void)u;(void)b;(void)c;return false;}
static bool later_multidash_language(void*u,MarvelProductMultiDashOwner*d){NativeApp*a=u;return root(a)&&marvel_product_native_overlay_boot_multidash_language(&a->overlay_root,d);}
static bool bind_source(void*u,MarvelProductGlobalServices*g){NativeApp*a=u;if(!root(a)||g!=&a->globals||!a->app.prepared)return false;
 marvel_smoke_record[3]=5;
 a->messages_ops=(MarvelOriginalProductMessageSystemOps){a,global_epoch,later_message_link,later_message_state,later_message_should,later_message_process,message_context,message_gameinfo};
 a->tails_ops=(MarvelOriginalProductMessageTailOps){a,global_epoch,later_current_language,later_multidash_language};
 if(!marvel_original_product_messages_prepare(&a->messages,g,&a->messages_ops)||
    !marvel_original_product_message_tails_prepare(&a->tails,&a->app,&a->process,&a->render,&a->singletons,&a->tails_ops))return false;
 marvel_smoke_record[3]=6;
 a->core_ops=(MarvelProductNativeCoreSourceOps){a,global_epoch,later_network_channel,later_network_tick,later_network_login,later_network_packet};
 return marvel_product_native_core_services_prepare(&a->core,&a->core_ops,g,&a->process,&a->platform,&a->initial,&a->input,&a->debug_epic,&a->early,&a->network,&a->messages);
}
static bool platform_actual_paris(void*u,uint64_t id){NativeApp*a=u;return root(a)&&id==a->process.paris&&id==a->globals.ctor[MARVEL_CTOR_PARIS_ENGINE];}
static bool platform_actual_visit(void*u,MarvelPlatformControllerCaller caller,uint64_t visit){NativeApp*a=u;return root(a)&&caller==MARVEL_PLATFORM_INITIALIZE&&source_step(a,MARVEL_GLOBAL_PLATFORM_INIT)&&visit==a->platform.platform_init;}
static bool platform_input_ready(void*u,bool*out){NativeApp*a=u;if(!root(a)||!out)return false;*out=a->input.input_initialized&&tmnxOriginalPreRendererInputReady();return true;}
static bool platform_read_plugged(void*u,int32_t*type,uint64_t*instance){NativeApp*a=u;if(!root(a)||!type||!instance||!source_step(a,MARVEL_GLOBAL_PLATFORM_INIT)||!tmnxOriginalPreRendererInputScan())return false;
 uint64_t epoch=0;for(unsigned i=0;i<4;++i){TmnxOriginalPadSample p;if(!tmnxOriginalPadRead(i,&p)||!p.scan_epoch||(epoch&&epoch!=p.scan_epoch))return false;epoch=p.scan_epoch;
 /* The actual attached-device branch requires original native AddPlayer and source controller registration, never infer a selection or silently suppress an attached device. */
 if(p.attached)return false;}*type=-1;*instance=0;return true;}
static bool platform_local_count(void*u,size_t*out){NativeApp*a=u;if(!root(a)||!out||!source_step(a,MARVEL_GLOBAL_PLATFORM_INIT)||!a->data.players_constructed||!marvel_source_players_owns_constructor(&a->data.players,a->data.player_manager,false))return false;*out=a->data.players.count;return true;}
static bool future_platform_add(void*u,int32_t t,uint64_t inst,bool initial,uint64_t*out){(void)u;(void)t;(void)inst;(void)initial;(void)out;return false;}
static bool future_platform_owns(void*u,uint64_t id,int32_t t,uint64_t inst){(void)u;(void)id;(void)t;(void)inst;return false;}
static bool future_platform_alias(void*u,const char*k,const char*v){(void)u;(void)k;(void)v;return false;}
static bool prepare_platform_controllers(NativeApp*a){
 a->controller_ops=(MarvelProductPlatformControllerOps){a,platform_actual_paris,platform_actual_visit,platform_input_ready,platform_read_plugged,platform_local_count,future_platform_add,future_platform_owns,future_platform_alias,future_platform_alias};
 return marvel_product_platform_controller_prepare(&a->controllers,&a->controller_ops,a->process.paris);
}
static bool source_debug_tick(void*u,float dt){NativeApp*a=u;return root(a)&&a->boot_tail.prepared&&a->outer.fixed_live&&a->app.boot_prepared&&dt==a->outer.fixed_dt;}
static bool future_source_parse(void*u,const MarvelProductAnimationMessageClass*c,const char*x,void**out){(void)u;(void)c;(void)x;(void)out;return false;}
static bool future_source_retain(void*u,void*p){(void)u;(void)p;return false;}
static void future_source_release(void*u,void*p){(void)u;(void)p;}
/* Actual original AppOwner.prepare_boot_after_constructor, not CIP
 * diagnostic. The existing same ContextManager.Init source prefix,
 * MenuContext-created PlayerManager/4 saves and selected AudioEvent
 * source class are already live. The application will bind the same
 * GlobalProvider and BootRuntime after this callback; no source bit is
 * written by native preloader reservation. Additional genuine root
 * MainFlow/Debug/Achievement preparation remains the caller's ownership. */
static bool prepare_startinit_services(NativeApp*a){
 if(a->startinit.prepared)return !a->startinit.failed;
 a->startinit_ops=(MarvelProductNativeStartInitOps){a,epoch,source_debug_tick,future_source_parse,future_source_retain,future_source_release};
 if(!marvel_product_native_startinit_prepare(&a->startinit,&a->startinit_ops,&a->globals,&a->process,&a->core,&a->provider,&a->messages,&a->overlay_root,&a->debug,&a->animation))return false;
 a->animation_ops=a->startinit.animation_ops;
 return true;
}
static bool prepare_native_boot_after_context(void*u,const MarvelProductGlobalServices*g,
    const MarvelStage01NativeBootRuntimeConfig*in,MarvelStage01NativeBootRuntimeConfig*out)
{
 NativeApp*a=u;
 if(!root(a)||g!=&a->globals||!in||!out||!a->globals.initialize_context_prefix_complete||
    !a->overlays.context_initialized||!a->dash.initialized||!a->dash.reset||
    !a->data.players_constructed||!a->data.characters_loaded||a->data.character_count!=15||
    !a->player_saves.initialized||a->player_saves.registered!=4||a->data.players.count||
    a->data.players.last_join)return false;
 if(!prepare_startinit_services(a))return false;
 return marvel_original_product_audio_app_root_resume_current(&a->audio_root,g,in,out)&&
    marvel_product_native_preload_bindings_prepare(&a->preload,NULL,&a->process,&a->disc,&a->provider,&a->messages,&a->workers,&a->leaves,&a->network,&a->audio_app);
}
static bool construct(NativeApp*a){
 a->process_ops=(MarvelProductProcessCtorOps){a,process_epoch,global_load,initial_filter,source_exit,source_global_write};
 marvel_smoke_record[3]=1;
 if(!marvel_product_process_ctor_prepare(&a->process,&a->process_ops,&a->globals,&a->boot,&a->content,a->generation,&a->serial))return false;
 a->disc_ops=(MarvelProductFrontendDiscSourceOps){a,later_worker,later_route,later_language_change,later_japanese,later_lang_send,later_native_load,later_native_existing,later_view_release,later_context_retire,later_frame,later_native_promotion,later_frame};
 marvel_smoke_record[3]=2;
 if(!marvel_product_frontend_disc_prepare(&a->disc,&a->disc_ops,&a->process,&a->boot,&a->globals,&a->frontend,512))return false;
 a->provider_ops=(MarvelProductGlobalProviderOps){.ctx=a,.owns_actual_application=epoch,.read_settings_identity=settings_id,.read_actual_animation_message_singleton=later_anim_id,.owns_actual_cursor_visit=later_cursor,.cursor_actual_messages=later_cursor_msg};
 if(!marvel_product_process_ctor_bind_leaves(&a->process,&a->provider_ops)||!marvel_product_core_ctor_bind(&a->provider_ops,&a->initial,&a->input,&a->debug_epic))return false;
 a->provider_ops.ctor[MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT]=(MarvelProductCtorLeaf){a,context_ctor,context_ctor_owns};
 a->provider_ops.ctor[MARVEL_CTOR_PLAYER_TYPES]=(MarvelProductCtorLeaf){&a->types,marvel_product_original_types_ctor,marvel_product_original_types_owns};
 a->provider_ops.ctor[MARVEL_CTOR_SCENE_TYPES]=a->provider_ops.ctor[MARVEL_CTOR_PLAYER_TYPES];
 a->spawn_ops=(MarvelNativeSpawnSequenceOps){.ctx=a,.owns_source=spawn_source};
 marvel_smoke_record[3]=3;
 if(!marvel_product_global_provider_prepare(&a->provider,&a->provider_ops,&a->globals,&a->platform,&a->settings,&a->controllers,&a->render,&a->audio,&a->singletons,&a->player_saves,&a->local,&a->overlays,&a->achievements,&a->debug,&a->animation,&a->animation_ops,&a->attack,&a->spawn,&a->spawn_ops))return false;
 a->data_ops=(MarvelStage01ProductGlobalDataOps){.ctx=a,.owns_source_visit=source_step,.owns_character_manager_construct=owns_source_character,.owns_storage=storage,.owns_fresh_settings=fresh_settings,
 .owns_controller_visit=later_controller,.owns_controller_tick=later_controller_tick,.owns_initial_player_save_request=later_save_req,.owns_missing_save_completion=later_missing_save,.send_save_done_loading9=later_save_done,
 .owns_actual_join=later_join,.send_player_added3=later_player,.read_actual_game_mode=source_game_mode,.energy_bar_filled=later_player,.write_player_packet10=later_player,.read_earlier_spawn_view=later_spawn,
 .resolve_template_identity=later_template,.read_source_dlc_unlocked=later_dlc,.owns_stage_selection=later_stage};
 marvel_smoke_record[3]=4;
 if(!marvel_product_global_services_prepare(&a->globals,&a->provider.ops,&a->data,&a->data_ops,&a->content,&a->frontend,&a->workers.source,fonts,8,39u<<20,a->generation,a->storage,&a->serial))return false;
 a->app_ops=(MarvelStage01ProductApplicationSourceOps){.ctx=a,.owns_actual_application=epoch,.actual_global_provider=&a->provider,.actual_type_registry=&a->types,.actual_message_system=&a->messages,
 .actual_product_audio=&a->audio,.actual_boot_workers=&a->workers,.actual_preload_leaves=&a->leaves,.actual_audio_app=&a->audio_app,.actual_multidash=&a->dash,
 .prepare_global_source_bindings=bind_source,.prepare_boot_after_constructor=prepare_native_boot_after_context};
 marvel_smoke_record[3]=7;
 if(!marvel_stage01_product_application_construct_original(&a->app,&a->globals,&a->boot,&a->app_ops,&a->serial))return false;
 marvel_smoke_record[3]=8;
 /* Actual source prefix only: subsequent normal StartInit is not reached.
  * Original ctor completed and all 23 source leaf receipts are real. */
 return a->app.constructor_complete&&a->globals.constructed&&!a->app.boot_prepared&&!a->boot.prepared&&a->process.context&&a->input.input_initialized&&a->initial.joined&&a->initial.completed==2&&
 a->messages.saves9==2&&a->messages.achievement_identity&&a->types.stores==7&&a->network.initialized&&a->network.packet_count==20&&a->platform.renderer&&a->platform.flags&&a->data.settings_ready&&
 !a->data.players_constructed&&!a->data.current_stage&&!a->boot.manager.current;
}
/* Same actual process owner and source renderer. Calls only the genuine
 * original Renderer.Init registration. Later source callbacks are denied
 * until actual complete overlay/context owner is supplied, never guessed. */
static bool render_settings(void*u,uint64_t id,int*m){NativeApp*a=u;return root(a)&&marvel_product_native_platform_read_display(&a->platform,id,m);}
static bool render_fullscreen(void*u,int mode,unsigned w,unsigned h){NativeApp*a=u;return root(a)&&marvel_product_native_platform_owns_fullscreen(&a->platform,mode,w,h);}
static bool render_outer(void*u,uint64_t v,float dt){NativeApp*a=u;return root(a)&&marvel_product_native_outer_owns_frame(&a->outer,v,dt);}
static bool render_effect_invocation(void*u,const MarvelProductBootRenderer*r,const char*k,uint64_t id,const MarvelSourceShaderInvocation*x,bool pixel){(void)u;(void)r;(void)k;(void)id;(void)x;(void)pixel;return false;/* actual effect program install != actual render invocation */}
static bool later_multidash(void*u,MarvelProductMultiDashOwner*d){(void)u;(void)d;return false;}
static bool later_menu_ctor(void*u,uint64_t id){(void)u;(void)id;return false;}
static bool render_manager(void*u,const MarvelStage01NativeBootRuntime*b,const MarvelProductBootRenderer*r){NativeApp*a=u;uint64_t id=0;bool load=false,save=false;return root(a)&&a->app.constructor_complete&&b==&a->boot&&r==&a->render.renderer&&
 marvel_product_process_context_read(&a->process,&id,&load,&save)&&id==a->process.context&&load&&save;}
static bool later_toggle(void*u,uint64_t id,bool enabled){(void)u;(void)id;(void)enabled;return false;}
static bool render_filter(void*u,unsigned mode){NativeApp*a=u;return root(a)&&mode==0&&marvel_product_process_initial_filter_owns(&a->process)&&source_step(a,MARVEL_GLOBAL_APPLY_DISPLAY_FILTER);}
static bool later_outer_render(void*u,const MarvelProductBootRenderer*r,uint64_t id){NativeApp*a=u;return root(a)&&r==&a->render.renderer&&marvel_product_native_outer_owns_frame(&a->outer,id,a->outer.elapsed);}
static bool later_custom_render(void*u,const MarvelStage01NativeBootRuntime*b,bool*noneditor,bool*custom){(void)u;(void)b;(void)noneditor;(void)custom;return false;}
static bool later_offset(void*u,const MarvelStage01NativeBootRuntime*b){(void)u;(void)b;return false;}
static bool later_draw(void*u,uint64_t id){(void)u;(void)id;return false;}
static bool later_debug_tail(void*u,C3D_RenderTarget*t,uint64_t id,bool shader){(void)u;(void)t;(void)id;(void)shader;return false;}
static bool later_local_outer(void*u,MarvelSourceGlobalBootStep s,uint64_t id){(void)u;(void)s;(void)id;return false;}
static bool later_continue(void*u,const MarvelStage01NativeBootRuntime*b,uint64_t v){(void)u;(void)b;(void)v;return false;}
static bool prepare_renderer(NativeApp*a){
 if(!root(a)||!a->app.constructor_complete||!a->globals.constructed)return false;
 a->native_local_ops=(MarvelProductNativeLocalOps){a,global_epoch,later_local_outer};
 if(!marvel_product_native_local_prepare(&a->native_local,&a->native_local_ops,&a->core,&a->local))return false;
 a->composition_ops=(MarvelOriginalBootCompositionRootSourceOps){a,later_continue};
 if(!marvel_original_boot_composition_root_prepare(&a->composition_root,&a->app,&a->render,&a->outer,&a->process,&a->overlay_runtime,&a->composition_ops)||
    !marvel_product_boot_render_root_prepare(&a->render_root,&a->app,&a->render,&a->outer,&a->composition_root,&a->overlay_root,&a->main_menu))return false;
 static const uint8_t mbtx[32]={0xb1,0x52,0xd9,0x47,0x07,0x0b,0x04,0x80,0xd1,0x07,0x15,0x09,0x96,0xc7,0xb0,0xd1,0xf3,0x0d,0xb6,0x58,0xef,0x5c,0x1c,0x71,0x92,0xb0,0x4b,0x84,0xab,0xae,0x48,0xfc};
 return marvel_product_boot_render_registration_prepare(&a->render,&a->render_root.ops,&a->globals,&a->boot,&a->dash,mbtx,"d1d758d2079b81fc29cbf6a47e16ea838d9a661a6f0a3b08603907e7fb304b6e")&&
  marvel_original_boot_composition_root_adopt_initial_filter(&a->composition_root);
}
/* Same actual source singleton and SaveSystem registrations, no source
 * participant creation, no LoadAllSaves request or consent in Initialize. */
static bool source_manager_type(void*u){NativeApp*a=u;const MarvelProductOriginalType*t=0;return root(a)&&a->types.stores==7&&marvel_product_original_types_lookup(&a->types,MARVEL_TYPE_PLAYER_INFO,&t)&&t;}
static bool source_character_getter(void*u){NativeApp*a=u;return root(a)&&((source_step(a,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)&&a->player_saves.initializing&&a->player_saves.constructing<4&&a->data.players_constructed)||marvel_product_boot_occurrence_character_getter(&a->occurrence));}
static bool source_player_getter(void*u){NativeApp*a=u;return root(a)&&(marvel_product_native_overlay_boot_owns_player_getter(&a->overlay_root)||marvel_product_boot_occurrence_player_getter(&a->occurrence)); }
static bool source_gameinfo_getter(void*u){NativeApp*a=u;return root(a)&&(source_step(a,MARVEL_GLOBAL_GAMEINFO_INIT)||marvel_product_boot_occurrence_gameinfo_getter(&a->occurrence));}
static bool source_noneditor(void*u,bool*out){NativeApp*a=u;if(!root(a)||!out||!a->platform.no_startup_args)return false;*out=false;return true;}
static bool later_gameinfo_write(void*u,unsigned p,unsigned v){(void)u;(void)p;(void)v;return false;}
static bool owns_manager(void*u,uint64_t id){NativeApp*a=u;bool l=false,s=false;uint64_t actual=0;return root(a)&&marvel_product_process_context_read(&a->process,&actual,&l,&s)&&id==actual&&l&&s;}
static bool save_manager_init(void*u,uint64_t id,const MarvelSourcePlayerManager*p){NativeApp*a=u;return source_player_getter(a)&&p==&a->data.players&&id==a->singletons.player&&id==a->data.player_manager&&p->count==0&&marvel_source_players_owns_constructor(p,id,true);}
static const MarvelSourceSaveGame *source_save_row(NativeApp*a,unsigned i){return i<4?(i?&a->player_saves.additional[i-1].save:&a->data.save.save):NULL;}
static bool save_ctor(void*u,uint64_t manager,unsigned i,const MarvelSourceSaveGame*s){NativeApp*a=u;const MarvelProductOriginalType*t=0;return root(a)&&a->player_saves.initializing&&a->player_saves.constructing==i&&s==source_save_row(a,i)&&s&&s->id&&s->player_index==i&&!s->save_slot&&!s->loaded&&!s->accepted_eula&&manager==a->data.player_manager&&marvel_product_original_types_lookup(&a->types,MARVEL_TYPE_SAVE_GAME,&t)&&t;}
static bool save_register(void*u,unsigned i,MarvelSourceSaveGame*s,uint64_t*out){NativeApp*a=u;if(!out||i>=4||!save_ctor(a,a->data.player_manager,i,s)||a->registered_save[i]||a->registered_save_id[i]||s->hero_count!=a->data.catalog.count||s->hero_count!=15)return false;
 a->registered_save[i]=s;a->registered_save_id[i]=s->id;*out=s->id;return true;}
static bool save_registered(void*u,unsigned i,const MarvelSourceSaveGame*s,uint64_t id){NativeApp*a=u;return root(a)&&i<4&&s==source_save_row(a,i)&&s==a->registered_save[i]&&id&&id==s->id&&id==a->registered_save_id[i]&&s->catalog==&a->data.catalog;}
static bool later_save_request_visit(void*u,unsigned i,const MarvelSourceSaveGame*s){(void)u;(void)i;(void)s;return false;}
static bool link_manager(void*u,const MarvelProductPlayerSaveRegistry*r,const MarvelSourcePlayerManager*p,uint64_t id){NativeApp*a=u;return root(a)&&marvel_original_product_audio_app_root_player_2_1(&a->audio_root,r,p,id);}
static bool owns_manager_links(void*u,const MarvelProductPlayerSaveRegistry*r,const MarvelSourcePlayerManager*p,uint64_t id){NativeApp*a=u;return root(a)&&marvel_original_product_audio_app_root_owns_player_2_1(&a->audio_root,r,p,id);}
static bool early_message_gate(void*u,const Animator*a,bool*enabled){(void)u;(void)a;(void)enabled;return false;/* only message-free source clips are supported by this owner */}
static bool early_message_can(void*u,const Animator*a,const AnimSet*origin,uint32_t kind,int32_t type,const char*data){(void)u;(void)a;(void)origin;(void)kind;(void)type;(void)data;return false;}
static const AnimMarvelMessageOps* early_anim_messages(void*u,const MarvelNativeMenuControl*n,const MarvelFrontendAnimLease*l,const Animator*anim){NativeApp*a=u;
 if(!root(a)||!n||!n->source||!l||!l->lease||!l->view||!l->view->hdr||!anim||anim->set!=l->view)return NULL;
 /* Actual source native lease and typed control are proven by presenter and retained owner; require actual frame message absence, otherwise fail closed at native clip admission. */
 return &a->early_empty_messages;
}
static bool overlay_network_settings(void*u,bool*s,bool*c,bool*l,bool*p,char*start){(void)u;(void)s;(void)c;(void)l;(void)p;(void)start;return false;/* awaiting exact typed source settings leaf */}
static bool later_derived_tick(void*u,uint64_t v,float dt){(void)u;(void)v;(void)dt;return false;}
static bool later_freeze(void*u,bool*out){(void)u;(void)out;return false;}
static bool later_language_notice(void*u){NativeApp*a=u;return root(a)&&marvel_product_native_startinit_owns_language_notice(&a->startinit);}
static bool overlay_sound_looped(void*u,MarvelCookedBytes k,bool*out){NativeApp*a=u;return root(a)&&marvel_original_product_audio_app_root_read_sound_looped(&a->audio_root,k,out);}
static bool prepare_context_storage(NativeApp*a){
 marvel_smoke_record[3]=12;
 a->singleton_ops=(MarvelProductSourceSingletonOps){a,epoch,source_manager_type,source_character_getter,source_player_getter,source_gameinfo_getter,source_noneditor,later_gameinfo_write,owns_manager};
 a->player_save_ops=(MarvelProductPlayerSaveRegistryOps){a,save_manager_init,save_ctor,save_register,save_registered,later_save_request_visit,later_save_request_visit,link_manager,owns_manager_links};
 if(!marvel_product_source_singletons_prepare(&a->singletons,&a->singleton_ops,&a->globals)||!marvel_product_player_saves_prepare(&a->player_saves,&a->player_save_ops,&a->globals))return false;
 marvel_smoke_record[3]=13;
 if(!marvel_original_product_audio_app_root_prepare_context_prefix(&a->audio_root,&a->app,&a->paris))return false;
 marvel_smoke_record[3]=14;
 size_t n=0;void *manifest=dataReadFile("manifest/ScopeMenu.mmtx",&n);
 static const uint8_t mmtx[32]={0xd4,0x52,0xa6,0x57,0x82,0xe0,0xcc,0xa7,0x11,0xe4,0xe7,0x4c,0xef,0x62,0x8d,0x89,0x2e,0xa8,0xf5,0xbe,0xc9,0x9b,0xb4,0x9e,0x67,0x0b,0x81,0x20,0x27,0x2d,0xf7,0x9b};
 if(!manifest||!n)return false;a->menu_texture_manifest=(MarvelCookedBytes){manifest,n};
 a->early_empty_messages=(AnimMarvelMessageOps){a,early_message_gate,early_message_can,NULL,NULL};
 a->overlay_ops=(MarvelProductNativeOverlayBootOps){.ctx=a,.owns_actual_application=epoch,.read_actual_network_menu_settings=NULL,.owns_actual_derived_tick=later_derived_tick,.read_actual_freeze=later_freeze,.owns_original_language_notice=later_language_notice,.actual_animator_messages=NULL,.read_actual_menu_sound_looped=overlay_sound_looped};
 if(!marvel_product_native_overlay_boot_prepare(&a->overlay_root,&a->overlay_ops,&a->globals,&a->process,&a->core,&a->disc,&a->render,&a->overlays,&a->messages,&a->dash,a->menu_texture_manifest,mmtx))return false;
 marvel_smoke_record[3]=15;
 if(!marvel_stage01_product_application_initialize_context_prefix(&a->app))return false;
 marvel_smoke_record[3]=16;
 return marvel_source_global_boot_context_prefix_owns(&a->boot.global)&&a->globals.initialize_context_prefix_complete&&a->overlays.context_initialized&&a->overlays.dlc_initialized&&a->dash.initialized&&a->dash.reset&&a->data.players.count==0&&!a->boot.prepared&&!a->boot.manager.current&&!a->boot.global.start_returned&&a->player_saves.initialized&&a->player_saves.registered==4&&!a->player_saves.requested&&!a->data.save.save.accepted_eula;
}
/* Explicit real source prefix API: actual original ENGINE_INITIALIZE then
 * Renderer.Init, no subsequent source ContextManager/StartInit readiness. */
static bool initialize_renderer(NativeApp*a){
 marvel_smoke_record[3]=9;
 static const MarvelFrontendFontManifestSpec debug_spec={"manifest/ScopeFontDebug.mfnb","e79ef55cb6f54435885b87cdd14dfffa4c513eb0fc55bac464e24a4665cba44f",262144,1048576};
 if(!marvel_product_global_services_bind_debug_font(&a->globals,&debug_spec)||!prepare_renderer(a))return false;
 marvel_smoke_record[3]=10;
 if(!marvel_stage01_product_application_initialize_renderer_prefix(&a->app))return false;
 marvel_smoke_record[3]=11;
 return marvel_source_global_boot_renderer_prefix_owns(&a->boot.global)&&a->globals.initialize_renderer_prefix_complete&&
  a->render.renderer.prefix_ready&&a->render.renderer.tail_ready&&a->frontend.buttons_ready&&a->frontend.controllers.live_count==260&&
  !a->boot.prepared&&!a->boot.manager.current&&!a->boot.global.start_returned&&!a->boot.global.initial_request_reached&&!a->data.players_constructed;
}
static bool startinit_fonts(NativeApp*a){
 marvel_smoke_record[3]=17;
 if(!prepare_startinit_services(a)||!prepare_platform_controllers(a))return false;
 marvel_smoke_record[3]=18;
 if(!marvel_stage01_product_application_startinit_fonts_prefix(&a->app))return false;
 marvel_smoke_record[3]=19;
 return marvel_source_global_boot_start_prefix_owns(&a->boot.global)&&a->globals.start_prefix_complete&&a->frontend.loc_ready&&a->frontend.fonts_ready&&a->animation.initialized&&a->debug.stats_initialized&&a->provider.cursor_ready&&a->platform.platform_initialized&&a->controllers.input_retry==79&&!a->data.players.count&&!a->data.save.save.accepted_eula&&!a->boot.global.start_returned&&!a->boot.global.initial_request_reached&&!a->workers.prepared&&!a->boot.prepared;
}
static void receipt(const NativeApp*a,bool ok){
 if(!a)return;const MarvelProductGlobalServices*g=&a->globals;
 marvel_smoke_record[4]=(uint32_t)g->ctor_current;marvel_smoke_record[5]=g->constructed;marvel_smoke_record[6]=a->app.constructor_complete;marvel_smoke_record[7]=a->app.boot_prepared;
 for(unsigned i=0;i<MARVEL_CTOR_COUNT;i++)marvel_smoke_record[8+i]=(uint32_t)g->ctor[i];
 marvel_smoke_record[31]=(uint32_t)a->process.paris;marvel_smoke_record[32]=(uint32_t)a->process.project;marvel_smoke_record[33]=(uint32_t)a->process.context;
 marvel_smoke_record[34]=(uint32_t)a->disc.master.count;marvel_smoke_record[35]=a->disc.global_active;marvel_smoke_record[36]=(uint32_t)a->content.count;
 marvel_smoke_record[37]=(uint32_t)a->input.source_scan;marvel_smoke_record[38]=(uint32_t)a->data.input.record_count;marvel_smoke_record[39]=a->input.input_initialized;
 marvel_smoke_record[40]=a->initial.count;marvel_smoke_record[41]=a->initial.completed;marvel_smoke_record[42]=a->initial.joined;marvel_smoke_record[43]=a->initial.settings_tail;
 marvel_smoke_record[44]=a->initial.rows[0].loaded;marvel_smoke_record[45]=a->initial.rows[1].loaded;marvel_smoke_record[46]=(uint32_t)a->messages.saves9;
 marvel_smoke_record[47]=(uint32_t)a->messages.achievement_identity;marvel_smoke_record[48]=(uint32_t)a->network.packet_count;marvel_smoke_record[49]=a->network.eos_logged_in;
 marvel_smoke_record[50]=a->types.stores;marvel_smoke_record[51]=a->platform.device_width;marvel_smoke_record[52]=a->platform.device_height;
 marvel_smoke_record[53]=a->platform.settings.mode;marvel_smoke_record[54]=a->data.settings_ready;marvel_smoke_record[55]=a->data.players_constructed;marvel_smoke_record[56]=!!a->data.current_stage;
 marvel_smoke_record[57]=(uint32_t)a->boot.manager.current;marvel_smoke_record[58]=a->boot.manager.request_pending;marvel_smoke_record[59]=a->app.failed;
 marvel_smoke_record[60]=a->process.failed;marvel_smoke_record[61]=a->initial.failed;marvel_smoke_record[62]=a->input.failed;marvel_smoke_record[63]=a->debug_epic.failed;
 marvel_smoke_record[64]=a->messages.failed;marvel_smoke_record[65]=a->tails.failed;marvel_smoke_record[66]=a->early.failed;marvel_smoke_record[67]=a->network.failed;
 marvel_smoke_record[68]=a->disc.failed;marvel_smoke_record[69]=a->provider.failed;marvel_smoke_record[70]=a->platform.prepared;marvel_smoke_record[71]=a->platform.failed;
 marvel_smoke_record[72]=a->core.prepared;marvel_smoke_record[73]=(uint32_t)a->messages.context_tail_visits;marvel_smoke_record[74]=(uint32_t)a->messages.gameinfo_tail_visits;
 marvel_smoke_record[75]=(uint32_t)a->messages.achievement_tail_visits;marvel_smoke_record[76]=a->process.initial_filter_applied;marvel_smoke_record[77]=a->early.loc_ctor;
 marvel_smoke_record[78]=a->initial.rows[0].request_load;marvel_smoke_record[79]=a->initial.rows[1].request_load;marvel_smoke_record[80]=a->debug_epic.epic_attempted;marvel_smoke_record[81]=a->debug_epic.epic_initialized;
 marvel_smoke_record[82]=a->initial.initialized;marvel_smoke_record[83]=a->messages.constructed;marvel_smoke_record[84]=(uint32_t)a->tails.context_identity;marvel_smoke_record[85]=a->early.ugc_imported;
 marvel_smoke_record[86]=a->platform.no_startup_args;marvel_smoke_record[87]=a->data.failed;marvel_smoke_record[88]=g->failed;marvel_smoke_record[89]=a->app.prepared;
 marvel_smoke_record[90]=a->input.input_constructed;marvel_smoke_record[91]=a->input.action_constructed;marvel_smoke_record[92]=a->input.loaded;marvel_smoke_record[93]=a->input.initialized;marvel_smoke_record[94]=a->input.reset;
 marvel_smoke_record[95]=ok;
 marvel_smoke_record[96]=a->app.constructor_complete;marvel_smoke_record[97]=a->render.prepared;marvel_smoke_record[98]=a->render.renderer.prefix_ready;marvel_smoke_record[99]=a->render.renderer.tail_ready;
 marvel_smoke_record[100]=(uint32_t)a->globals.receipt[MARVEL_GLOBAL_ENGINE_INITIALIZE];marvel_smoke_record[101]=(uint32_t)a->globals.receipt[MARVEL_GLOBAL_RENDERER_INIT];
 marvel_smoke_record[102]=(uint32_t)a->globals.buttons;marvel_smoke_record[103]=(uint32_t)a->render.renderer.priority_count;
 for(unsigned i=0;i<5;i++)marvel_smoke_record[104+i]=(uint32_t)a->render.renderer.effect[i];
 marvel_smoke_record[109]=(uint32_t)a->render.renderer.sampler_alpha;marvel_smoke_record[110]=a->render.renderer.device_width;marvel_smoke_record[111]=a->render.renderer.device_height;
 marvel_smoke_record[112]=a->render.renderer.viewport_width;marvel_smoke_record[113]=a->render.renderer.viewport_height;marvel_smoke_record[114]=a->render.renderer.render_target_usage;
 marvel_smoke_record[115]=a->render.failed;marvel_smoke_record[116]=a->render.renderer.failed;marvel_smoke_record[117]=a->render.effects.failed;marvel_smoke_record[118]=a->frontend.failed;
 marvel_smoke_record[119]=a->frontend.buttons_ready;marvel_smoke_record[120]=(uint32_t)a->boot.global.visits;marvel_smoke_record[121]=a->boot.global.start_returned;marvel_smoke_record[122]=a->boot.global.initial_request_reached;
 marvel_smoke_record[123]=a->globals.current;marvel_smoke_record[124]=a->globals.step_live;marvel_smoke_record[125]=a->boot.global.failed;marvel_smoke_record[126]=a->globals.failed;
 marvel_smoke_record[127]=a->render.renderer.original_context_targets;marvel_smoke_record[128]=a->app.boot_prepared;marvel_smoke_record[129]=(uint32_t)a->boot.manager.current;
 marvel_smoke_record[130]=(uint32_t)a->frontend.controllers.live_count;marvel_smoke_record[131]=(uint32_t)a->frontend.controllers.visit_count;
 marvel_smoke_record[132]=(uint32_t)a->globals.receipt[MARVEL_GLOBAL_STATS_ADD];marvel_smoke_record[133]=(uint32_t)a->globals.receipt[MARVEL_GLOBAL_STATS_INIT];
 marvel_smoke_record[134]=a->local.stat_count;marvel_smoke_record[135]=a->local.stats_initialized;marvel_smoke_record[136]=a->provider.engine_initialize.callback_type;
 marvel_smoke_record[137]=a->provider.engine_initialize.callback_count;marvel_smoke_record[138]=a->provider.engine_initialize.device_disposing_registered;
 marvel_smoke_record[139]=a->provider.engine_initialize.load_content_reached;marvel_smoke_record[140]=a->globals.initialize_renderer_prefix_complete;
 marvel_smoke_record[141]=marvel_native_boot_texture_live(&a->render.textures,MARVEL_BOOT_PIXEL);marvel_smoke_record[142]=marvel_native_boot_texture_live(&a->render.textures,MARVEL_BOOT_CIRCLE);
 marvel_smoke_record[143]=a->local.failed;marvel_smoke_record[144]=a->provider.engine_initialize.failed;marvel_smoke_record[145]=a->provider.renderer_prefix_bound;
 marvel_smoke_record[146]=a->provider.context_prefix_bound;marvel_smoke_record[147]=g->initialize_context_prefix_complete;
 marvel_smoke_record[148]=a->audio_root.prepared;marvel_smoke_record[149]=a->audio_root.class_assigned;marvel_smoke_record[150]=(uint32_t)g->context_audio_class;
 marvel_smoke_record[151]=(uint32_t)g->context_targets;marvel_smoke_record[152]=(uint32_t)g->context_tail;marvel_smoke_record[153]=a->overlay_root.prepared;marvel_smoke_record[154]=a->overlay_root.failed;
 marvel_smoke_record[155]=a->overlays.prepared;marvel_smoke_record[156]=a->overlays.failed;marvel_smoke_record[157]=a->overlays.context_initialized;marvel_smoke_record[158]=a->overlays.dlc_initialized;
 marvel_smoke_record[159]=(uint32_t)a->messages.link_count;marvel_smoke_record[160]=a->singletons.prepared;marvel_smoke_record[161]=a->singletons.failed;marvel_smoke_record[162]=(uint32_t)a->singletons.player;marvel_smoke_record[163]=(uint32_t)a->singletons.character;
 marvel_smoke_record[164]=a->player_saves.initializing;marvel_smoke_record[165]=a->player_saves.constructing;marvel_smoke_record[166]=a->player_saves.registered;marvel_smoke_record[167]=a->player_saves.failed;marvel_smoke_record[168]=a->data.character_count;marvel_smoke_record[169]=a->data.characters_loaded;
 marvel_smoke_record[170]=a->data.players.count;marvel_smoke_record[171]=a->data.players_constructed;marvel_smoke_record[172]=a->data.players_ready;marvel_smoke_record[173]=a->data.save.save.accepted_eula;
 for(unsigned i=0;i<4;++i){marvel_smoke_record[174+i*4]=a->overlay_root.row[i].phase;marvel_smoke_record[175+i*4]=a->overlay_root.row[i].controls.failed;marvel_smoke_record[176+i*4]=a->overlay_root.row[i].tree?a->overlay_root.row[i].tree->source_constructed:0;marvel_smoke_record[177+i*4]=a->overlay_root.row[i].tree?a->overlay_root.row[i].tree->source_initialized:0;}
 marvel_smoke_record[190]=a->dash.initialized;marvel_smoke_record[191]=a->dash.reset;marvel_smoke_record[192]=a->dash.count;marvel_smoke_record[193]=a->render.derived;marvel_smoke_record[194]=a->render.menu_shared;
 marvel_smoke_record[195]=a->composition_root.source_filter_visits;marvel_smoke_record[196]=a->disc.failed;marvel_smoke_record[197]=a->disc.early_kind;marvel_smoke_record[198]=a->disc.early_control?a->disc.early_control->ordinal+1:0;marvel_smoke_record[199]=a->audio_app.failed;
 marvel_smoke_record[200]=a->overlay_root.dash_tree.typed.count;marvel_smoke_record[201]=a->overlay_root.dash_tree.typed.field_count;
 marvel_smoke_record[202]=a->overlay_root.dash_tree.typed.source.size;marvel_smoke_record[203]=a->overlay_root.row[3].source.size;marvel_smoke_record[204]=a->overlay_root.row[3].prepared;
 marvel_smoke_record[205]=a->overlay_root.dash_tree.context;marvel_smoke_record[206]=a->overlay_root.row[3].content;marvel_smoke_record[207]=a->overlay_root.row[3].menu.prepared;
 marvel_smoke_record[208]=a->overlay_root.row[3].menu.prefix;marvel_smoke_record[209]=a->overlay_root.row[3].presenter.failed;marvel_smoke_record[210]=a->overlay_root.row[3].binding.failed;
 marvel_smoke_record[211]=a->overlay_root.row[3].menu.failed;marvel_smoke_record[212]=a->dash.failed;marvel_smoke_record[213]=a->dash.prepared;marvel_smoke_record[214]=a->overlay_root.row[3].active_control?a->overlay_root.row[3].active_control->ordinal+1:0;
 marvel_smoke_record[215]=a->overlay_root.row[3].presenter.presenter.source_controls_constructed;marvel_smoke_record[216]=a->overlay_root.row[3].presenter.presenter.source_controls_initialized;
 marvel_smoke_record[217]=a->disc.early_menu[3].source.size;marvel_smoke_record[218]=a->overlays.loading_state;marvel_smoke_record[219]=a->process.source_context_state.loading_state;
 marvel_smoke_record[220]=a->overlay_root.row[3].presenter.reset_ordinal;marvel_smoke_record[221]=a->overlay_root.row[3].presenter.reset_trace;
 marvel_smoke_record[222]=a->overlay_root.row[3].presenter.presenter.source_invalid_start_ids;marvel_smoke_record[223]=a->overlay_root.row[2].presenter.reset_ordinal;
 marvel_smoke_record[224]=a->overlay_root.row[2].presenter.reset_trace;marvel_smoke_record[225]=a->boot.manager.loading_state;
 marvel_smoke_record[226]=a->overlay_root.row[3].menu.state;marvel_smoke_record[227]=a->dash.state;
 marvel_smoke_record[228]=a->provider.start_prefix_bound;marvel_smoke_record[229]=g->start_prefix_complete;marvel_smoke_record[230]=a->boot.global.start_prefix_complete;
 marvel_smoke_record[231]=a->startinit.prepared;marvel_smoke_record[232]=a->startinit.failed;marvel_smoke_record[233]=a->frontend.loc_ready;marvel_smoke_record[234]=a->frontend.fonts_ready;
 marvel_smoke_record[235]=a->messages.language0;marvel_smoke_record[236]=a->startinit.loc_serial;marvel_smoke_record[237]=a->animation.initialized;marvel_smoke_record[238]=a->startinit.animation_id;
 marvel_smoke_record[239]=a->debug.prepared;marvel_smoke_record[240]=a->debug.failed;marvel_smoke_record[241]=a->debug.count;marvel_smoke_record[242]=a->debug.stats_initialized;
 marvel_smoke_record[243]=a->platform.platform_initialized;marvel_smoke_record[244]=a->controllers.input_retry;marvel_smoke_record[245]=a->controllers.modifiers;marvel_smoke_record[246]=a->provider.cursor_ready;
 marvel_smoke_record[247]=a->frontend.fonts.manager.prepared_count;marvel_smoke_record[248]=a->workers.prepared;marvel_smoke_record[249]=a->boot.global.initializing;
 for(unsigned i=MARVEL_GLOBAL_LEADERBOARDS;i<=MARVEL_GLOBAL_FONTS&&250+i-MARVEL_GLOBAL_LEADERBOARDS<268;++i)marvel_smoke_record[250+i-MARVEL_GLOBAL_LEADERBOARDS]=(uint32_t)g->receipt[i];
 marvel_smoke_record[268]=a->frontend.loc.loaded;marvel_smoke_record[269]=(uint32_t)a->frontend.loc.selected;marvel_smoke_record[270]=a->frontend.loc.selecting;marvel_smoke_record[271]=a->frontend.loc.notifying;marvel_smoke_record[272]=a->frontend.loc.initialized;marvel_smoke_record[273]=a->frontend.loc.selection_serial;marvel_smoke_record[274]=a->messages.failed;marvel_smoke_record[275]=a->tails.failed;
 marvel_smoke_record[276]=a->messages.sends;marvel_smoke_record[277]=a->messages.deliveries;marvel_smoke_record[278]=a->messages.saving_hud_language_visits;
 marvel_smoke_record[279]=a->tails.context_calls;marvel_smoke_record[280]=a->tails.multidash_calls;marvel_smoke_record[281]=a->overlay_root.row[3].menu.language_controls;marvel_smoke_record[282]=a->overlay_root.row[3].menu.language_notices;marvel_smoke_record[283]=a->overlay_root.row[3].menu.failed;


}
int main(void){
 marvel_smoke_record[0]=REC_MARV;marvel_smoke_record[1]=REC_BOOT;marvel_smoke_record[2]=0x53495031; /* SIP1 actual source StartInit Fonts prefix, before PreloadStart */
 NativeApp*a=calloc(1,sizeof *a);actual=a;
 bool ok=false;
 if(a&&nxIsDriveMounted('D')&&tmnxOriginalStorageStart()){a->retained=true;a->generation=++a->serial;a->storage=++a->serial;ok=construct(a);if(ok)ok=initialize_renderer(a);if(ok)ok=prepare_context_storage(a);if(ok)ok=startinit_fonts(a);}
 receipt(a,ok);marvel_smoke_record[1]=ok?REC_LOAD:REC_FAIL;
 for(;;)Sleep(1000);
 return 0;
}

/* Host predicate fixture only: external loader/registry proofs are
 * fixture callbacks; no guest/source lifecycle or real player claim. */
#include "marvel_product_native_main_services.h"
#include <assert.h>
#include <stdio.h>
static SDL_threadID tid=19;
SDL_threadID SDL_ThreadID(void){return tid;}
static MarvelStage01NativeBootRuntime boot;
static MarvelProductNativeBootRouter router;
static MarvelStage01NativeBootRegistry registry;
static MarvelProductMainBootOwner main_owner;
static MarvelProductNativeMainServices services;
static MarvelProductNativeOverlayBoot overlay;
static MarvelProductProcessCtor process;
static MarvelOriginalProductAudioAppRoot audio;
static MarvelProductSourceReflectionCache reflection;
static MarvelStage01ProductApplicationOwner app;
static MarvelProductGlobalServices globals;
static MarvelProductSourceSingletons singleton;
static uint64_t serial=123;
static bool tls_ok=true,registry_ok=true,epoch_ok=true;
bool marvel_stage01_native_boot_load_on_worker(void*u,uint64_t id,const MarvelBootContextRequest*q){
 return tls_ok&&u==&boot.worker&&id==router.current_worker&&q==&boot.worker.request&&q->target==MARVEL_BOOT_MAIN;
}
bool marvel_stage01_native_boot_registry_owns_registered(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t ticket){
 return registry_ok&&u==&registry&&registry.current==registry.records&&registry.current->registered&&k==MARVEL_BOOT_MAIN&&
   registry.current->kind==k&&registry.current->id==id&&registry.current->ticket==ticket;
}
bool marvel_product_global_services_identity_begin(MarvelProductGlobalServices*g){(void)g;assert(!"Unexpected new singleton allocation");return false;}
bool marvel_product_global_services_identity_end(MarvelProductGlobalServices*g){(void)g;assert(!"Unexpected allocation");return false;}
static bool epoch(void*u,uint64_t gen){return u==&services&&epoch_ok&&gen==77;}
static bool getter(void*u){return u==&services&&marvel_product_native_main_services_owns_reset_gameinfo_getter(&services);}
static const MarvelProductSourceSingletonOps ops={.ctx=&services,.owns_actual_application=epoch,.owns_game_info_getter=getter};
static void check_denied(void){unsigned out=999;assert(!getter(&services));assert(!marvel_product_source_game_info_main_save_state(&singleton,&out)&&out==999);}
int main(void){
 globals.prepared=true;globals.generation=77;globals.serial=&serial;globals.source_singletons=&singleton;
 singleton=(MarvelProductSourceSingletons){.ops=&ops,.globals=&globals,.generation=77,.serial=&serial,.game_info=42,.game_info_initialized=true,.prepared=true,.main_menu_save_state=255};
 overlay.prepared=true;overlay.process=&process;overlay.globals=&globals;process.boot=&boot;
 app.boot=&boot;
 router=(MarvelProductNativeBootRouter){.app=&app,.main=&main_owner,.audio=&audio,.prepared=true,.worker_entered=true,.worker_suspended=true,.worker_thread=tid,.current_worker=90};
 boot.worker.request.target=MARVEL_BOOT_MAIN;
 registry.current=registry.records;
 registry.records[0]=(MarvelStage01NativeBootContextInfo){.actual_source_object=&main_owner,.kind=MARVEL_BOOT_MAIN,.id=91,.ticket=92,.registered=true};
 main_owner.registry=&registry;main_owner.context=91;main_owner.ticket=92;
 main_owner.menu.initialized=true;main_owner.menu.reset_visits=1;main_owner.main.initialized=true;main_owner.main.ops=&services.state.ops;
 services=(MarvelProductNativeMainServices){.overlays=&overlay,.router=&router,.main=&main_owner,.audio=&audio,.reflection=&reflection,.prepared=true};
 services.state.boot=&main_owner;
 check_denied();services.state.save_state_read_live=true;
 unsigned out=0;assert(getter(&services));assert(marvel_product_source_game_info_main_save_state(&singleton,&out)&&out==255);
 /* No guessed state: exact same getter returns actual different retained state. */
 singleton.main_menu_save_state=4;assert(marvel_product_source_game_info_main_save_state(&singleton,&out)&&out==4);singleton.main_menu_save_state=255;
#define DENY(set,restore) do{set;check_denied();restore;assert(getter(&services));}while(0)
 DENY(tid=20,tid=19);DENY(tls_ok=false,tls_ok=true);DENY(registry_ok=false,registry_ok=true);
 DENY(router.worker_suspended=false,router.worker_suspended=true);DENY(router.worker_entered=false,router.worker_entered=true);
 DENY(boot.worker.request.target=MARVEL_BOOT_VIDEO,boot.worker.request.target=MARVEL_BOOT_MAIN);
 DENY(registry.current->actual_source_object=&singleton,registry.current->actual_source_object=&main_owner);
 DENY(main_owner.ticket=93,main_owner.ticket=92);
 DENY(main_owner.menu.initialized=false,main_owner.menu.initialized=true);DENY(main_owner.menu.reset_visits=0,main_owner.menu.reset_visits=1);
 DENY(main_owner.main.initialized=false,main_owner.main.initialized=true);DENY(main_owner.main.reset=true,main_owner.main.reset=false);
 DENY(main_owner.entered=true,main_owner.entered=false);DENY(main_owner.main.ops=NULL,main_owner.main.ops=&services.state.ops);
 DENY(singleton.game_info=0,singleton.game_info=42);DENY(singleton.game_info_initialized=false,singleton.game_info_initialized=true);
 DENY(epoch_ok=false,epoch_ok=true);DENY(services.state.save_state_read_live=false,services.state.save_state_read_live=true);
 services.state.save_state_read_live=false;check_denied();assert(serial==123&&singleton.game_info==42);
 puts("actual source getter fixture: 2 retained-state reads, 20 negative reached-scope/ownership checks, no allocation");return 0;
}

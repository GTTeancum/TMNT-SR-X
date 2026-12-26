/* Host-only source guard fixture using in-memory raw samples.
 * NOT a native input injection, player creation, persistence or EULA. */
#include "marvel_product_native_title_input.h"
#include "marvel_stage01_native_title_join.h"
#include <assert.h>
#include <stdio.h>
static MarvelProductNativeTitleInput title;
static MarvelProductNativeTitleInputOps title_ops;
static MarvelProductNativeMainServices services;
static MarvelProductNativeOverlayBoot overlay;
static MarvelProductNativeBootRouter router;
static MarvelProductNativeOuterFrame outer;
static MarvelProductMainBootOwner main_owner;
static MarvelFrontendFlow flow;
static MarvelProductGlobalServices globals;
static MarvelStage01ProductGlobalData data;
static MarvelNativeInitialPlayer starter;
static MarvelProductNativeCoreServices core;
static MarvelProductOriginalTypeRegistry types;
static MarvelStage01NativeBootRegistry registry;
static TmnxOriginalPadSample pads[4];
static bool fixed_ok=true,registry_ok=true,raw_ok=true;
bool tmnxOriginalPadRead(unsigned s,TmnxOriginalPadSample*out){
 if(!raw_ok||s>=4||!out)return false;*out=pads[s];return true;
}
bool marvel_product_native_outer_owns_fixed(void*u,uint64_t v,float dt){
 return fixed_ok&&u==&outer&&v==11&&dt==outer.fixed_dt;
}
bool marvel_stage01_native_boot_registry_owns_registered(void*u,MarvelSourceBootKind k,uint64_t id,uint64_t ticket){
 return registry_ok&&u==&registry&&k==MARVEL_BOOT_MAIN&&id==77&&ticket==78;
}
static bool owns(uint64_t token){return marvel_product_native_title_input_owns_join(&title,token,0,90,91);}
int main(void){
 globals.constructed=true;globals.data=&data;
 starter.prepared=true;starter.core=&core;core.globals=&globals;
 types.prepared=true;types.globals=&globals;
 outer.fixed_dt=1.f/60.f;router.prepared=true;router.main=&main_owner;router.outer=&outer;
 overlay.prepared=true;overlay.globals=&globals;
 services.prepared=true;services.overlays=&overlay;services.router=&router;services.main=&main_owner;services.last_tick=11;services.raw_scan=30;
 main_owner.context=77;main_owner.ticket=78;main_owner.entered=true;main_owner.registry=&registry;main_owner.flow=&flow;
 registry.current=registry.records;registry.records[0].actual_source_object=&main_owner;
 flow.players=&data.players;flow.main_state=MARVEL_MAIN_TITLE;flow.current.actual_context=77;flow.visit=11;
 title.prepared=true;title.source=&title_ops;title.main=&services;title.starter=&starter;title.types=&types;title.context=77;title.visit=11;
 title.join_token=900;title.join_prepared=true;title.joining=true;
 title.controller.id=90;data.save.save.id=91;data.players.last_join=800;data.input.controller=&title.controller;data.input.gameplay=&title.gameplay;
 for(unsigned i=0;i<4;i++)pads[i].scan_epoch=30;
 pads[1].attached=pads[1].previous_attached=true;pads[1].attachment_generation=40;pads[1].current.buttons=1;
 assert(marvel_source_title_press_from_scan(pads,11,&title.press)&&title.press.pressed);
 assert(title.press.native_seat==1&&title.press.input_type==1&&title.press.attachment_generation==40);
 assert(owns(900));assert(!owns(11));assert(!owns(800)); /* fixed visit vs distinct global join identity */
#define DENY(set,restore) do{set;assert(!owns(900));restore;assert(owns(900));}while(0)
 DENY(fixed_ok=false,fixed_ok=true);DENY(registry_ok=false,registry_ok=true);DENY(raw_ok=false,raw_ok=true);
 DENY(flow.main_state=MARVEL_MAIN_WAIT_SAVE,flow.main_state=MARVEL_MAIN_TITLE);
 DENY(main_owner.menu.disable_input=true,main_owner.menu.disable_input=false);
 DENY(flow.visit=12,flow.visit=11);DENY(services.last_tick=12,services.last_tick=11);
 DENY(services.raw_scan=31,services.raw_scan=30);
 DENY(pads[1].attachment_generation=41,pads[1].attachment_generation=40);
 DENY(pads[1].previous.buttons=1,pads[1].previous.buttons=0); /* held */
 DENY(pads[1].current.buttons=1u<<11,pads[1].current.buttons=1); /* dpad */
 DENY(pads[1].attached=false,pads[1].attached=true);DENY(pads[2].scan_epoch=31,pads[2].scan_epoch=30);
 DENY(data.players.count=1,data.players.count=0);DENY(data.save.save.used=true,data.save.save.used=false);
 DENY(title.joining=false,title.joining=true);DENY(title.join_prepared=false,title.join_prepared=true);
 DENY(data.input.controller=NULL,data.input.controller=&title.controller);
 DENY(data.input.gameplay=NULL,data.input.gameplay=&title.gameplay);
 assert(!data.save.save.accepted_eula);
 puts("HOST actual source join guard: accepted fixture current edge and distinct global occurrence token; 21 rejected raw/ownership/scope/domain mutations; no native input or legal acceptance");
 return 0;
}

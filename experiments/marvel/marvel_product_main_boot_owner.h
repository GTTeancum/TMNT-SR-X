#ifndef MARVEL_PRODUCT_MAIN_BOOT_OWNER_H
#define MARVEL_PRODUCT_MAIN_BOOT_OWNER_H
#include "marvel_product_menu_context.h"
#include "marvel_product_main_menu_init.h"
#include "marvel_stage01_source_frontend_flow.h"
#include "marvel_stage01_native_boot_registry.h"
/* Same actual registered original MainMenu ContextInfo/typed tree before
 * and after boot fade handoff. No readonly visual-profile adoption and
 * no fabricated Title press. */
struct MarvelProductMainBootOwner;
typedef struct MarvelProductMainBootOps {
 void *ctx;
 bool (*owns_actual_allocate)(void*,const struct MarvelProductMainBootOwner*);
 bool (*read_actual_menu)(void*,uint64_t,const char*,uint64_t*,MarvelCookedBytes*);
 bool (*owns_actual_menu)(void*,uint64_t,uint64_t,const MarvelFrontendMenu*);
 const MarvelNativeMenuArtOps *(*art)(void*,struct MarvelProductMainBootOwner*);
 bool (*bind_actual_presenter)(void*,struct MarvelProductMainBootOwner*); /* same typed native control/lease owner */
 bool (*owns_actual_presenter)(void*,const struct MarvelProductMainBootOwner*);
 bool (*actual_fsm_pre_tick)(void*,struct MarvelProductMainBootOwner*,float);
 bool (*actual_menu_tick_tail)(void*,struct MarvelProductMainBootOwner*,uint64_t,float);
 bool (*source_main_tick_tail)(void*,struct MarvelProductMainBootOwner*); /* exact source description BGs after base Tick */
 bool (*draw_actual_main)(void*,const struct MarvelProductMainBootOwner*);
 bool (*owns_actual_draw)(void*,const struct MarvelProductMainBootOwner*);
} MarvelProductMainBootOps;
typedef struct MarvelProductMainBootOwner {
 const MarvelProductMainBootOps *ops;
 const MarvelProductMenuContextOps *context_ops;
 const MarvelProductMainMenuInitOps *main_ops;
 MarvelProductGlobalServices *globals;
 MarvelStage01NativeBootRegistry *registry;
 MarvelFrontendFlow *flow;
 MarvelFrontendMenu typed;
 MarvelNativeMenuTree tree;
 MarvelFrontendNode *nodes;
 MarvelFrontendField *fields;
 MarvelProductMenuContext menu;
 MarvelProductMainMenuInit main;
 uint64_t context,ticket,content,last_visit;
 bool prepared,allocated,entered,failed,faded;
} MarvelProductMainBootOwner;
bool marvel_product_main_boot_prepare(MarvelProductMainBootOwner*,const MarvelProductMainBootOps*,const MarvelProductMenuContextOps*,const MarvelProductMainMenuInitOps*,MarvelProductGlobalServices*,MarvelFrontendFlow*);
bool marvel_product_main_boot_allocate(void*,const void**);
bool marvel_product_main_boot_enter(void*,uint64_t,uint64_t,MarvelCookedBytes,const void*,MarvelStage01NativeBootRegistry*);
bool marvel_product_main_boot_ready(void*,uint64_t,const void*);
bool marvel_product_main_boot_fade(void*,uint64_t,const void*);
bool marvel_product_main_boot_tick(void*,uint64_t,uint64_t,float,const void*);
bool marvel_product_main_boot_draw(void*,uint64_t,const void*);
bool marvel_product_main_boot_source_current(void*,uint64_t,const MarvelNativeMenuTree*);
#endif

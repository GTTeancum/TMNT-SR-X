#ifndef MARVEL_PRODUCT_DEBUG_OWNER_H
#define MARVEL_PRODUCT_DEBUG_OWNER_H
#include "marvel_stage01_source_global_boot_order.h"
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
typedef struct MarvelOriginalCheatSpec {
 unsigned id; const char *internal_name;
 unsigned option_kind,option_count; const char *options[16];
 unsigned key_count; int32_t keys[8]; bool network_send;
} MarvelOriginalCheatSpec;
typedef struct MarvelProductDebugSelection {
 uint64_t menu,selection,heading_font,main_font;
 float x,y,offset_x,offset_y;
 int32_t max_shown;
 bool initialized,visible;
} MarvelProductDebugSelection;
typedef struct MarvelProductDebugOwnerOps {
 void *ctx;
 bool (*owns_actual_step)(void*,MarvelSourceGlobalBootStep);
 bool (*read_actual_resolution)(void*,int32_t*,int32_t*);
 bool (*read_actual_debug_font)(void*,uint64_t*);
 bool (*read_actual_language)(void*,size_t,const char**,size_t*);
 bool (*construct_actual_menu)(void*,MarvelSourceGlobalBootStep,uint64_t*,uint64_t*);
 bool (*set_actual_font)(void*,uint64_t,uint64_t,uint64_t);
 /* Source AddCheat append/constructor, actual Helpers.SplitCamelCase and
  * shortcut display, and actual SelectionMenuControl.RefreshPositioning. */
 bool (*add_actual_cheat)(void*,uint64_t,const MarvelOriginalCheatSpec*,uint64_t*);
 bool (*owns_actual_cheat)(void*,uint64_t,uint64_t,const MarvelOriginalCheatSpec*,int32_t*);
 bool (*init_actual_selection)(void*,const MarvelProductDebugSelection*);
 bool (*owns_actual_selection)(void*,const MarvelProductDebugSelection*,bool*);
 bool (*owns_actual_timer)(void*,uint64_t,uint64_t);
} MarvelProductDebugOwnerOps;
typedef struct MarvelProductDebugOwner {
 const MarvelProductDebugOwnerOps *ops;
 MarvelProductDebugSelection menus[4];
 MarvelOriginalCheatSpec cheats[62];
 uint64_t items[62],timer_start,timer_frequency;
 size_t count;
 bool prepared,failed,stats_initialized;
} MarvelProductDebugOwner;
bool marvel_product_debug_prepare(MarvelProductDebugOwner*,const MarvelProductDebugOwnerOps*);
bool marvel_product_debug_visit(MarvelProductDebugOwner*,MarvelSourceGlobalBootStep);
bool marvel_product_debug_owns_step(const MarvelProductDebugOwner*,MarvelSourceGlobalBootStep,uint64_t*);
bool marvel_product_debug_owns(const MarvelProductDebugOwner*);
bool marvel_product_debug_value(const MarvelProductDebugOwner*,unsigned,int32_t*);
bool marvel_product_debug_active(const MarvelProductDebugOwner*,unsigned,bool*);
bool marvel_product_debug_closed(const MarvelProductDebugOwner*,unsigned);
#endif

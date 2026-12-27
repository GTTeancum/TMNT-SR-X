#ifndef MARVEL_ORIGINAL_MAIN_GAMEMENU_H
#define MARVEL_ORIGINAL_MAIN_GAMEMENU_H
#include "marvel_original_binary_readers.h"
#include "marvel_product_main_boot_owner.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
typedef struct MarvelOriginalMainGameMenu MarvelOriginalMainGameMenu;
typedef enum MarvelMainMenuReadKind {
 MMRC_CONTROL_BEGIN=1,MMRC_VALUE_BEGIN,MMRC_VALUE_END,MMRC_CONTROL_END,MMRC_CHILD_ADD,MMRC_ROOT_ADD
} MarvelMainMenuReadKind;
typedef struct MarvelMainMenuReadEvent {
 MarvelMainMenuReadKind kind;
 size_t node,field,parent; /* SIZE_MAX field is actual base RenderPriorityID */
 unsigned nested;
 MarvelCookedBytes tag; /* exact borrowed wire tag, zero for Add */
 size_t mate; /* matching Begin/End, SIZE_MAX for Add */
} MarvelMainMenuReadEvent;
enum {MARVEL_MAIN_GAMEMENU_EVENT_CAP=1024};
typedef struct MarvelMainMenuReadPlan {
 const MarvelFrontendMenu *typed;
 MarvelMainMenuReadEvent events[MARVEL_MAIN_GAMEMENU_EVENT_CAP];
 size_t count,roots;
} MarvelMainMenuReadPlan;
bool marvel_main_gamemenu_build_read_plan(MarvelMainMenuReadPlan*,const MarvelFrontendMenu*);
typedef enum MarvelMainGameMenuPhase {
 MMG_IDLE=0,MMG_ROUTE,MMG_CACHE_CTOR,MMG_DLC,MMG_FILE,MMG_BINARY_SCOPE,MMG_MENU_CTOR,MMG_READ,MMG_END,MMG_RETURN,MMG_FAILED
} MarvelMainGameMenuPhase;
typedef struct MarvelOriginalMainGameMenuOps {
 void *ctx;
 /* Independent actual complete relevant typed history of same global
    and local/source-selected managers. Empty local cache shape cannot
    substitute for actual preceding Main loader resource history. */
 bool(*owns_cache_history)(void*,const MarvelOriginalMainGameMenu*,MarvelProductContentContext,const MarvelSourceObjectCache*);
 /* Actual #9777 source AssetPack/no replacement, Debug route/notice,
    DLC existing miss and original #9795 binary file existence visits.
    Must use the actual process source manifest/notice backing. */
 bool(*owns_no_replacement)(void*,const MarvelOriginalMainGameMenu*);
 bool(*notice)(void*,const MarvelOriginalMainGameMenu*,bool);
 bool(*dlc_miss)(void*,const MarvelOriginalMainGameMenu*);
 bool(*binary_exists)(void*,const MarvelOriginalMainGameMenu*);
 /* Authentic actual per-class physical source read, not a preparse
    event list or native ObjectKind. Original reader Enter/End and
    actual child List.Add qualify same current source object + row. */
 bool(*owns_reached_event)(void*,const MarvelOriginalMainGameMenu*,const MarvelMainMenuReadEvent*,const void*,const MarvelOriginalBinaryReader*);
 bool(*owns_completed_menu)(void*,const MarvelOriginalMainGameMenu*,const MarvelNativeMenuTree*);
 /* Actual source original ordered physical constructor/Read/EndRead
    (children before parent derived setters), not legacy preorder tree. */
 bool(*read_ordered_physical)(void*,MarvelOriginalMainGameMenu*,const MarvelNativeMenuArtOps*);
} MarvelOriginalMainGameMenuOps;
typedef struct MarvelOriginalEarlyGameMenuScope {
 void *ctx;
 /* Actual process #9777/#10502 source scope already owns the global
    Monitor and exact unpublished GameMenu cache item; this reader
    borrows that scope, never creates another item or unlocks it. */
 bool(*owns_actual_read)(void*,const MarvelOriginalMainGameMenu*,MarvelProductEarlyMenuKind,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t);
} MarvelOriginalEarlyGameMenuScope;
struct MarvelOriginalMainGameMenu {
 const MarvelOriginalMainGameMenuOps*ops;
 const MarvelOriginalEarlyGameMenuScope*early_scope;
 MarvelProductEarlyMenuKind early_kind;
 const MarvelFrontendMenu *early_typed;
 uint64_t early_content;

 MarvelProductFrontendDiscProvider*disc;
 MarvelOriginalBinaryReaders*binary;
 MarvelProductMainBootOwner*main;
 MarvelProductContextSnapshot current;
 MarvelProductContentContext consumer,manager;
 MarvelSourceObjectCache*cache;
 MarvelSourceObjectCacheItem*item,*prior_parent;
 SDL_mutex*monitor;SDL_threadID thread;
 uint64_t generation,names,menu_identity,list_identity;
 size_t prior_stack,prior_loaded;
 MarvelCookedBytes source;
 const MarvelOriginalBinaryReader *menu_reader;
 MarvelNativeMenuTree*menu_object; /* exact future same native object, not parsed document */
 const MarvelNativeMenuControl**object_list;
 size_t root_capacity,root_count;
 MarvelMainMenuReadPlan plan;
 const void*subjects[MARVEL_MAIN_GAMEMENU_EVENT_CAP];
 const MarvelOriginalBinaryReader *receipts[MARVEL_MAIN_GAMEMENU_EVENT_CAP];
 size_t completed;
 unsigned saved_binary,saved_menu;
 MarvelMainGameMenuPhase phase;
 bool prepared,entered,locked,constructed,typed_bound,failed;
};
bool marvel_original_main_gamemenu_prepare(MarvelOriginalMainGameMenu*,MarvelProductFrontendDiscProvider*,MarvelOriginalBinaryReaders*,const MarvelOriginalMainGameMenuOps*);
/* Actual original registered Main MenuContext ctor load reached by loader.
   First source #9777 cache-stack item retained; only true complete prior
   source manager history can admit. Does not publish GameMenu. */
bool marvel_original_main_gamemenu_bind(MarvelOriginalMainGameMenu*,MarvelProductMainBootOwner*);
/* Distinct original #20061 SavingHUD or nested Popup #13895 source
   GameMenu read, on the actual process thread and Global manager.
   No Main loader/ticket, no fictitious registered local context. */
bool marvel_original_early_gamemenu_prepare(MarvelOriginalMainGameMenu*,MarvelProductFrontendDiscProvider*,MarvelOriginalBinaryReaders*,const MarvelOriginalMainGameMenuOps*,const MarvelOriginalEarlyGameMenuScope*,MarvelProductEarlyMenuKind,MarvelNativeMenuTree*,const MarvelFrontendMenu*);
bool marvel_original_early_gamemenu_enter(MarvelOriginalMainGameMenu*,MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t content_identity);
bool marvel_original_early_gamemenu_owns_return(const MarvelOriginalMainGameMenu*,MarvelProductEarlyMenuKind,const MarvelSourceObjectCacheItem*,MarvelCookedBytes,uint64_t content_identity);
bool marvel_original_main_gamemenu_begin(MarvelOriginalMainGameMenu*,uint64_t,uint64_t);
bool marvel_original_main_gamemenu_accept_binary(MarvelOriginalMainGameMenu*,MarvelCookedBytes);
bool marvel_original_main_gamemenu_bind_typed(MarvelOriginalMainGameMenu*,const MarvelFrontendMenu*);
bool marvel_original_main_gamemenu_visit(MarvelOriginalMainGameMenu*,size_t,const void*,const MarvelOriginalBinaryReader**);
bool marvel_original_main_gamemenu_finish(MarvelOriginalMainGameMenu*);
bool marvel_original_main_gamemenu_run_ordered(MarvelOriginalMainGameMenu*,const MarvelNativeMenuArtOps*);
bool marvel_original_main_gamemenu_abort(MarvelOriginalMainGameMenu*);
bool marvel_original_main_gamemenu_owns_unpublished(const MarvelOriginalMainGameMenu*);
#endif
#endif

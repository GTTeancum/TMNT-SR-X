#ifndef MARVEL_PRODUCT_PROLOGUE_CUTSCENE_SOURCE_H
#define MARVEL_PRODUCT_PROLOGUE_CUTSCENE_SOURCE_H
#include "marvel_product_postboot_registry.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Original actual CutsceneContext TypeDef0xbe7, restricted to the distinct
 * Prologue one-entry StageList route. No Stage01 cast/animation provider,
 * no synthetic source skip, no fake Stage or user choice. */
typedef struct MarvelProductPrologueCutsceneSource MarvelProductPrologueCutsceneSource;
typedef enum MarvelPrologueCutscenePhase {
 MARVEL_PROLOGUE_CTOR=1,MARVEL_PROLOGUE_INIT,MARVEL_PROLOGUE_RESET,
 MARVEL_PROLOGUE_TICK,MARVEL_PROLOGUE_END,MARVEL_PROLOGUE_RENDER,
 MARVEL_PROLOGUE_OVER_DRAPES,MARVEL_PROLOGUE_UNINIT
} MarvelPrologueCutscenePhase;
typedef struct MarvelPrologueCutsceneStatics {
 const void *actual_owner;
 const MarvelCookedBytes *actual_list;
 size_t count,index;
 MarvelCookedBytes next_context;
 bool allow_any_button,disconnect_on_start,fade_out_music_end;
} MarvelPrologueCutsceneStatics;
typedef struct MarvelProductPrologueCutsceneOps {
 void *ctx;
 /* Exact registered native ContextInfo/current source subtype on original
  * loader or current fixed/render occurrence. All actual object lifetimes
  * and source phase authority must be independently proved by root. */
 bool(*owns_actual_phase)(void*,const MarvelProductPrologueCutsceneSource*,MarvelPrologueCutscenePhase,uint64_t,float);
 bool(*read_actual_statics)(void*,const MarvelProductPrologueCutsceneSource*,MarvelPrologueCutsceneStatics*);
 bool(*ctor_player)(void*,uint64_t*);
 bool(*ctor_hold)(void*,uint64_t*);
 bool(*ctor_dialog)(void*,uint64_t*);
 bool(*ctor_base_menu)(void*,bool,const char*,uint64_t*);
 bool(*base_init)(void*,uint64_t);
 bool(*dialog_init)(void*,uint64_t,uint64_t);
 bool(*player_network_synched)(void*,uint64_t,bool);
 bool(*player_path)(void*,uint64_t,MarvelCookedBytes);
 bool(*player_start_on_reset)(void*,uint64_t,bool);
 bool(*player_can_start_without_authority)(void*,uint64_t,bool);
 bool(*player_init)(void*,uint64_t);
 bool(*hold_init)(void*,uint64_t);
 bool(*base_reset)(void*,uint64_t);
 bool(*dialog_reset)(void*,uint64_t);
 bool(*player_reset)(void*,uint64_t);
 bool(*player_active)(void*,uint64_t,bool);
 bool(*set_index)(void*,size_t);
 bool(*hold_reset)(void*,uint64_t);
 bool(*base_tick)(void*,uint64_t,float);
 bool(*dialog_tick)(void*,uint64_t,float);
 bool(*set_disconnect_on_start)(void*,bool);
 bool(*network_disconnect)(void*,bool);
 bool(*player_tick)(void*,uint64_t,float);
 bool(*hold_tick)(void*,uint64_t,float);
 bool(*read_player_done)(void*,uint64_t,bool*);
 bool(*read_player_active)(void*,uint64_t,bool*);
 bool(*read_hold_triggered)(void*,uint64_t,bool*);
 bool(*send_original_message20)(void*,MarvelCookedBytes);
 bool(*set_allow_any_button)(void*,bool);
 bool(*read_on_switch_delegate)(void*,bool*);
 bool(*invoke_on_switch_delegate)(void*);
 bool(*read_actual_is_host)(void*,bool*);
 bool(*send_actual_end_packet14)(void*,uint64_t); /* real source context message0, reliable, recipient null */
 bool(*request_actual_next_stage)(void*,MarvelCookedBytes,float,const uint8_t[4],bool,bool);
 bool(*player_render)(void*,uint64_t);
 bool(*base_render_transparent)(void*,uint64_t);
 bool(*base_render_over_drapes)(void*,uint64_t);
 bool(*read_actual_loading)(void*,bool*);
 bool(*hold_render)(void*,uint64_t);
 bool(*base_uninit)(void*,uint64_t);
 bool(*player_uninit)(void*,uint64_t);
 bool(*owns_next_stage_type)(void*,MarvelCookedBytes); /* actual Type.GetType, not inferred */
 bool(*clear_actual_cutscene_list_and_next)(void*);
} MarvelProductPrologueCutsceneOps;
struct MarvelProductPrologueCutsceneSource {
 const MarvelProductPrologueCutsceneOps*ops;
 const MarvelProductPostbootRegistry*registry;
 const MarvelProductPostbootInfo*info;
 const void*static_owner;
 const MarvelCookedBytes*source_list;
 uint64_t player,hold,dialog,menu,last_tick;
 MarvelPrologueCutscenePhase phase;
 bool prepared,constructed,initialized,reset,end_called,uninitialized,failed;
};
bool marvel_product_prologue_cutscene_construct(MarvelProductPrologueCutsceneSource*,const MarvelProductPostbootRegistry*,const MarvelProductPostbootInfo*,const MarvelProductPrologueCutsceneOps*);
bool marvel_product_prologue_cutscene_init(MarvelProductPrologueCutsceneSource*);
bool marvel_product_prologue_cutscene_reset(MarvelProductPrologueCutsceneSource*);
bool marvel_product_prologue_cutscene_tick(MarvelProductPrologueCutsceneSource*,uint64_t,float);
bool marvel_product_prologue_cutscene_render(MarvelProductPrologueCutsceneSource*,uint64_t);
bool marvel_product_prologue_cutscene_render_over_drapes(MarvelProductPrologueCutsceneSource*,uint64_t);
bool marvel_product_prologue_cutscene_uninit(MarvelProductPrologueCutsceneSource*);
#endif
#endif

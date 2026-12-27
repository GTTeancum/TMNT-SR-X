
#ifndef MARVEL_PROLOGUE_PRIORITY_SLOTS_H
#define MARVEL_PROLOGUE_PRIORITY_SLOTS_H
#include "marvel_product_render_priority_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
#include "cooked_stage01_catalog.h"
#include "cooked_playfield_read.h"
typedef struct MarvelProloguePrioritySlots MarvelProloguePrioritySlots;
typedef enum {MPSPS_CAMERA=1,MPSPS_TEXTURE,MPSPS_TILE} MarvelProloguePrioritySlotsKind;
typedef enum {MPSPS_NONE=0,MPSPS_BASE_CTOR,MPSPS_TEXTURE_BACKGROUND,MPSPS_ACTOR_READ,MPSPS_ACTOR_RESET,MPSPS_TILE_CTOR,MPSPS_TILE_READ,MPSPS_QUERY} MarvelProloguePrioritySlotsVisit;
typedef enum {MPSPS_CTOR_PRIMARY=0,MPSPS_CTOR_OVERRIDE=1,MPSPS_READ_PRIMARY=2} MarvelProloguePrioritySlotIndex;
typedef enum {MPSPS_PROPERTY_ID=0,MPSPS_PROPERTY_EMPTY=1} MarvelProloguePriorityProperty;
typedef struct MarvelProloguePrioritySlotsOps {
 void *ctx;
 /* Physical same source GameObject2d or TileLayer and its embedded native
    priority storage. Selected actual Stage source only, never diagnostic role. */
 bool (*owns_slots)(void*,const MarvelProloguePrioritySlots*);
 /* Real reached #9330 / #17671 / #1715+#1961 / #9457 / #16601 / #16678,
    or actual #9512/13, #16646/47 from R117 current source item. */
 bool (*owns_visit)(void*,const MarvelProloguePrioritySlots*,MarvelProloguePrioritySlotsVisit,uint64_t);
 /* Exact actual allocation of each distinct RenderPriorityID object. */
 bool (*retain_ref)(void*,MarvelProloguePrioritySlots*,MarvelProloguePrioritySlotIndex,MarvelProductPriorityRef*,uint64_t*);
 bool (*owns_ref)(void*,const MarvelProloguePrioritySlots*,MarvelProloguePrioritySlotIndex,const MarvelProductPriorityRef*,uint64_t);
 /* Actual original RenderPriority/OverrideRenderPriority field assignment.
    Source backing is these same primary/override pointers, no extra object. */
 bool (*owns_store)(void*,const MarvelProloguePrioritySlots*,bool override,const MarvelProductPriorityRef*);
 /* Real source ReadString after new #1715 default ref or #16678 priority
    getter; compare actual typed original string, no reconstructed ID. */
 bool (*read_actor_id)(void*,const MarvelProloguePrioritySlots*,const MarvelStage01TypedActor*,MarvelCookedBytes*);
 bool (*read_tile_id)(void*,const MarvelProloguePrioritySlots*,const MarvelCookedTileLayer*,MarvelCookedBytes*);
 /* Exact #18610 -> #9673 -> #9158 -> #9682/#9683 for each non-null
    source ID setter. RenderPriorityID does not override literal-ret
    OnPropertyChanged; no invented event listeners. */
 bool (*owns_property_leaf)(void*,const MarvelProloguePrioritySlots*,const MarvelProductPriorityRef*,MarvelProloguePriorityProperty,unsigned);
} MarvelProloguePrioritySlotsOps;
struct MarvelProloguePrioritySlots {
 const MarvelProloguePrioritySlotsOps*ops;
 MarvelProductPrioritySource*manager;
 const void*owner;
 uint64_t incarnation,last_visit,ids[3],setters,property_visits,resets;
 MarvelProloguePrioritySlotsKind kind;
 MarvelProloguePrioritySlotsVisit phase;
 MarvelProductPriorityRefOps ref_ops;
 MarvelProductPriorityRef refs[3],*primary,*override,*current_ref;
 const MarvelProductPriorityQuery*query;
 unsigned property_step;
 bool constructed,read_done,background_set,query_live,failed;
};
bool marvel_prologue_priority_slots_actor_ctor(MarvelProloguePrioritySlots*,const MarvelProloguePrioritySlotsOps*,MarvelProductPrioritySource*,const void*,uint64_t,MarvelProloguePrioritySlotsKind,uint64_t);
bool marvel_prologue_priority_slots_texture_background(MarvelProloguePrioritySlots*,uint64_t);
bool marvel_prologue_priority_slots_actor_read(MarvelProloguePrioritySlots*,const MarvelStage01TypedActor*,uint64_t);
bool marvel_prologue_priority_slots_actor_reset(MarvelProloguePrioritySlots*,uint64_t);
bool marvel_prologue_priority_slots_tile_ctor(MarvelProloguePrioritySlots*,const MarvelProloguePrioritySlotsOps*,MarvelProductPrioritySource*,const void*,uint64_t,uint64_t);
bool marvel_prologue_priority_slots_tile_read(MarvelProloguePrioritySlots*,const MarvelCookedTileLayer*,uint64_t);
/* Root R118 actor_priority/tile_priority callbacks delegate these actual source
   field getters, synchronous within query, not a caller-selected ref. */
bool marvel_prologue_priority_slots_get_actor(MarvelProloguePrioritySlots*,const MarvelProductPriorityQuery*,bool,MarvelProductPriorityRef**);
bool marvel_prologue_priority_slots_get_tile(MarvelProloguePrioritySlots*,const MarvelProductPriorityQuery*,MarvelProductPriorityRef**);
bool marvel_prologue_priority_slots_query(MarvelProloguePrioritySlots*,const MarvelProductPriorityQueryOps*,const MarvelProductPriorityQuery*,uint64_t,float*);
#endif
#endif

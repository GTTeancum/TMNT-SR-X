#ifndef MARVEL_PRODUCT_BOOT_OCCURRENCE_ROOT_H
#define MARVEL_PRODUCT_BOOT_OCCURRENCE_ROOT_H
#include "marvel_product_boot_context_tail_owner.h"
#include "marvel_product_process_ctor.h"
/* These are direct source occurrence predicates for the actual root's
 * callback slots, not a fake catch-all native global source provider. */
typedef struct MarvelProductBootOccurrenceRoot {
    MarvelStage01ProductApplicationOwner*app;
    MarvelProductProcessCtor*process;
    MarvelProductBootContextTailOwner*tail;
    MarvelProductFrontendDiscProvider*disc;
    MarvelProductNativeOuterFrame*outer;
    MarvelProductBootWorkerOwner*workers;
    MarvelOriginalProductAudioAppRoot*audio;
    AnimMarvelMessageOps cursor_messages;
    void*actual_root;
    bool (*owns_actual_root)(void*,const MarvelStage01ProductApplicationOwner*);
    bool prepared;
} MarvelProductBootOccurrenceRoot;
bool marvel_product_boot_occurrence_root_prepare(MarvelProductBootOccurrenceRoot*,MarvelStage01ProductApplicationOwner*,
 MarvelProductProcessCtor*,MarvelProductBootContextTailOwner*,MarvelProductFrontendDiscProvider*,MarvelProductNativeOuterFrame*,
 MarvelProductBootWorkerOwner*,MarvelOriginalProductAudioAppRoot*,void*,bool(*)(void*,const MarvelStage01ProductApplicationOwner*));
bool marvel_product_boot_occurrence_debug_tick(void*,MarvelProductDebugOwner*,float);
bool marvel_product_boot_occurrence_network_channel(void*,uint64_t,unsigned);
bool marvel_product_boot_occurrence_network_packet(void*,uint64_t,uint64_t,unsigned,const void*,bool,const void*);
bool marvel_product_boot_occurrence_network_tick(void*,uint64_t,uint64_t,float);
bool marvel_product_boot_occurrence_player_getter(void*);
bool marvel_product_boot_occurrence_character_getter(void*);
bool marvel_product_boot_occurrence_gameinfo_getter(void*);
bool marvel_product_boot_occurrence_global_worker(void*,uint64_t);
bool marvel_product_boot_occurrence_global_load(void*,uint64_t,MarvelCookedBytes);
bool marvel_product_boot_occurrence_video_prepare(void*,MarvelStage01OpeningVideoProofOwner*,uint64_t);
bool marvel_product_boot_occurrence_video_owns(void*,const MarvelStage01OriginalVideoSourceLease*,uint64_t);
bool marvel_product_boot_occurrence_video_retire(void*,MarvelStage01OpeningVideoProofOwner*,uint64_t,uint64_t);
bool marvel_product_boot_occurrence_logo(void*,MarvelStage01NativeLogoContent*,uint64_t);
bool marvel_product_boot_occurrence_cursor(void*,uint64_t,MarvelCookedBytes);
const AnimMarvelMessageOps*marvel_product_boot_occurrence_cursor_messages(void*,const Animator*);
bool marvel_product_boot_occurrence_cursor_route(void*,const MarvelProductContentContext*,MarvelCookedBytes,MarvelProductFrontendLoadRoute*);
bool marvel_product_boot_occurrence_cursor_native(void*,const MarvelProductAnimatorSource*,bool paged);
bool marvel_product_boot_occurrence_cursor_existing(void*,const MarvelProductAnimatorSource*,const MarvelRetainedAnimAsset*);
/* Actual source completed renderer fence and local source ContentManager
 * retirement authority. No global shutdown or unrelated asset claim. */
bool marvel_product_boot_occurrence_completed_frame(void*,uint64_t);
bool marvel_product_boot_occurrence_context_retire(void*,const MarvelProductContentContext*,const MarvelRetainedAnimAsset*);
#endif

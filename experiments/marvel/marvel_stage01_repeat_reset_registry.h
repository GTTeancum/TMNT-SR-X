#ifndef MARVEL_STAGE01_REPEAT_RESET_REGISTRY_H
#define MARVEL_STAGE01_REPEAT_RESET_REGISTRY_H
#include "marvel_stage01_source_registry.h"
/* Original second Scene2d.Reset.ClearAll and same-scene forward SetScene
 * visits. At this call transient runtime members still exist: actual
 * GameObjectLayer.Reset will Unspawn/Uninit/remove them LATER. Preserve
 * each current source mutable ID, StartActive, InitialPosition and actual
 * physical allocation/incarnation, not author defaults or new GUIDs. */
typedef struct MarvelStage01RepeatRegistryOps {
    void*ctx;
    bool(*owns_actual_repeat_prefix)(void*,const MarvelStage01SourceRegistry*);
    bool(*clear_actual_overlay_registry)(void*,const MarvelStage01SourceRegistry*,uint64_t new_generation);
    bool(*set_actual_overlay_scene)(void*,const MarvelStage01SourceRegistry*,size_t source_order,uint64_t);
    bool(*set_actual_same_scene)(void*,MarvelStage01SourceRegistry*,const MarvelStage01SourceRegistryRow*old);
    bool(*owns_actual_set_scene)(void*,const MarvelStage01SourceRegistry*,const MarvelStage01SourceRegistryRow*current);
} MarvelStage01RepeatRegistryOps;
typedef struct MarvelStage01RepeatRegistry {
    MarvelStage01SourceRegistry*registry;
    MarvelStage01SourceRegistryRow*rows;size_t capacity,count,visits;
    const MarvelStage01RepeatRegistryOps*ops;
    uint64_t previous_generation,generation;
    bool begun,done,failed;
} MarvelStage01RepeatRegistry;
/* Source call only, true same current Scene and original second Reset
 * prefix. Real local ClassProof may exercise this isolated registry
 * transaction with genuine current source actors; no production promotion. */
bool marvel_stage01_repeat_registry_rebind(MarvelStage01RepeatRegistry*,MarvelStage01SourceRegistry*,
    MarvelStage01SourceRegistryRow*,size_t,const MarvelStage01RepeatRegistryOps*);
/* Direct same-scene source SetScene proof for actual authored rows.
 * Source registry ClearAll/append performs actual dictionary mutation;
 * exact unchanged physical native Scene owner and mutable fields survive.
 * These callbacks do not insert a second native member. */
bool marvel_stage01_repeat_registry_authored_set_same_scene(const MarvelStage01RepeatRegistry*,MarvelStage01SourceRegistry*,const MarvelStage01SourceRegistryRow*);
bool marvel_stage01_repeat_registry_authored_owns_set_scene(const MarvelStage01RepeatRegistry*,const MarvelStage01SourceRegistry*,const MarvelStage01SourceRegistryRow*);
#endif

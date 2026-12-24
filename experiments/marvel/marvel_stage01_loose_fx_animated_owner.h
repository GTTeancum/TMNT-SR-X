#ifndef MARVEL_STAGE01_LOOSE_FX_ANIMATED_OWNER_H
#define MARVEL_STAGE01_LOOSE_FX_ANIMATED_OWNER_H
#include "marvel_loose_fx_pool_owner.h"
#include "marvel_stage01_product_common_owner.h"
#include "marvel_stage01_source_registry.h"
/* Actual original ordinary pooled FX animated subject, initially detached
 * (no source Scene/native member) then genuine Scene/registry membership.
 * Independent allocation callback must NOT recursively call pool/member,
 * animated or external-registry proofs. It verifies actual source
 * detached/pending/admitted ownership, exact pointer and generation. */
typedef struct MarvelLooseFXAnimatedHooks {
 void *ctx;
 bool (*owns_allocation)(void*,const MarvelLooseFXBody*,bool source_scene_assigned,uint64_t actual_allocation);
 bool (*read_scene)(void*,const MarvelLooseFXBody*,const Scene**);
 bool (*read_guid)(void*,const MarvelLooseFXBody*,MarvelCookedGuid*);
 bool (*link_message18)(void*,MarvelLooseFXBody*);
 bool (*clear_link)(void*,MarvelLooseFXBody*,SceneObject*);
 bool (*message_can)(void*,const MarvelLooseFXBody*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
 bool (*message_deliver)(void*,MarvelLooseFXBody*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
 bool (*sound_qualify)(void*,const MarvelLooseFXBody*,const Animator*,const AnimSet*,const char*);
 void (*fault)(void*,const MarvelLooseFXBody*,const char*);
} MarvelLooseFXAnimatedHooks;
typedef struct MarvelLooseFXAnimatedEntry {
 size_t message18_visits,hit_count;
 uint64_t allocation;
 float handoff_timer;
 int32_t handoff_reason,link_type;
 MarvelCookedBytes render_override;
} MarvelLooseFXAnimatedEntry;
typedef struct MarvelLooseFXAnimatedOwner {
 MarvelStage01ProductCommonOwner *common;
 MarvelStage01SourceRegistry *registry;
 MarvelLooseFXPoolOwner *pool;
 const MarvelLooseFXAnimatedHooks *hooks;
 MarvelStage01NativeAnimatedOps ops;
 MarvelLooseFXAnimatedEntry entries[MARVEL_LOOSE_FX_POOL_SIZE];
 bool prepared,failed;
} MarvelLooseFXAnimatedOwner;
bool marvel_loose_fx_animated_prepare(MarvelLooseFXAnimatedOwner*,MarvelStage01ProductCommonOwner*,
 MarvelStage01SourceRegistry*,MarvelLooseFXPoolOwner*,const MarvelLooseFXAnimatedHooks*);
const MarvelStage01NativeAnimatedOps *marvel_loose_fx_animated_ops(MarvelLooseFXAnimatedOwner*);
bool marvel_loose_fx_animated_owns(const MarvelLooseFXAnimatedOwner*,const MarvelLooseFXBody*);
#endif

#ifndef MARVEL_STAGE01_PLAIN_CLASS_PREFLIGHT_H
#define MARVEL_STAGE01_PLAIN_CLASS_PREFLIGHT_H
#include "marvel_stage01_direct_particle_preflight.h"
#include "marvel_stage01_native_stage_preflight.h"
#include "marvel_stage01_native_class_batch.h"
#include "marvel_original_audio_event_catalog.h"
typedef struct MarvelStage01PlainClassPreflight {
    uint32_t step,plain_count,particles,constructed,initialized,reset,identities,spawn_points,curves,nodes,sound_ids;
    bool accepted;
} MarvelStage01PlainClassPreflight;
/* Actual native Stage+SceneInit (authored camera and physical native
 * collision map), actual source catalog/TLVL and initialized AttackList.
 * Same physical Scene retained for actual plain role and ParticleFX
 * source Init/reset order. No full original Scene, Story or selected party. */
bool marvel_stage01_plain_class_preflight(MarvelStage01PlainClassPreflight *,
    const MarvelStage01NativeStagePreflight *,const MarvelStage01TypedCatalog *,const MarvelNativeAttackOwner *,
    MarvelStage01ParticlePoolPreflight *,MarvelStage01DirectParticlePreflight *,
    const void *actual_level,size_t extent,const MarvelOriginalAudioCatalog *,uint64_t *source_serial);
#endif

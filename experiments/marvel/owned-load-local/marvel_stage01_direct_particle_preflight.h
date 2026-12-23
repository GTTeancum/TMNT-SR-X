#ifndef MARVEL_STAGE01_DIRECT_PARTICLE_PREFLIGHT_H
#define MARVEL_STAGE01_DIRECT_PARTICLE_PREFLIGHT_H
#include "marvel_stage01_particle_pool_preflight.h"
#include "marvel_stage01_product_level_format.h"
#include "marvel_stage01_native_membership.h"
typedef struct MarvelStage01DirectParticlePreflight {
    const MarvelStage01SourceAdmission *source;
    const MarvelStage01TypedCatalog *catalog;
    const MarvelProductLevelView *profile; /* only during exact candidate visit */
    MarvelParticleFXSource rows[3];
    size_t ordinal[3],emitted[3];
    uint64_t generation,source_owner;
    uint32_t step,matched_rows,shells,identities,inited,pending_start,retired;
    bool qualifies,accepted;
} MarvelStage01DirectParticlePreflight;
/* Authority is installed before actual global resource owner prepare.
 * It rejects all direct rows until the same actual accepted metadata
 * candidate has been matched against the original catalog. */
bool marvel_stage01_direct_particle_owns(const void *,const MarvelParticleFXSource *);
bool marvel_stage01_direct_particle_preflight(MarvelStage01DirectParticlePreflight *,
    MarvelStage01ParticlePoolPreflight *,const MarvelStage01SourceAdmission *,
    const MarvelStage01TypedCatalog *,const MarvelProductLevelView *,
    const void *exact_level,size_t exact_extent,uint64_t *durable_serial);
#endif

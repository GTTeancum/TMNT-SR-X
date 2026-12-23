#ifndef MARVEL_PARTICLE_ASSETS_H
#define MARVEL_PARTICLE_ASSETS_H
#include "marvel_particle_project_native.h"
typedef struct MarvelParticleAssetRow {
 char source_key[256],native_key[256],sheet_keys[16][256];
 uint8_t source_sha[32],native_sha[32],sheet_sha[16][32];
 size_t sheet_file_bytes[16];
 MarvelNativeAnimSheetExpected sheets[16];
 MarvelNativeAnimBackingExpected backing;
 MarvelCookedBytes actual_source;
 AnimSet parsed,view;
 uint64_t resource,lease,generation;
 bool live;
} MarvelParticleAssetRow;
typedef struct MarvelParticleAssets {
 MarvelParticleAssetRow rows[3];
 uint64_t next_identity;
 bool receipt_read;
} MarvelParticleAssets;
/* Exact original native Particle animator converter receipt; actual
 * decoded Animator2dData hash and original native files authenticated. */
bool marvel_particle_assets_read_receipt(MarvelParticleAssets *,MarvelCookedBytes receipt);
bool marvel_particle_assets_load(MarvelParticleAssets *,MarvelCookedBytes original_key,MarvelCookedBytes actual_decoded_source);
bool marvel_particle_assets_read(MarvelParticleAssets *,MarvelCookedBytes original_key,MarvelParticleNativeResource *);
bool marvel_particle_assets_owns(MarvelParticleAssets *,MarvelCookedBytes original_key,const MarvelParticleNativeResource *);
void marvel_particle_assets_release(MarvelParticleAssets *);
#endif

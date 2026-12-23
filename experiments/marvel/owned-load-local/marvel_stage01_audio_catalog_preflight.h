#ifndef MARVEL_STAGE01_AUDIO_CATALOG_PREFLIGHT_H
#define MARVEL_STAGE01_AUDIO_CATALOG_PREFLIGHT_H
#include "marvel_owned_files.h"
#include "marvel_original_audio_event_catalog.h"
typedef struct MarvelStage01AudioCatalogPreflight {
    MarvelOriginalAudioCatalog catalog;
    MarvelCookedBytes settings,manifest;
    uint8_t settings_storage[256u*1024u],expected_sha[32];
    uint32_t offsets[3000];
    uint64_t generation;
    bool accepted;
} MarvelStage01AudioCatalogPreflight;
/* Actual named original catalog from exact private independently approved
 * source conversion receipt and actual original SoundSettings decoder.
 * This does not install an AudioManager, play contact events or claim DSP. */
bool marvel_stage01_audio_catalog_preflight(MarvelStage01AudioCatalogPreflight *,uint64_t *source_serial,
    uint8_t *stream,size_t stream_capacity,char *path,size_t path_capacity,const char *approved_manifest_sha);
#endif

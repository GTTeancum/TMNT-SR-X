#ifndef MARVEL_ORIGINAL_AUDIO_EVENT_CATALOG_H
#define MARVEL_ORIGINAL_AUDIO_EVENT_CATALOG_H
#include "cooked_scene_read.h"
#include "marvel_original_pcm_stream.h"
#define MARVEL_ORIGINAL_AUDIO_MAX_PLANS 32
#define MARVEL_ORIGINAL_AUDIO_MAX_VARIANTS 16
typedef struct {
    uint8_t guid[16];MarvelCookedBytes name;
    uint8_t kind,bank; /* music bit0, VO bit1; Master0 MUS1 SFX2 */
    float chance,cooldown;
    uint16_t plan; /* 1..n, 0 actual source known but unconverted */
    int32_t handle; /* opaque native registry, NEVER original FMOD list index */
} MarvelOriginalAudioEvent;
typedef struct {
    uint8_t event_guid[16],route_digest[32];
    uint32_t source_flags,timeline_end,loop_first;
    unsigned variants,selection,loop_kind,automation;
    float static_db,seek_base,seek_amount,pitch_amount;
    size_t variant_offset;
} MarvelOriginalAudioPlan;
typedef struct {
    uint8_t waveform_guid[16],instrument_guid[16];
    uint32_t subsound,first,end;
    float weight,pitch,volume_db;
    MarvelOriginalPcmProof pcm;
    char key[96];
} MarvelOriginalAudioVariant;
typedef struct {
    MarvelCookedBytes manifest,source_sound_settings;
    uint64_t generation;
    uint32_t *event_offsets;
    size_t event_capacity,event_count,plan_count;
    uint32_t plan_offsets[MARVEL_ORIGINAL_AUDIO_MAX_PLANS];
    bool accepted;
} MarvelOriginalAudioCatalog;
bool marvel_original_audio_catalog_admit(MarvelOriginalAudioCatalog*,MarvelCookedBytes manifest,
    MarvelCookedBytes settings,uint64_t generation,uint32_t*offsets,size_t capacity,
    bool (*verify_source_package)(void*,uint64_t,MarvelCookedBytes,MarvelCookedBytes),void*);
bool marvel_original_audio_event_by_handle(const MarvelOriginalAudioCatalog*,int32_t,MarvelOriginalAudioEvent*);
/* Genuine complete original named source catalog; genuine absent => -1,
 * named unconverted => opaque handle with plan=0. No inferred source ID. */
bool marvel_original_audio_find_event(const MarvelOriginalAudioCatalog*,MarvelCookedBytes,bool music,int32_t*);
bool marvel_original_audio_read_plan(const MarvelOriginalAudioCatalog*,const MarvelOriginalAudioEvent*,MarvelOriginalAudioPlan*);
bool marvel_original_audio_read_variant(const MarvelOriginalAudioCatalog*,const MarvelOriginalAudioEvent*,
    const MarvelOriginalAudioPlan*,unsigned,MarvelOriginalAudioVariant*);
#endif

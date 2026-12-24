#ifndef MARVEL_ORIGINAL_AUDIO_IDENTITY_ORDER_H
#define MARVEL_ORIGINAL_AUDIO_IDENTITY_ORDER_H
#include "marvel_original_audio_event_catalog.h"
enum {MARVEL_ORIGINAL_PUBLIC_EVENTS=2790,MARVEL_ORIGINAL_SFX_EVENTS=2746,MARVEL_ORIGINAL_MUSIC_EVENTS=44};
typedef struct {
    MarvelCookedBytes name;
    uint8_t guid[16];
    uint32_t source_event_index,source_category_index,raw_flags;
    int32_t opaque_handle; /* 0 genuine source snapshot, no scalar native event plan */
    uint8_t bank,kind;
} MarvelOriginalAudioIdentity;
typedef struct {
    const MarvelOriginalAudioCatalog *catalog;
    MarvelCookedBytes manifest;
    uint32_t offsets[MARVEL_ORIGINAL_PUBLIC_EVENTS],sfx_rows[MARVEL_ORIGINAL_SFX_EVENTS],music_rows[MARVEL_ORIGINAL_MUSIC_EVENTS];
    size_t event_count,sfx_count,music_count,named_count,snapshot_count;
    bool accepted;
} MarvelOriginalAudioIdentityOrder;
/* Actual original source public Bank.getEventList order and SoundEvent
 * identity classification, distinct from proprietary eager playback
 * instance construction/isOneshot computation or DSP parity. */
bool marvel_original_audio_identity_order_admit(MarvelOriginalAudioIdentityOrder*,const MarvelOriginalAudioCatalog*,MarvelCookedBytes,void*,
    bool(*owns_source_package)(void*,const MarvelOriginalAudioCatalog*,MarvelCookedBytes));
bool marvel_original_audio_identity_event(const MarvelOriginalAudioIdentityOrder*,size_t,MarvelOriginalAudioIdentity*);
bool marvel_original_audio_identity_sfx(const MarvelOriginalAudioIdentityOrder*,int32_t,MarvelOriginalAudioIdentity*);
bool marvel_original_audio_identity_music(const MarvelOriginalAudioIdentityOrder*,int32_t,MarvelOriginalAudioIdentity*);
bool marvel_original_audio_identity_find_sfx(const MarvelOriginalAudioIdentityOrder*,MarvelCookedBytes,int32_t*source_index);
/* Only actual qualified native source plan proves source looping in this
 * scalar scope. Complete identity alone does not prove event readiness. */
bool marvel_original_audio_identity_scalar_looped(const MarvelOriginalAudioIdentityOrder*,int32_t source_sfx_index,bool*);
#endif

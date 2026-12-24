#ifndef MARVEL_ORIGINAL_AUDIO_DESCRIPTION_SOURCE_H
#define MARVEL_ORIGINAL_AUDIO_DESCRIPTION_SOURCE_H
#include "marvel_original_audio_identity_order.h"
enum {MARVEL_ORIGINAL_AUDIO_PARAMETERS=10,MARVEL_ORIGINAL_AUDIO_PARAMETER_OCCURRENCES=180};
typedef struct {
    MarvelCookedBytes name;
    uint8_t guid[16];
    uint32_t id[2],source_flags,type,description_flags;
    uint8_t bank_mask;
    float minimum,maximum,default_value,source_values[6];
} MarvelOriginalAudioSourceParameter;
typedef struct {
    MarvelOriginalAudioIdentity identity;
    MarvelOriginalAudioDescriptionProperties properties;
    uint32_t timeline_ticks,length_ms;
    int32_t parameter_slot; /* -1 source zero parameter count */
} MarvelOriginalAudioSourceDescription;
typedef struct {
    const MarvelOriginalAudioIdentityOrder *identities;
    MarvelCookedBytes manifest;
    uint32_t parameter_offsets[MARVEL_ORIGINAL_AUDIO_PARAMETERS];
    size_t event_count,parameter_count,parameter_occurrences,global_parameters;
    bool accepted;
} MarvelOriginalAudioDescriptionSource;
/* Exact source description metadata, not proprietary EventInstance or
 * DSP readiness. Parameter identity and source timeline length are
 * deliberately independent of native PCM sample duration. */
bool marvel_original_audio_description_source_admit(MarvelOriginalAudioDescriptionSource*,const MarvelOriginalAudioIdentityOrder*,
    MarvelCookedBytes,void*,bool(*)(void*,const MarvelOriginalAudioIdentityOrder*,MarvelCookedBytes));
bool marvel_original_audio_description_source_event(const MarvelOriginalAudioDescriptionSource*,size_t,MarvelOriginalAudioSourceDescription*);
bool marvel_original_audio_description_source_sfx(const MarvelOriginalAudioDescriptionSource*,int32_t,MarvelOriginalAudioSourceDescription*);
bool marvel_original_audio_description_source_music(const MarvelOriginalAudioDescriptionSource*,int32_t,MarvelOriginalAudioSourceDescription*);
bool marvel_original_audio_description_source_parameter(const MarvelOriginalAudioDescriptionSource*,size_t,MarvelOriginalAudioSourceParameter*);
bool marvel_original_audio_description_source_event_parameter(const MarvelOriginalAudioDescriptionSource*,const MarvelOriginalAudioSourceDescription*,size_t,MarvelOriginalAudioSourceParameter*);
/* Original name/flag global parameter definitions exist in Master.
 * Not an unconditional default or a native mixer parameter alias. */
bool marvel_original_audio_description_source_global(const MarvelOriginalAudioDescriptionSource*,MarvelCookedBytes,MarvelOriginalAudioSourceParameter*);
#endif

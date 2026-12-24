#ifndef MARVEL_ORIGINAL_AUDIO_PARAMETER_OWNER_H
#define MARVEL_ORIGINAL_AUDIO_PARAMETER_OWNER_H
#include "marvel_original_audio_event_catalog.h"
/* Actual original global parameter registry, source GUID independently
 * recovered from strings-bank and matching PRMB rows. Parameter state
 * may be written even before any source voice starts (e.g. Boss.Reset).
 * No unsupported active FMOD DSP automation silently accepted. */
typedef struct {
    MarvelCookedBytes name;
    uint8_t guid[16],source_sha256[32];
    uint32_t flags,type,bank_mask;
    float minimum,maximum,initial,velocity,seek,current,target;
    uint64_t writes;
} MarvelOriginalAudioParameter;
typedef struct MarvelOriginalAudioParameterOwner MarvelOriginalAudioParameterOwner;
typedef struct {
    void*ctx;
    bool (*owns_actual_parameter_registry)(void*,const MarvelOriginalAudioParameterOwner*,uint64_t);
    bool (*reached_original_parameter_set)(void*,const void*actual_source_owner,const MarvelOriginalAudioParameter*,float);
    /* Actual retained native audio manager state, not guessed silence. */
    bool (*read_actual_source_voice_count)(void*,size_t*);
    /* Optional actual active source property/DSP runtime. This is
     * mandatory for actual reached active affected voices. */
    bool (*apply_active_parameter)(void*,const MarvelOriginalAudioParameter*,float);
} MarvelOriginalAudioParameterOps;
struct MarvelOriginalAudioParameterOwner {
    const MarvelOriginalAudioCatalog*catalog;
    MarvelCookedBytes manifest;
    const MarvelOriginalAudioParameterOps*ops;
    MarvelOriginalAudioParameter values[2];
    uint64_t serial;
    bool accepted,failed;
};
bool marvel_original_audio_parameters_admit(MarvelOriginalAudioParameterOwner*,const MarvelOriginalAudioCatalog*,MarvelCookedBytes,
    bool(*owns_actual_source_package)(void*,uint64_t,MarvelCookedBytes),void*,const MarvelOriginalAudioParameterOps*);
bool marvel_original_audio_parameter_read(const MarvelOriginalAudioParameterOwner*,const char*exact_name,MarvelOriginalAudioParameter*);
bool marvel_original_audio_parameter_set(MarvelOriginalAudioParameterOwner*,const void*actual_source_owner,const char*exact_name,float);
#endif

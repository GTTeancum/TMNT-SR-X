#ifndef MARVEL_STAGE01_NATIVE_BOOT_AUDIO_BRIDGE_H
#define MARVEL_STAGE01_NATIVE_BOOT_AUDIO_BRIDGE_H
#include "marvel_stage01_native_boot_session.h"
#include "marvel_stage01_opening_video_proof_owner.h"
#include "marvel_original_logo_order.h"
/* Concrete source occurrence bridge around actual shared original
 * audio manager and actual R17 source boot driver. Never starts a cue
 * from a readonly LOG1 visual or user input fixture. */
typedef struct MarvelStage01NativeBootAudioBridge {
    MarvelStage01NativeBootSession *session;
    MarvelOriginalFrontendAudio *endpoint;
    const MarvelOriginalLogoOrder *order;
    const MarvelStage01OpeningVideoProofOwner *video_proof;
    MarvelOriginalVideoAudioOps video_ops;
    uint64_t generation;
    bool prepared,failed;
} MarvelStage01NativeBootAudioBridge;
bool marvel_stage01_native_boot_audio_prepare(MarvelStage01NativeBootAudioBridge *,
    MarvelStage01NativeBootSession*,MarvelOriginalFrontendAudio*,const MarvelOriginalLogoOrder*,uint64_t generation);
bool marvel_stage01_native_boot_audio_bind_video(MarvelStage01NativeBootAudioBridge*,const MarvelStage01OpeningVideoProofOwner*);
bool marvel_stage01_native_boot_audio_logo_play(void*,uint64_t,const char*,int32_t player);
bool marvel_stage01_native_boot_audio_logo_stop(void*,uint64_t,const char*,bool fade);
/* Direct actual original FrontendAudioOps.reached_logo_request adapter;
 * independent MLGO source index, never native opaque ID. */
bool marvel_stage01_native_boot_audio_reached_logo(void*,uint64_t,const char*,bool stop,int32_t player,bool fade,int32_t source_index);
#endif

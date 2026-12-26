#ifndef MARVEL_ORIGINAL_POPUP_CONFIRM_SOURCE_H
#define MARVEL_ORIGINAL_POPUP_CONFIRM_SOURCE_H
#include "marvel_original_audio_layers.h"
struct MarvelOriginalProductAudio;
/* Source inputs only. The result is NOT a layer playback plan and supplies
 * no effective event/route gain. The original nonzero master base +
 * method2/type1 automation application must be qualified separately. */
typedef struct {
    uint8_t instrument[16],waveform[16];
    uint32_t subsound;
    float pitch_semitones;
    MarvelOriginalPcmProof pcm;
    const MarvelOriginalPcmResident *resident;
} MarvelOriginalPopupConfirmInput;
typedef struct {
    uint64_t generation;
    MarvelOriginalAudioEvent event;
    MarvelOriginalPopupConfirmInput rows[2];
    float source_pause,source_controller_point,source_mapping_point;
    float source_master_base,source_downstream_static;
    uint32_t source_timeline,source_property_method,source_property_type;
} MarvelOriginalPopupConfirmSource;
/* Actual in-flight Popup scope ONLY. Reads the exact existing original
 * retained PCM sample owners, NOT another event's original routing/pitch. */
bool marvel_original_popup_confirm_read(struct MarvelOriginalProductAudio*,const MarvelOriginalAudioEvent*,MarvelOriginalPopupConfirmSource*);
/* Structural input check for host fixtures; not source occurrence authority.
 * This never resolves final gain, starts a voice or creates a layer plan. */
bool marvel_original_popup_confirm_inputs(const MarvelOriginalLayerCatalog*,const MarvelOriginalPcmResident*,size_t,const MarvelOriginalAudioEvent*,MarvelOriginalPopupConfirmSource*);
#endif

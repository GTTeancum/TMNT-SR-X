#ifndef MARVEL_STAGE01_OPENING_VIDEO_PROOF_OWNER_H
#define MARVEL_STAGE01_OPENING_VIDEO_PROOF_OWNER_H
#include "marvel_stage01_native_opening_video.h"
/* Retained exact private converter receipt for the authorized original
 * opening OGV. It is not a native playback completion or entered context.
 * Approved manifest digest is external to the private manifest itself. */
typedef struct MarvelStage01OpeningVideoProofOwner {
    MarvelStage01OriginalVideoProof proof;
    MarvelStage01OriginalVideoSourceLease source;
    uint32_t *pts;
    uint8_t (*frame_sha)[32];
    uint8_t manifest_sha[32];
    uint32_t source_pages,source_headers,source_images,source_holds;
    bool prepared,failed;
} MarvelStage01OpeningVideoProofOwner;
bool marvel_stage01_opening_video_proof_read(MarvelStage01OpeningVideoProofOwner *,
    MarvelCookedBytes approved_manifest,const uint8_t expected_manifest_sha[32],uint64_t source_generation);
bool marvel_stage01_opening_video_proof_verify_disc(MarvelStage01OpeningVideoProofOwner *);
bool marvel_stage01_opening_video_proof_prepare_disc(MarvelStage01OpeningVideoProofOwner *,
    const char *manifest_key,const uint8_t expected_manifest_sha[32],uint64_t source_generation);
/* Actual video source and decoder owner retired, no live context reference. */
bool marvel_stage01_opening_video_proof_release(MarvelStage01OpeningVideoProofOwner *,
    void *authority,bool (*owns_retired)(void*,const MarvelStage01OpeningVideoProofOwner*));
#endif

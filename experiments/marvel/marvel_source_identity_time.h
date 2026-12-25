#ifndef MARVEL_SOURCE_IDENTITY_TIME_H
#define MARVEL_SOURCE_IDENTITY_TIME_H
#include "cooked_scene_read.h"
/* Actual current platform wall-clock .NET DateTime.Now ticks, local
 * timezone, 100 ns representation. No monotonic game-frame substitute. */
bool marvel_source_local_datetime_ticks(void *,int64_t *);

typedef struct MarvelSourceNewGuidOwner {
    uint64_t source_session,*durable_serial;
    /* Actual current complete GUID registry incl authored objects and live
     * detached pools. Return false if unavailable, true+exists is a
     * collision and generation retries with new durable ordinal. */
    void *ctx;
    bool (*guid_exists)(void *,MarvelCookedGuid,bool *);
    /* Actual native normal source workers share durable identity storage.
     * Short lock only around next identity; never surround virtual Init
     * or original source dictionary lock release. Legacy class scopes
     * retain direct isolated counter. */
    bool (*next_source_serial)(void*,uint64_t*);
} MarvelSourceNewGuidOwner;
/* Native equivalent fresh source v4 GUID identity. Host obtains OS
 * random bytes. Xbox lacks Windows crypto RNG: independent identity
 * entropy (real high-resolution platform clock + actual source session
 * and durable ordinal) mixed using SHA256, never stock game RNG.
 * Actual registry collision check is mandatory. Not a cryptographic
 * secret/token generator. */
bool marvel_source_new_guid(void *,MarvelCookedGuid *);
#endif

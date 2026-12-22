/* marvel_stageid_native.h */
#ifndef MARVEL_STAGEID_NATIVE_H
#define MARVEL_STAGEID_NATIVE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    MARVEL_NATIVE_STAGE_ID_UNAVAILABLE,
    MARVEL_NATIVE_STAGE_ID_NULL,
    MARVEL_NATIVE_STAGE_ID_FOUND,
    MARVEL_NATIVE_STAGE_ID_INCOMPLETE
} MarvelNativeStageIdResult;

typedef struct {
    void *owner;
    bool (*id_is_empty)(void *, uint64_t id, bool *);
    bool (*get_id_cache)(void *, uint64_t id, int32_t *);
    bool (*set_id_cache)(void *, uint64_t id, int32_t);
    bool (*live_stage_count)(void *, size_t *);
    /* Compare actual StageData.Name with actual StageID.ID, exact CLR
     * equality. True means operation available; equality is out-of-band. */
    bool (*name_equals_id)(void *, size_t live_ordinal, uint64_t id, bool *);
    bool (*authored_stage_index)(void *, size_t live_ordinal, int32_t *);
    /* Nonzero real typed stage identity for this already matched live row. */
    bool (*typed_stage_at)(void *, size_t live_ordinal, uint64_t *);
} MarvelNativeStageIdOps;

/* Only source NULL and FOUND publish output, which must be disjoint from
 * the retained StageID, owner/catalog and ops. Failure before attempting
 * the original cache store is UNAVAILABLE; failure during or after that
 * attempt is INCOMPLETE and does not permit rollback or replay. */
MarvelNativeStageIdResult marvel_native_stage_id_lookup(
    const MarvelNativeStageIdOps *, uint64_t id, uint64_t *stage);

#endif

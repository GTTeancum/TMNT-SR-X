#ifndef MARVEL_STAGE01_TSTG_MATCHED_PREFLIGHT_H
#define MARVEL_STAGE01_TSTG_MATCHED_PREFLIGHT_H

#include "marvel_stage01_tstg_terrain_match.h"
#include "marvel_tstg_adopted_terrain.h"

/* First New York room: prepare terrain admission from the exact decoded
 * native Stage bytes the loader is about to consume and the actual retained
 * original room's typed collision and generated height rows. The owner
 * still proves both inputs belong to the selected source room and output
 * transaction. Keep their backing immutable through this read, and keep
 * decoded bytes retained and unchanged through later native adoption and
 * subsequent queries. Separate output storage must not alias either input.
 *
 * Stage framing and bounded planes alone are not source correspondence.
 * Publish the receipt only if those same preflighted terrain bytes also
 * match the original typed room cell for cell. This does not invoke the
 * loader, validate other Stage resources, install a Scene, or prove sweep
 * and body-contact behavior. */
static inline bool marvel_stage01_tstg_preflight_matched_terrain(
    const MarvelStage01NativeContent *authored_room,
    const uint8_t *decoded, size_t decoded_size,
    MarvelTstgAdoptedTerrain *out)
{
    MarvelTstgAdoptedTerrain candidate;

    if (!authored_room || !out ||
        !marvel_tstg_preflight_adoptable_terrain(
            decoded, decoded_size, &candidate) ||
        !marvel_stage01_tstg_terrain_matches(
            authored_room, &candidate.terrain))
        return false;

    *out = candidate;
    return true;
}

#endif

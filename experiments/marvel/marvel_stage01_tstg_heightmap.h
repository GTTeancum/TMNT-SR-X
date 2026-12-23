#ifndef MARVEL_STAGE01_TSTG_HEIGHTMAP_H
#define MARVEL_STAGE01_TSTG_HEIGHTMAP_H

#include <stdio.h>
#include "cooked_stage01_content.h"

/* Host preparation only: write one JSON object for pack_stages.py's
 * heightmap field. Source must be the genuine accepted New York
 * Scene -> Playfield -> Collision result, with its leases retained.
 * Call on a provisional stream and discard it unless this succeeds
 * and the owner's flush/close succeeds. Does not write a full Stage. */
bool marvel_stage01_write_tstg_heightmap_json(
    FILE *, const MarvelStage01NativeContent *);

#endif

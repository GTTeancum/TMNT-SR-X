#ifndef MARVEL_STAGE01_NATIVE_BASIC_WRITER_H
#define MARVEL_STAGE01_NATIVE_BASIC_WRITER_H
#include "marvel_stage01_native_level_writer.h"
#include "animdata.h"
#include "cooked_playfield_read.h"

/* Genuine canonical native animation result from the actual original
 * Animator writer. The same native bytes/path are consumed by paired
 * Stage/Level; runtime shadow/message/draw providers remain distinct. */
typedef struct MarvelStage01BasicMaterial {
    size_t source_ordinal;
    const AnimSet *set;
    const char *canonical_native_key;
    /* Actual retained original Playfield+global RenderPriorities payloads
     * from the same source conversion. Required for positively verified
     * original flat 3D background source draw path, not a boolean guess. */
    MarvelCookedBytes original_playfield,original_priorities;
} MarvelStage01BasicMaterial;
typedef struct MarvelStage01BasicReceipt {
    size_t source_ordinal,native_index,emitted_index;
    MarvelCookedGuid guid;
    MarvelStage01BasicMaterial material;
    int clip,variant,palette_row,orientation; /* palette_row=-1 original direct */
    bool fresh_required;
    MarvelCookedBytes blob_animation;
} MarvelStage01BasicReceipt;
typedef struct MarvelStage01BasicWriter {
    const MarvelStage01TypedCatalog *catalog;
    uint64_t conversion;
    LvlBasicAnim *records;
    MarvelStage01BasicReceipt *receipts;
    size_t capacity,count;
    bool failed;
} MarvelStage01BasicWriter;

/* Source->packed record equivalence with source-authenticated material
 * path + actual native set parse. Orientation1 accepted only with exact
 * original flat 3D background source proof; runtime draw owner still gate. */
bool marvel_stage01_project_native_basic(const MarvelStage01TypedCatalog *,size_t,
    const MarvelStage01BasicMaterial *,LvlBasicAnim *,MarvelStage01BasicReceipt *);
/* Actual paired Level writer appends the real native table record and
 * placed row atomically with exact membership in the same transaction.
 * This does not claim native actor initialized or Stage art complete. */
bool marvel_stage01_emit_native_basic(MarvelStage01BasicWriter *,MarvelStage01PlacedWriter *,
    size_t,const MarvelStage01BasicMaterial *);
/* Complete source metadata only; the paired Stage readback and runtime
 * owner gates MUST additionally prove material/shadow/message/fresh init. */
bool marvel_stage01_finish_native_basic(const MarvelStage01BasicWriter *,
    const MarvelStage01PlacedWriter *,MarvelStage01NativeSections *);
#endif

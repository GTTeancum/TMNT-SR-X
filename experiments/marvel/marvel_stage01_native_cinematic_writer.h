#ifndef MARVEL_STAGE01_NATIVE_CINEMATIC_WRITER_H
#define MARVEL_STAGE01_NATIVE_CINEMATIC_WRITER_H
#include "marvel_stage01_native_level_writer.h"
#include "marvel_stage01_native_cinematic_sections.h"
#include "marvel_stage01_native_curve.h"

/* Genuine same room, source-ordered output. One prepared program per
 * source actor. All pointers/receipts retained through native package
 * verification and actor lifecycle binding; never a stock action iterator. */
typedef struct MarvelStage01CinematicWriter {
    const MarvelStage01TypedCatalog *catalog;
    uint64_t conversion;
    LvlCutscene *cuts;
    LvlCutscenePlayer *controllers;
    LvlCutsceneCast *casts;
    LvlCutsceneAction *actions;
    LvlCutsceneVO *vos;
    MarvelStage01NativeCinematicSections *sections;
    MarvelStage01CinematicCastReceipt *cast_receipts;
    MarvelStage01CinematicActionReceipt *action_receipts;
    size_t cut_capacity,cast_capacity,action_capacity,vo_capacity;
    size_t count,cast_count,action_count,vo_count;
    bool failed;
} MarvelStage01CinematicWriter;
bool marvel_stage01_emit_native_cinematic(MarvelStage01CinematicWriter *,MarvelStage01PlacedWriter *,
                                        const MarvelStage01CinematicRoomSource *);
bool marvel_stage01_finish_native_cinematics(const MarvelStage01CinematicWriter *,
                                             const MarvelStage01PlacedWriter *,
                                             MarvelStage01NativeSections *);
bool marvel_stage01_emit_native_cutscene_node(MarvelStage01PlacedWriter *,size_t);
bool marvel_stage01_emit_native_curve(MarvelStage01PlacedWriter *,size_t);
#endif

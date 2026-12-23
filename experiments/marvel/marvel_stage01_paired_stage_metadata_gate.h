#ifndef MARVEL_STAGE01_PAIRED_STAGE_METADATA_GATE_H
#define MARVEL_STAGE01_PAIRED_STAGE_METADATA_GATE_H
#include "marvel_stage01_native_basic_writer.h"
typedef enum MarvelStage01StageRole { MARVEL_STAGE_SPRITE, MARVEL_STAGE_ANIM, MARVEL_STAGE_LOOKUP } MarvelStage01StageRole;
typedef struct MarvelStage01StageAppend {
    MarvelStage01StageRole role;
    size_t index,source_ordinal,byte_offset;
    MarvelCookedGuid guid;
} MarvelStage01StageAppend;
/* Actual independent Stage writer append receipts + exact decoded TSTG
 * bytes, same typed source and native Level metadata writer conversion.
 * Verifies full source ordinal coverage, actual table offsets, source
 * GUIDs, original positions, Basic material and exact terrain. Does not
 * certify sheets/textures/actor runtime; pair seal still independent. */
bool marvel_stage01_verify_paired_stage_metadata(const MarvelStage01PairedStageInput *,
    const MarvelStage01PlacedWriter *,const MarvelStage01BasicWriter *,const MarvelStage01StageAppend *,size_t);
#endif

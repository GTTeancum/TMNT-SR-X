#ifndef MARVEL_XBOX_STAGE01_PRODUCT_PREFLIGHT_H
#define MARVEL_XBOX_STAGE01_PRODUCT_PREFLIGHT_H
#include "marvel_stage01_source_admission.h"

typedef enum {
    MARVEL_NATIVE_TERRAIN_PENDING=0,
    MARVEL_NATIVE_TERRAIN_COMPLETE,
    MARVEL_NATIVE_TERRAIN_SOURCE_REJECTED,
    MARVEL_NATIVE_TERRAIN_WRITER_REJECTED,
    MARVEL_NATIVE_TERRAIN_RECEIPT_REJECTED,
    MARVEL_NATIVE_TERRAIN_READER_REJECTED,
    MARVEL_NATIVE_TERRAIN_FLOOR_REJECTED,
    MARVEL_NATIVE_TERRAIN_MARKER_REJECTED
} MarvelNativeTerrainStatus;

typedef struct {
    MarvelNativeTerrainStatus status;
    size_t packed_bytes, compared_points, marker_ordinal;
    int16_t marker_height, marker_pit_height;
    uint16_t marker_flags;
    uint32_t distinct_strips[6];
} MarvelStage01ProductTerrainProof;

/* This is the original collision writer/native-reader leaf proof before a
 * real paired Level/Stage exists. It NEVER creates a Stage, installs a Scene
 * map, enrolls actors, calls playerInit, or reports a mounted room. Scratch
 * is caller-owned, aligned/disjoint and retained for the duration of proof. */
MarvelNativeTerrainStatus marvel_stage01_product_terrain_preflight(
    const MarvelStage01SourceAdmission *, const MarvelStage01TypedCatalog *,
    uint8_t *scratch,size_t scratch_capacity,MarvelStage01ProductTerrainProof *);
#endif

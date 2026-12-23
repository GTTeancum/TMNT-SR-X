#ifndef MARVEL_XBOX_STAGE01_SOURCE_ADMISSION_H
#define MARVEL_XBOX_STAGE01_SOURCE_ADMISSION_H
#include "marvel_owned_files.h"
#include "cooked_boot_settings.h"
#include "cooked_game_settings.h"
#include "cooked_stage_list.h"
#include "cooked_stage01_catalog.h"
#include "cooked_playfield_read.h"
#include "cooked_stage01_content.h"

typedef enum {
    MARVEL_SOURCE_ENGINE,
    MARVEL_SOURCE_MENU,
    MARVEL_SOURCE_GAME,
    MARVEL_SOURCE_STAGES,
    MARVEL_SOURCE_SCENE,
    MARVEL_SOURCE_PLAYFIELD,
    MARVEL_SOURCE_VISIT_COUNT
} MarvelStage01SourceVisitKind;

typedef struct {
    uint8_t *data;
    size_t capacity;
} MarvelStage01SourceBuffer;

typedef struct {
    MarvelStage01SourceBuffer payload[MARVEL_SOURCE_VISIT_COUNT], staging;
    char *path;
    size_t path_capacity;
    MarvelStage01TypedCatalog *catalog;
    MarvelCookedHeight *height_rows;
    size_t height_capacity;
} MarvelStage01SourceStorage;

typedef struct {
    MarvelCookedBytes key, decoded;
    bool attempted, typed;
    MarvelCookedContentStatus file_status;
    MarvelCookedContentObservation observation;
    size_t compressed_bytes;
    uint32_t owner_flags;
} MarvelStage01SourceVisit;

typedef enum {
    MARVEL_SOURCE_ADMITTED=0,
    MARVEL_SOURCE_BAD_INPUT,
    MARVEL_SOURCE_FILE_REJECTED,
    MARVEL_SOURCE_TYPED_REJECTED,
    MARVEL_SOURCE_IDENTITY_REJECTED,
    MARVEL_SOURCE_HEIGHT_REJECTED
} MarvelStage01SourceStatus;

typedef struct {
    MarvelStage01SourceStatus status;
    bool admitted; /* true only after the entire typed source chain succeeds */
    MarvelStage01SourceVisitKind step;
    MarvelStage01SourceVisit visits[MARVEL_SOURCE_VISIT_COUNT];
    MarvelCookedBootEngineSettings engine;
    MarvelCookedBootMenuSettings menu;
    MarvelCookedStage01Globals game;
    MarvelCookedGameSettingsResult game_status;
    MarvelCookedGameSettingsIssue game_issue;
    MarvelCookedStageListResult stage_status;
    MarvelCookedStageListIssue stage_issue;
    /* Same original StageData buffer and original row ordinal; this is not
     * an acquired native StageData owner or a generated catalog epoch. */
    MarvelCookedStageRow selection;
    MarvelCookedBytes room;
    size_t stage_rows, stage_matches, stage_ordinal;
    int32_t first_stage_index;
    size_t first_stage_room_count;
    MarvelCookedSceneData scene;
    size_t typed_objects, typed_fields, typed_groups, group_members, texture_objects;
    MarvelCookedPlayfield playfield;
    MarvelCookedTileLayer collision, visible_ground;
    MarvelCookedBytes object_layer_name;
    bool object_layer_hidden, has_collision, has_ground, has_object_layer;
    /* Shallow projection only after complete success. The accepted catalog
     * and original.scene_bytes borrow the exact same authoritative source;
     * generated height rows belong to this source collision, not an adopted
     * native Scene or copied physical Stage map. */
    MarvelStage01NativeContent original;
} MarvelStage01SourceAdmission;

/* Original, read-only source-chain admission, separate from native Stage.Load.
 * All six owning payload buffers, catalog/height arrays, staging/path scratch and
 * out/owner/catalog objects must be disjoint. Retained source bytes remain
 * immutable until output and catalog are retired. An invalid input is rejected
 * before modifying storage; the return alone indicates no new admission.
 * Every later failure revokes this visit's catalog; partial visit details are
 * diagnostic only. Require ADMITTED return and out->admitted for success.
 * No CharacterSelect, context, native actor, render, SpawnIn or input effects. */
MarvelStage01SourceStatus marvel_stage01_source_admit(
    MarvelXboxOwnedFiles *, const MarvelStage01SourceStorage *,
    MarvelStage01SourceAdmission *);
#endif

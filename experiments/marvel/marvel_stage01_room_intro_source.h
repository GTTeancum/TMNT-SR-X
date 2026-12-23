#ifndef MARVEL_STAGE01_ROOM_INTRO_SOURCE_H
#define MARVEL_STAGE01_ROOM_INTRO_SOURCE_H

#include "cooked_content_source.h"
#include "cooked_stage01_catalog.h"
#include "cooked_stage01_cinematic_bridge.h"

/* From the product's genuine cold, ordinary loose-content selection for
 * the real first-room Intro controller. The caller already ties this
 * source occurrence to that concrete controller in this room generation.
 * Neither an object name nor the authored ordinal supplies that identity. */
typedef struct MarvelNYRoomIntroSourceVisit {
    MarvelStage01Id scene,controller,content_owner;
    const MarvelStage01TypedCatalog *room_catalog;
    MarvelCookedBytes source_scene,requested_key;
    size_t source_ordinal;
    MarvelCookedGuid source_actor;
} MarvelNYRoomIntroSourceVisit;

typedef struct MarvelNYRoomIntroSourceStorage {
    char *path;
    size_t path_capacity;
    uint8_t *decoded,*staging;
    size_t decoded_capacity,staging_capacity;
    MarvelNYCutBuffers typed;
} MarvelNYRoomIntroSourceStorage;

typedef struct MarvelNYRoomIntroSourceInstall {
    void *ctx;
    /* Attach the actual typed selection on this same live controller, with
     * its real Cutscene identity and normal ownership callback. True means
     * the retained winner is the supplied complete typed resource, not a
     * second load or a different cache entry. Prepared is an ephemeral
     * read-only descriptor of the retained arrays, not a second live
     * program or a place to run Init/Reset/Tick. It must not escape. */
    bool (*attach_selected)(void *,MarvelStage01Id scene,MarvelStage01Id controller,
        MarvelStage01Id content_owner,MarvelCookedBytes decoded,
        const MarvelNYCutProgram *prepared,MarvelStage01Id *selected_cutscene);
} MarvelNYRoomIntroSourceInstall;

typedef enum MarvelNYRoomIntroSourcePhase {
    MARVEL_NY_INTRO_SOURCE_EMPTY, MARVEL_NY_INTRO_SOURCE_LOADING,
    MARVEL_NY_INTRO_SOURCE_FILE_REFUSED, MARVEL_NY_INTRO_SOURCE_TYPE_REFUSED,
    MARVEL_NY_INTRO_SOURCE_ATTACH_INCOMPLETE, MARVEL_NY_INTRO_SOURCE_SELECTED,
    MARVEL_NY_INTRO_SOURCE_INITIALIZING, MARVEL_NY_INTRO_SOURCE_INIT_INCOMPLETE,
    MARVEL_NY_INTRO_SOURCE_LIVE
} MarvelNYRoomIntroSourcePhase;

typedef struct MarvelNYRoomIntroSource {
    MarvelNYRoomIntroSourcePhase phase;
    MarvelCookedContentStatus file_status; /* meaningful after a file attempt */
    MarvelCookedActionIssue type_issue;
    MarvelStage01Id scene,controller,content_owner,selected_cutscene;
    MarvelCookedBytes decoded;
    MarvelNYCutProgram prepared;
} MarvelNYRoomIntroSource;

/* Select once at the real reached product content operation, before the
 * separate reached Cutscene.Init. Files must be the original effective
 * mounted source for this same visit; this is not a winner/cache resolver
 * or a reload of an existing actor's Cutscene. Keep the same actual room
 * generation through the file and attach callbacks. Only the exact authored
 * request from the retained same-room occurrence is in this narrow scope.
 * Zero source once for this actual controller; no retry/fallback on false.
 * Source, writable scratch, catalog, and callback storage are disjoint.
 * Keep the actual owner and decoded backing/typed storage retained through
 * every original use, including partial adoption until actual teardown. */
bool marvel_ny_room_intro_source_select(MarvelNYRoomIntroSource *,
    const MarvelNYRoomIntroSourceVisit *,const MarvelCookedFileOps *,
    const MarvelNYRoomIntroSourceStorage *,const MarvelNYRoomIntroSourceInstall *);

/* Called instead of a second parse/open at the original reached inner Init.
 * Supply the actual already-bound scope and the already-selected object's
 * true identity from this occurrence, not an inferred lookup or timer.
 * Both the original inner Reset and the actual later actor Reset remain
 * in their separate existing phases. Preflight uses no gameplay getter. */
bool marvel_ny_room_intro_source_init(MarvelNYRoomIntroSource *,MarvelNYRoomIntroBridge *,
    MarvelStage01Id scene,MarvelStage01Id controller,MarvelStage01Id content_owner,
    MarvelStage01Id selected_cutscene,const MarvelNYCutOps *,const MarvelNYCutPlayerOps *);

#endif

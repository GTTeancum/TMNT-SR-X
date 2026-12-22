#ifndef MARVEL_STORY_CONTINUE_H
#define MARVEL_STORY_CONTINUE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Borrow the original CLR UTF-16 code units through the complete
 * read-only operation. Null and a nonnull empty value are distinct known
 * observations; zero units do not represent failure to read a value. */
typedef struct {
    const uint16_t *units;
    size_t count;
    bool is_null;
    bool observed; /* true only for the actual original string observation */
} MarvelStoryAuthoredText;

/* Projection of the already constructed typed MissionSelect deck.
 * Catalog-only stages without a real typed menu node must not appear.
 * This is not graph input by names or a new navigation owner. */
typedef struct {
    uint64_t node;
    MarvelStoryAuthoredText stage_id; /* Actual exact ordinal dictionary key. */
    uint64_t first_previous; /* Real item PreviousStages[0], or 0 if empty. */
    bool locked;            /* Actual already-updated per-profile screen state. */
} MarvelStoryMissionNode;

typedef struct {
    bool profile_observed; /* actual host/profile observation, including known absence */
    bool has_profile;
    MarvelStoryAuthoredText last_story_stage_played;
} MarvelStoryProfileMarker;

typedef enum {
    MARVEL_STORY_PICK_NO_PROFILE,
    MARVEL_STORY_PICK_MISSING_MARKER,
    MARVEL_STORY_PICK_UNSUPPORTED_DECK,
    MARVEL_STORY_PICK_SELECTED
} MarvelStoryPickResult;

typedef struct {
    uint64_t node;
    bool locked; /* descriptive only; the real Accept owner rechecks live state */
} MarvelStoryCursor;

/* The title supplies the actual first local-host marker; does not query
 * scores, content/menu eligibility, or whether the selected stage exists. */
typedef enum {
    MARVEL_STORY_CONTINUE_UNAVAILABLE,
    MARVEL_STORY_CONTINUE_DISABLED,
    MARVEL_STORY_CONTINUE_ENABLED
} MarvelStoryContinueGate;

MarvelStoryContinueGate marvel_story_continue_gate(MarvelStoryProfileMarker local_host);

/* MissionSelect independently supplies the actual networked-host marker,
 * authored FirstStageName, and real stable node deck. Caller must qualify
 * the actual dictionary comparer as ordinal; not inferred from names.
 * No launch or writes. */
MarvelStoryPickResult marvel_story_continue_pick(
    MarvelStoryProfileMarker networked_host, MarvelStoryAuthoredText first_stage_name,
    const MarvelStoryMissionNode *nodes, size_t count, bool actual_comparer_is_ordinal,
    MarvelStoryCursor *cursor);

#endif

#ifndef MARVEL_ARCADE_FREEPLAY_CONTINUES_H
#define MARVEL_ARCADE_FREEPLAY_CONTINUES_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool arcade_mode;
    int32_t active_freeplay; /* actual ActiveProfile[Freeplay], not LocalProfile */
} MarvelArcadeFreeplayMode;

/* Pure policy for the existing arcade session credit owner. The integer
 * input/output is the owner's raw retained field, not a save or UI value. */
int32_t marvel_arcade_effective_continues(MarvelArcadeFreeplayMode, int32_t raw);
int32_t marvel_arcade_retained_continues_after_write(
    MarvelArcadeFreeplayMode, int32_t raw, int32_t requested);

typedef struct {
    void *game_info;
    bool (*read_effective)(void *, int32_t *);
    bool (*write_requested)(void *, int32_t);
} MarvelArcadeContinuesReceiveOps;

typedef enum {
    MARVEL_ARCADE_CONTINUES_RECEIVE_UNAVAILABLE,
    MARVEL_ARCADE_CONTINUES_RECEIVE_UNCHANGED,
    MARVEL_ARCADE_CONTINUES_RECEIVE_INCOMPLETE,
    MARVEL_ARCADE_CONTINUES_RECEIVE_ASSIGNMENT_RETURNED
} MarvelArcadeContinuesReceiveResult;

/* Actual GameInfo's already-admitted typed absolute-count receiver only.
 * Read that owner's live virtual count, and only if different call that
 * owner's full setter once with the actual signed incoming value. It may
 * legitimately suppress the write in Freeplay. No sender rule, network
 * transport, republish, delta award, raw-mode guess, or spawn. The same
 * owner survives both operations; INCOMPLETE must not replay the visit. */
MarvelArcadeContinuesReceiveResult marvel_arcade_receive_absolute_continues(
    const MarvelArcadeContinuesReceiveOps *, int32_t incoming);

#endif

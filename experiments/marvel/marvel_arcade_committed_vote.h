#ifndef MARVEL_ARCADE_COMMITTED_VOTE_H
#define MARVEL_ARCADE_COMMITTED_VOTE_H

#include <stdbool.h>
#include <stddef.h>

typedef enum {
    MARVEL_ARCADE_HOST_VOTE_UNAVAILABLE,
    MARVEL_ARCADE_HOST_VOTE_ABSENT,
    MARVEL_ARCADE_HOST_VOTE_FIRST,
    MARVEL_ARCADE_HOST_VOTE_SECOND
} MarvelArcadeHostVote;

/* Actual two-panel StateVoteEnded observations only. The counts come
 * from authentic committed votes, never cursors or active Scene bodies.
 * The host observation is the real committed choice with genuine absence
 * separated from missing proof; no raw ordinal sentinel is adjudicated
 * by this leaf. Its value is immaterial to a clear win.
 * No guessed comparison of stage identifiers, input visits or write to
 * a Stage field. Output is the winning ordinal in the same ordered pair. */
static inline bool marvel_arcade_pick_committed_stage_vote(size_t first,size_t second,
    MarvelArcadeHostVote host,unsigned *winner)
{
    if (!winner)
        return false;
    if (first != second) {
        *winner=first>second ? 0u : 1u;
        return true;
    }
    switch (host) {
    case MARVEL_ARCADE_HOST_VOTE_ABSENT:
    case MARVEL_ARCADE_HOST_VOTE_FIRST:
        *winner=0u;
        return true;
    case MARVEL_ARCADE_HOST_VOTE_SECOND:
        *winner=1u;
        return true;
    default:
        return false;
    }
}
#endif

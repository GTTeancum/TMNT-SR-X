#ifndef MARVEL_ARCADE_COMMITTED_VOTE_H
#define MARVEL_ARCADE_COMMITTED_VOTE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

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

typedef enum {
    MARVEL_ARCADE_VOTE_STAGE_UNAVAILABLE,
    MARVEL_ARCADE_VOTE_STAGE_INCOMPLETE,
    MARVEL_ARCADE_VOTE_STAGE_SELECTED
} MarvelArcadeVoteStageResult;

typedef struct {
    void *ctx;
    /* Read the winning actual panel's already bound typed StageData.
     * The index addresses this retained panel pair only, not a stage
     * catalog ordinal, cursor, native name or first-Stage fallback. */
    bool (*read_winning_panel_stage)(void *,unsigned,uint64_t *);
    /* This owner's real CurrentStageData setter, including its own
     * effects, not a write to the native pending room index. */
    bool (*set_current_stage)(void *,uint64_t);
} MarvelArcadeVoteStageOps;

/* Positive StateVoteEnded selection only, with the real ordered pair
 * retained from the admitted vote. Actual stage identity remains live
 * through the setter. Refuse unproved/null StageData in this domain.
 * No early SwitchToStage, host Launch, Ready rule or transport. Incomplete
 * can follow setter effects and cannot be replayed. */
static inline MarvelArcadeVoteStageResult marvel_arcade_select_winning_panel_stage(
    const MarvelArcadeVoteStageOps *ops,unsigned winning_panel)
{
    if (!ops || winning_panel>1 || !ops->read_winning_panel_stage ||
        !ops->set_current_stage)
        return MARVEL_ARCADE_VOTE_STAGE_UNAVAILABLE;

    uint64_t stage=0;
    if (!ops->read_winning_panel_stage(ops->ctx,winning_panel,&stage) || !stage)
        return MARVEL_ARCADE_VOTE_STAGE_UNAVAILABLE;
    return ops->set_current_stage(ops->ctx,stage) ? MARVEL_ARCADE_VOTE_STAGE_SELECTED :
                                                   MARVEL_ARCADE_VOTE_STAGE_INCOMPLETE;
}

typedef enum {
    MARVEL_ARCADE_VOTE_LAUNCH_UNAVAILABLE,
    MARVEL_ARCADE_VOTE_LAUNCH_INCOMPLETE,
    MARVEL_ARCADE_VOTE_LAUNCH_REQUESTED
} MarvelArcadeVoteLaunchResult;

typedef struct {
    void *ctx;
    /* Read the actual current typed StageData at the real launch edge,
     * not the earlier winning row pointer or a native stage ordinal. */
    bool (*read_current_stage)(void *,uint64_t *);
    /* The real StageList.SwitchToStage operation. Flags control its
     * original intro request and registered-player ResetArcade pass. */
    bool (*switch_stage)(void *,uint64_t,bool play_intro,bool reset_arcade);
} MarvelArcadeVoteLaunchOps;

/* Only the genuine host Launch/StartStage after both actual panels are
 * Ready. The known admitted stage identity is retained through request.
 * Refuse an unavailable or unqualified null stage; this is not proof of
 * a committed Stage load or a new credits seed. No replay after a partial
 * switch, and nothing here reads votes or decides host/Ready. */
static inline MarvelArcadeVoteLaunchResult
marvel_arcade_request_committed_vote_launch(const MarvelArcadeVoteLaunchOps *ops)
{
    if (!ops || !ops->read_current_stage || !ops->switch_stage)
        return MARVEL_ARCADE_VOTE_LAUNCH_UNAVAILABLE;
    uint64_t stage=0;
    if (!ops->read_current_stage(ops->ctx,&stage) || !stage)
        return MARVEL_ARCADE_VOTE_LAUNCH_UNAVAILABLE;
    return ops->switch_stage(ops->ctx,stage,false,false) ?
        MARVEL_ARCADE_VOTE_LAUNCH_REQUESTED : MARVEL_ARCADE_VOTE_LAUNCH_INCOMPLETE;
}
#endif

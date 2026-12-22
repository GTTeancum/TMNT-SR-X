#ifndef MARVEL_NATIVE_PARTICIPANT_START_LEVEL_TAIL_H
#define MARVEL_NATIVE_PARTICIPANT_START_LEVEL_TAIL_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_LEVEL_START_SCORE,
    MARVEL_LEVEL_START_COMBO_POINTS,
    MARVEL_LEVEL_START_LONGEST_STREAK,
    MARVEL_LEVEL_START_ENEMIES_DEFEATED,
    MARVEL_LEVEL_START_JUMPS,
    MARVEL_LEVEL_START_DODGES,
    MARVEL_LEVEL_START_BLOCKS,
    MARVEL_LEVEL_START_PARRIES,
    MARVEL_LEVEL_START_DAMAGE_TAKEN,
    MARVEL_LEVEL_START_PICKUPS,
    MARVEL_LEVEL_START_SWAPS,
    MARVEL_LEVEL_START_POWER_ATTACKS
} MarvelLevelStartCounter;

typedef enum {
    MARVEL_LEVEL_START_TAIL_UNAVAILABLE,
    MARVEL_LEVEL_START_TAIL_INCOMPLETE,
    MARVEL_LEVEL_START_TAIL_COMPLETE
} MarvelNativeLevelStartTailResult;

typedef struct {
    void *ctx;
    bool (*read_game_mode)(void *, int32_t *); /* actual GameInfo.GameMode */
    /* Dispatch each exact actual i32 setter. Do not bulk-clear fields or
       add notifications beyond that property's ordinary implementation. */
    bool (*set_counter)(void *, MarvelHeroIdentity participant, MarvelLevelStartCounter, int32_t);
    bool (*set_time_sprinting)(void *, MarvelHeroIdentity participant, float);
    bool (*is_local_player)(void *, MarvelHeroIdentity participant, bool *);
    /* Required only in the local branch. Borrow the real original
       Singleton.PacketMan result until actual stock argument dispatch.
       This is not host networking, a packet encoder, or a TMNT message ID. */
    bool (*resolve_notification_owner)(void *, MarvelHeroIdentity *);
    /* Scope only original Write(10, participant, true, null) on that owner;
       the provider alone supplies an actual verified equivalent. */
    bool (*visit_local_notification)(void *, MarvelHeroIdentity owner,
                                     MarvelHeroIdentity participant);
} MarvelNativeLevelStartTailOps;

/* Exact tail after inherited StartLevel and the real ordered hero visits.
   Only actual GameMode zero clears score; the other counters reset in all
   modes. Run no session dispatch unless the fresh real local check succeeds.
   Even UNAVAILABLE is not permission to replay the earlier visit; any
   INCOMPLETE may follow one of this tail's own effects. */
MarvelNativeLevelStartTailResult marvel_native_participant_start_level_tail(
    const MarvelNativeLevelStartTailOps *, MarvelHeroIdentity participant);

#endif

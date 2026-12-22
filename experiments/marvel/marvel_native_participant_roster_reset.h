#ifndef MARVEL_NATIVE_PARTICIPANT_ROSTER_RESET_H
#define MARVEL_NATIVE_PARTICIPANT_ROSTER_RESET_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_ROSTER_RESET_UNAVAILABLE,
    MARVEL_ROSTER_RESET_INCOMPLETE,
    MARVEL_ROSTER_RESET_COMPLETE
} MarvelNativeRosterResetResult;

typedef struct {
    void *ctx;
    bool (*inherited_reset)(void *, MarvelHeroIdentity participant);
    /* Borrow the actual GamePlayerInfo.Heroes list and retain the saved
       first result across any other list reads, constructors and reset. */
    bool (*read_heroes)(void *, MarvelHeroIdentity participant, MarvelHeroIdentity *list);
    bool (*read_count)(void *, MarvelHeroIdentity list, int32_t *);
    bool (*read_hero_limit)(void *, int32_t *); /* actual live GameSettings */
    bool (*construct_hero)(void *, MarvelHeroIdentity participant, MarvelHeroIdentity *);
    /* Owner manages lifetime of newly constructed hero, including an
       append fault. This is the actual list Add, not replace or enrollment. */
    bool (*append_hero)(void *, MarvelHeroIdentity list, MarvelHeroIdentity hero);
    bool (*set_hero_limit)(void *, MarvelHeroIdentity participant, int32_t);
    bool (*set_current_hero_index)(void *, MarvelHeroIdentity participant, int32_t);
    bool (*set_combo_points)(void *, MarvelHeroIdentity participant, int32_t);
    /* Actual list enumerator over the held object, with its own ordered
       visits and mutation checks. Success publishes a nonzero owned cursor;
       on failure the provider retains any cleanup. */
    bool (*begin)(void *, MarvelHeroIdentity list, MarvelHeroIdentity *cursor);
    bool (*move_next)(void *, MarvelHeroIdentity cursor, bool *);
    bool (*read_current)(void *, MarvelHeroIdentity cursor, MarvelHeroIdentity *hero);
    bool (*dispose)(void *, MarvelHeroIdentity cursor);
    bool (*reset_hero)(void *, MarvelHeroIdentity hero); /* genuine per-record Reset */
} MarvelNativeRosterResetOps;

/* Exact ordinary GamePlayerInfo.Reset phase for a retained participant;
   preserves the original list object and doesn't allocate or admit scene
   actors. INCOMPLETE can follow inherited/per-record/list writes, and may
   not be replayed, rolled back, or replaced with fallback reset. */
MarvelNativeRosterResetResult marvel_native_participant_roster_reset(
    const MarvelNativeRosterResetOps *, MarvelHeroIdentity participant);

typedef struct {
    void *ctx;
    bool (*inherited_reset)(void *, MarvelHeroIdentity participant);
    bool (*read_is_arcade)(void *, bool *);
    bool (*read_heroes)(void *, MarvelHeroIdentity participant, MarvelHeroIdentity *list);
    bool (*read_primary)(void *, MarvelHeroIdentity list, MarvelHeroIdentity *hero); /* exact [0] */
    bool (*read_hero_hp)(void *, MarvelHeroIdentity hero, int32_t *);
    bool (*set_current_hero_index)(void *, MarvelHeroIdentity participant, int32_t);
} MarvelNativeRosterBetweenLevelsOps;

/* Narrow original ResetInBetweenLevels override, not full Reset. After
   inherited, Arcade keeps the selected index only when Heroes[0] HP<=0;
   no other mode reads that slot. Does not create, refill or move a hero. */
MarvelNativeRosterResetResult marvel_native_participant_reset_between_levels(
    const MarvelNativeRosterBetweenLevelsOps *, MarvelHeroIdentity participant);

#endif

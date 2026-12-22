#ifndef MARVEL_NATIVE_PARTICIPANT_START_GAME_H
#define MARVEL_NATIVE_PARTICIPANT_START_GAME_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PARTICIPANT_START_GAME_UNAVAILABLE,
    MARVEL_PARTICIPANT_START_GAME_INCOMPLETE,
    MARVEL_PARTICIPANT_START_GAME_COMPLETE
} MarvelNativeParticipantStartGameResult;

typedef struct {
    void *ctx;
    bool (*inherited_start_game)(void *, MarvelHeroIdentity participant);
    bool (*read_heroes)(void *, MarvelHeroIdentity participant, MarvelHeroIdentity *list);
    /* Actual source list enumerator. A failed begin publishes no cursor. */
    bool (*begin)(void *, MarvelHeroIdentity list, MarvelHeroIdentity *cursor);
    bool (*move_next)(void *, MarvelHeroIdentity cursor, bool *);
    bool (*read_current)(void *, MarvelHeroIdentity cursor, MarvelHeroIdentity *hero);
    bool (*dispose)(void *, MarvelHeroIdentity cursor);
    /* Fresh actual participant Save for each visit; known null may be a
       genuine argument. Scope/type/cast are owned by the called HeroInfo. */
    bool (*read_save)(void *, MarvelHeroIdentity participant, MarvelHeroIdentity *save);
    bool (*start_hero_game)(void *, MarvelHeroIdentity hero, MarvelHeroIdentity save);
    bool (*set_combo_points)(void *, MarvelHeroIdentity participant, int32_t);
    bool (*read_game_mode)(void *, int32_t *); /* source reads even though both arms converge */
    bool (*set_score)(void *, MarvelHeroIdentity participant, int32_t);
    bool (*start_level_virtual)(void *, MarvelHeroIdentity participant);
} MarvelNativeParticipantStartGameOps;

/* Genuine ordinary GamePlayerInfo.StartGame only. Retain actual participant
   and hero/list/cursor plus the freshly read Save through the corresponding
   source calls. Do not convert
   Save into a runtime roster or dispatch a room re-entry here. INCOMPLETE
   can follow any inherited/hero/stat/StartLevel mutation; never replay. */
MarvelNativeParticipantStartGameResult marvel_native_participant_start_game(
    const MarvelNativeParticipantStartGameOps *, MarvelHeroIdentity participant);

#endif

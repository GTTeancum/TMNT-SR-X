#ifndef MARVEL_NATIVE_PLAYER_HEALTH_TICK_H
#define MARVEL_NATIVE_PLAYER_HEALTH_TICK_H

#include "marvel_health_attachment.h"

typedef enum {
    MARVEL_PLAYER_HEALTH_VISIT_UNAVAILABLE,
    MARVEL_PLAYER_HEALTH_VISIT_INCOMPLETE,
    MARVEL_PLAYER_HEALTH_VISIT_COMPLETE
} MarvelPlayerHealthVisitResult;

typedef struct {
    void *ctx;
    /* HeroInfo already in this actual Player.Tick's local. Do not
       reacquire CurrentHeroInfo at the deferred health phase. */
    bool (*read_hero_hp)(void *, MarvelHeroIdentity hero, int32_t *);
    /* Actual Arcade CustomGameConfig.IsActive(9) gate, read once here. */
    bool (*read_vampire_active)(void *, bool *);
    bool (*read_in_combat)(void *, MarvelHeroIdentity actor, bool *);
    bool (*read_current_cutscene_present)(void *, MarvelHeroIdentity actor, bool *);
    bool (*read_doing_room_exit)(void *, MarvelHeroIdentity actor, bool *);
    /* True with zero means observed actual null/non-PlayerHealthStat.
       A nonzero value is the exact typed retained installed stat. */
    bool (*observe_player_stat)(void *, MarvelHeroIdentity actor, MarvelHealthStatIdentity *);
    bool (*read_secondary_player)(void *, MarvelHeroIdentity primary, MarvelHeroIdentity *);
    bool (*read_active)(void *, MarvelHeroIdentity actor, bool *);
    bool (*read_refill_delay)(void *, MarvelHeroIdentity actor, float *);
    bool (*read_refill_amount)(void *, MarvelHeroIdentity actor, int32_t *);
    /* The passed stat and original listener actor remain retained. Build
       the actual actor OnHPRecoveredOverTime delegate and invoke the full
       PlayerHealthStat.Tick with unchanged args, including its own fresh
       Vampire/NoRefill checks. The enclosing phase's earlier Vampire flag
       is not a replacement for those checks. False can follow effects. */
    bool (*tick_player_stat)(void *, MarvelHealthStatIdentity stat, float dt,
                              float delay, int32_t amount, MarvelHeroIdentity listener_actor);
} MarvelPlayerHealthVisitOps;

/* Scoped part of Player.Tick after the original combat timer and flying
   input work, before HasControl. No visit begins for HP<=0. Incomplete
   may follow either stat visit, so never retry or run a fallback pass. */
MarvelPlayerHealthVisitResult marvel_native_player_health_visit(
    const MarvelPlayerHealthVisitOps *, MarvelHeroIdentity primary,
    MarvelHeroIdentity already_captured_hero, float dt);

#endif

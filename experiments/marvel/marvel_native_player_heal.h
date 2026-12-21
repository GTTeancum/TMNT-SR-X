#ifndef MARVEL_NATIVE_PLAYER_HEAL_H
#define MARVEL_NATIVE_PLAYER_HEAL_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PLAYER_HEAL_UNAVAILABLE,
    MARVEL_PLAYER_HEAL_INCOMPLETE,
    MARVEL_PLAYER_HEAL_NONPOSITIVE,
    MARVEL_PLAYER_HEAL_POSITIVE
} MarvelPlayerHealResult;

typedef struct {
    void *ctx;
    /* The actual receiver's CurrentHeroInfo/SecondaryHeroInfo property. The
       original stores that one record and keeps it through movement and
       all later HP operations. Do not resolve again by selected hero. */
    bool (*capture_hero_info)(void *, MarvelHeroIdentity actor, bool secondary,
                              MarvelHeroIdentity *record);
    bool (*read_max_hp)(void *, MarvelHeroIdentity record, int32_t *);
    bool (*read_hp)(void *, MarvelHeroIdentity record, int32_t *);
    /* Actual raw GamePlayerHeroInfo setter, including its separate clamp.
       Not Character.HP, PlayerHealthStat, or native generic revive. */
    bool (*set_hp)(void *, MarvelHeroIdentity record, int32_t);
    /* Base Character.IsDead is queried on this actor, not on the hero row. */
    bool (*is_dead)(void *, MarvelHeroIdentity actor, bool *);
    bool (*is_active_hero)(void *, MarvelHeroIdentity actor, bool *);
    /* The scoped operations use ordinary original branches and arguments:
       TeleportToClimbOutPosition(false,+0), RepositionOutsideWalls(null,false),
       that actor's DamageTaker.StartInvulnerability(duration), or virtual
       Active(false). These do not own new movement or scene policies. */
    bool (*teleport_climb_out)(void *, MarvelHeroIdentity actor);
    bool (*reposition_outside_walls)(void *, MarvelHeroIdentity actor);
    bool (*start_invulnerability)(void *, MarvelHeroIdentity actor, float duration);
    bool (*deactivate)(void *, MarvelHeroIdentity actor);
    bool (*read_has_authority)(void *, MarvelHeroIdentity actor, bool *);
    /* Actual ForceNetworkSync property write; not a send/packet request. */
    bool (*set_force_network_sync)(void *, MarvelHeroIdentity actor, bool);
} MarvelPlayerHealOps;

/* The true Player incarnation and first captured hero record stay live
   throughout. POSITIVE reports the original planned increment > 0, not an
   observed HP delta. NONPOSITIVE can still have written HP. INCOMPLETE may
   follow side effects: no retry, rollback, or fallback. */
MarvelPlayerHealResult marvel_native_player_heal_request(
    const MarvelPlayerHealOps *, MarvelHeroIdentity actor, int32_t amount,
    bool full_if_nonpositive, bool secondary);

/* Exact virtual one-argument Player override used by directed player heal
   calls. The receiver can itself be a captured secondary body; this does
   not pass the explicit secondary=true alternate-slot argument. */
MarvelPlayerHealResult marvel_native_player_heal_int(
    const MarvelPlayerHealOps *, MarvelHeroIdentity actor, int32_t amount);

#endif

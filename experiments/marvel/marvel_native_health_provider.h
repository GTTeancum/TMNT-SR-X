#ifndef MARVEL_NATIVE_HEALTH_PROVIDER_H
#define MARVEL_NATIVE_HEALTH_PROVIDER_H

#include "character.h"
#include "marvel_health_attachment.h"

typedef enum {
    MARVEL_HEALTH_REAL_DEFAULT,
    MARVEL_HEALTH_FIXED_HERO
} MarvelNativeHealthKind;

typedef struct {
    MarvelNativeHealthKind kind;
    union {
        Character *default_actor_cells;
        MarvelHeroSlotRef fixed_slot;
    } owner;
} MarvelNativeHealthView;

typedef struct {
    void *ctx;
    /* Checked native allocator record, not the current Scene.players view.
       Actual caller/provider scope retains the returned sidecar backing
       and serializes its field reads against retirement or replacement
       through the attachment read after this callback returns. The
       generation check is not a retain or a synchronization primitive. */
    bool (*lookup_actor_attachment)(void *, MarvelHeroIdentity actor, uint64_t *allocation_lifetime,
                                    const MarvelHealthAttachment **);
    /* Actual still-installed, scoped HealthStat type and borrowed owner.
       Exclude identity reuse while an installed identity is borrowed.
       If it ceased to be installed before dispatch, fail; do not resolve
       the same numeric token to a replacement. Retain the borrowed owner
       for its actual field/callback use in that admitted operation. */
    bool (*resolve_stat)(void *, MarvelHealthStatIdentity, MarvelNativeHealthView *);
    /* Adapter-local minimum. These never write HeroInfo or native Character.hp. */
    bool (*write_fixed_minimum)(void *, MarvelHealthStatIdentity, int32_t);
    bool (*read_fixed_minimum)(void *, MarvelHealthStatIdentity, int32_t *);
    /* Resolve the live participant.Heroes[fixed index] stable record, not
       roster-current/character catalog/actor identity. Keep the returned
       setter record live through stage lookups, maximum read and HP write. */
    bool (*resolve_fixed_hero_record)(void *, MarvelHeroSlotRef, MarvelHeroIdentity *);
    bool (*read_raw_hero_hp)(void *, MarvelHeroIdentity record, int32_t *);
    bool (*read_raw_hero_maximum)(void *, MarvelHeroIdentity record, int32_t *);
    bool (*write_raw_hero_hp)(void *, MarvelHeroIdentity record, int32_t);
    /* Each call fresh-resolves GameInfo and actual CurrentStageData. True
       with zero means known absence; unavailable owner is not absence. */
    bool (*read_current_stage)(void *, uint64_t *stage_data);
    /* Actual typed IsPrologue property for the second live StageData result. */
    bool (*read_stage_is_prologue)(void *, uint64_t stage_data, bool *is_prologue);
    /* Stores the exact signed raw HeroInfo.MaxHP; no clamp or HP side effect. */
    bool (*write_raw_hero_maximum)(void *, MarvelHeroIdentity record, int32_t);
} MarvelNativeHealthProvider;

/* Signatures match MarvelPlayerHealthResetOps' callback slots.
   get_attached returns a borrowed identity, not a retained reference.
   Keep its owner scope over the subsequent original stat operation;
   these functions do not acquire a pin or extend an actor's lifetime. */
bool marvel_native_health_get_attached(void *provider, MarvelHeroIdentity actor, MarvelHealthStatIdentity *);
bool marvel_native_health_set_minimum(void *provider, MarvelHealthStatIdentity stat, int32_t minimum);

/* Call only inside construction of a fresh, uninstalled PlayerHealthStat.
   fixed_slot is the new adapter's retained participant/fixed index, not the
   active slot. Initializes its actual owned local min field to the source
   zero; keep the pending field alive across ordinary provider callbacks.
   Does not create, register, exchange or retire an adapter. HP writes that
   already ran remain in the source record if outer installation later fails. */
bool marvel_native_health_prepare_pending_fixed_hp(const MarvelNativeHealthProvider *,
                                                   MarvelHeroSlotRef fixed_slot,
                                                   int32_t *pending_minimum);

/* Typed live CurrentHP property and actor-to-installed-owner bridge.
   Default reads the actual default actor cells, fixed reads its own
   retained roster row. Absence or mismatch never falls back to an actor
   scalar, its selected seat, or the already-freed adapter. */
bool marvel_native_health_read_hp(void *provider, MarvelHealthStatIdentity receiver, int32_t *);
bool marvel_native_health_read_installed_hp(void *provider, MarvelHeroIdentity actor, int32_t *);

/* Normal fixed PlayerHealthStat HP property only, on the supplied real
   receiver. No default write, health notification, damage, or retry. */
bool marvel_native_health_set_fixed_hp(void *provider, MarvelHealthStatIdentity receiver, int32_t);


/* Maximum reads select the same actual bound owner as HP, independently
   of any prior HP read. A borrowed fixed record need only stay live for
   its immediate raw getter; output is unchanged if ownership fails. */
bool marvel_native_health_read_maximum(void *provider, MarvelHealthStatIdentity receiver, int32_t *);
bool marvel_native_health_read_installed_maximum(void *provider, MarvelHeroIdentity actor, int32_t *);

/* Fixed PlayerHealthStat.MaxHP only. Receiver/participant lifetime must
   stay valid across all callbacks. False may follow a completed raw maximum
   write; do not retry, roll back or fall back on false unless the actual owner
   independently proves no mutation. No default mutation or health events. */
bool marvel_native_health_set_fixed_maximum(void *provider, MarvelHealthStatIdentity receiver, int32_t);

#endif

#ifndef MARVEL_SPAWN_OWNER_H
#define MARVEL_SPAWN_OWNER_H

#include "marvel_scene_participants.h"

typedef struct {
    float x, y, z;
} MarvelSpawnPoint;

typedef struct {
    MarvelSceneIdentity participant;
    int32_t player_id; /* caller metadata, not the live publication sort key */
    MarvelSpawnPoint position;
    bool at_spawn_point; /* passed through to Player.SpawnIn; not the force flag */
    bool forced;
} MarvelSpawnRequest;

typedef struct {
    void *ctx;
    /* Read actual GamePlayerInfo.GetActorTemplate(physical fixed index).
       The token identifies a real cooked template; it never owns content. */
    bool (*read_template)(void *, MarvelSceneIdentity, unsigned, MarvelSceneIdentity *);
    /* Native pool/materializer performs actual object admission (not the
       Scene.players append), native reset and load/JustSpawned services. */
    bool (*spawn_and_adopt)(void *, MarvelSceneIdentity, MarvelSpawnPoint, MarvelSceneIdentity *);
    /* Re-resolve the active scene for each ContainsKey query. Success
       with false is a real absent key, not an unavailable owner. */
    bool (*read_live_body_list_exists)(void *, MarvelSceneIdentity, bool *);
    bool (*write_fixed_index)(void *, MarvelSceneIdentity, unsigned);
    /* Resolve the live active Scene again after pool callbacks. Use the
       earlier branch and fixed index, never recompute either. Append to
       the live list on the existing branch, or publish/sort the new key
       using live PlayerID on the new branch. A bounded owner which cannot
       represent a changed list returns false, with no rollback or retry. */
    bool (*publish_live_body)(void *, MarvelSceneIdentity, MarvelSceneIdentity, unsigned, bool);
    bool (*virtual_spawn_in)(void *, MarvelSceneIdentity, const MarvelSpawnRequest *);
    bool (*post_spawn_body_reset_if_present)(void *, MarvelSceneIdentity);
    bool (*read_current_hero_index)(void *, MarvelSceneIdentity, unsigned *);
    /* Each query resolves Active Scene and its current body list for this
       participant. A missing key is unavailable, not an empty list. */
    bool (*read_live_body_count)(void *, MarvelSceneIdentity, unsigned *);
    bool (*read_live_body_at)(void *, MarvelSceneIdentity, unsigned, MarvelSceneIdentity *);
    /* Genuine final virtual Active setter on the real same-iteration
       Player body, including a reached false value. A raw object flag,
       duplicated actor activation or notification does not satisfy it. */
    bool (*set_original_virtual_active)(void *, MarvelSceneIdentity, bool);
} MarvelSpawnOps;

typedef struct {
    void *ctx;
    /* Exact key presence in the receiving Scene, not Active Scene and
       not 'has at least one body'. A true result may report an empty key. */
    bool (*receiver_contains_player)(void *, MarvelSceneIdentity, MarvelSceneIdentity, bool *);
    bool (*can_currently_spawn)(void *, MarvelSceneIdentity, MarvelSceneIdentity, bool *);
} MarvelSpawnOuterOps;

typedef enum {
    MARVEL_SPAWN_OUTER_UNAVAILABLE,
    MARVEL_SPAWN_OUTER_REJECTED,
    MARVEL_SPAWN_OUTER_READY
} MarvelSpawnOuterResult;

/* Outer Scene.SpawnPlayer: call after its earlier gates and nonempty
   GetActorTemplate(0), before choosing position or calling the inner pair.
   Force does not bypass either of these checks. */
MarvelSpawnOuterResult marvel_spawn_outer_player_gate(MarvelSceneIdentity receiver,
                                                       MarvelSceneIdentity participant,
                                                       const MarvelSpawnOuterOps *);

typedef enum {
    MARVEL_SPAWN_COMPLETE,
    MARVEL_SPAWN_NOT_ADMITTED,
    MARVEL_SPAWN_INCOMPLETE
} MarvelSpawnStatus;

/* GameInfo.SpawnPlayer inner owner, after actual Scene2d eligibility, slot-0
   template presence, receiver key/readiness gate, and spawn position. Outer owner broadcasts PlayerInfo
   #17-equivalent only on COMPLETE. INCOMPLETE may contain adopted actors and
   already-fired callbacks: retain actual identities; don't retry/roll back. */
MarvelSpawnStatus marvel_spawn_participant(const MarvelSpawnRequest *request,
                                          const MarvelSpawnOps *ops);

typedef enum {
    MARVEL_SPAWN_OBS_UNAVAILABLE,
    MARVEL_SPAWN_OBS_FALSE,
    MARVEL_SPAWN_OBS_TRUE
} MarvelSpawnObserved;

typedef enum {
    MARVEL_SPAWN_ATTEMPT_UNAVAILABLE,
    MARVEL_SPAWN_ATTEMPT_UNCHANGED,
    MARVEL_SPAWN_ATTEMPT_SET
} MarvelSpawnAttemptDecision;

/* Set-only AttemptedToSpawnPlayer decision for the owning Scene, after
   its real SpawnPlayers visits and before removed-body cleanup. The
   provider supplies the actual outer SpawnPlayer success OR, not an
   inner pair status, and the actual Scene participant-key dictionary
   (an existing empty body-list key still counts). The dictionary input
   is unnecessary when successful is genuinely true. No scene read,
   reset or native publication in this source decision. */
static inline MarvelSpawnAttemptDecision marvel_spawn_attempt_latch_decision(
    MarvelSpawnObserved initialized,MarvelSpawnObserved spawner_enabled,
    MarvelSpawnObserved successful,MarvelSpawnObserved dictionary_nonempty)
{
    if (initialized==MARVEL_SPAWN_OBS_FALSE)
        return MARVEL_SPAWN_ATTEMPT_UNCHANGED;
    if (initialized!=MARVEL_SPAWN_OBS_TRUE)
        return MARVEL_SPAWN_ATTEMPT_UNAVAILABLE;
    if (spawner_enabled==MARVEL_SPAWN_OBS_FALSE)
        return MARVEL_SPAWN_ATTEMPT_UNCHANGED;
    if (spawner_enabled!=MARVEL_SPAWN_OBS_TRUE)
        return MARVEL_SPAWN_ATTEMPT_UNAVAILABLE;
    if (successful==MARVEL_SPAWN_OBS_TRUE)
        return MARVEL_SPAWN_ATTEMPT_SET;
    if (successful!=MARVEL_SPAWN_OBS_FALSE)
        return MARVEL_SPAWN_ATTEMPT_UNAVAILABLE;
    if (dictionary_nonempty==MARVEL_SPAWN_OBS_TRUE)
        return MARVEL_SPAWN_ATTEMPT_SET;
    return dictionary_nonempty==MARVEL_SPAWN_OBS_FALSE ? MARVEL_SPAWN_ATTEMPT_UNCHANGED :
                                                        MARVEL_SPAWN_ATTEMPT_UNAVAILABLE;
}

#endif

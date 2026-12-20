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
    bool (*set_raw_active)(void *, MarvelSceneIdentity, bool);
} MarvelSpawnOps;

typedef enum {
    MARVEL_SPAWN_COMPLETE,
    MARVEL_SPAWN_NOT_ADMITTED,
    MARVEL_SPAWN_INCOMPLETE
} MarvelSpawnStatus;

/* GameInfo.SpawnPlayer inner owner, after actual Scene2d eligibility, slot-0
   template presence, and spawn position. Outer owner broadcasts PlayerInfo
   #17-equivalent only on COMPLETE. INCOMPLETE may contain adopted actors and
   already-fired callbacks: retain actual identities; don't retry/roll back. */
MarvelSpawnStatus marvel_spawn_participant(MarvelSceneParticipants *registry,
                                          const MarvelSpawnRequest *request, const MarvelSpawnOps *ops);

#endif

#ifndef MARVEL_SCENE_IDENTITY_H
#define MARVEL_SCENE_IDENTITY_H
#include "scene.h"
#include "marvel_scene_participants.h"
#include "marvel_fixed_hero_slot.h"

typedef struct MarvelSceneIdentitySlot {
    SceneObject *body; /* borrowed from the native Scene object list */
    uint64_t owner_lifetime;
    MarvelSceneIdentity id; /* explicit registration handle, not a pointer or native list offset */
} MarvelSceneIdentitySlot;

typedef struct MarvelSceneIdentityOwner {
    void *ctx;
    const Scene *scene;
    MarvelSceneIdentitySlot *slots;
    size_t capacity;
    /* Monotonic counter retained by product owner across scene recreation.
     * Start zero, never use a reset-cleared per-scene value. */
    uint64_t *serial;
    /* Must use the real allocator/lifecycle registration; never dereference
     * an unproved address when answering whether it is still registered. */
    bool (*read_lifetime)(void *,const Scene *,const SceneObject *,uint64_t *);
} MarvelSceneIdentityOwner;

/* Bind after native object admission, before virtual SpawnIn. The caller
 * zero-initializes real writable slot storage and retains the Scene, owner,
 * slots, serial and proven body incarnation across the lifetime callback.
 * Native admission and binding storage are rechecked after the visit. Failure
 * does not allocate or publish a proxy; out is disjoint from owner storage. */
bool marvel_scene_identity_bind(MarvelSceneIdentityOwner *,SceneObject *,MarvelSceneIdentity *);
/* Keep the owner, scene and slot backing retained through the callback;
 * callback success must pin the reported body/lifetime through the rest
 * of this synchronous query. Revalidates the captured row and current
 * native index; changing/replacing a row never returns another body.
 * On failure, no output is published and there is no second lookup. */
bool marvel_scene_identity_resolve(const MarvelSceneIdentityOwner *,MarvelSceneIdentity,SceneObject **);
/* Exact lifetime token protects a newer registration if an old teardown is
 * delivered after address reuse. Only native lifecycle, not seat swap, retires it. */
bool marvel_scene_identity_retire(MarvelSceneIdentityOwner *,SceneObject *,uint64_t owner_lifetime);
/* For the genuine reason-6 reserve validation only. Caller supplies the
 * independently current Scene, its retained participant table and native
 * lifetime owner, all in the same identity namespace as these bindings.
 * Keep the Scene, table and both bodies pinned through resource reads.
 * This checks identity, not readiness, selection, energy or activation. */
bool marvel_scene_matches_team_special_reserve(const Scene *,const MarvelSceneParticipants *,
    const MarvelSceneIdentityOwner *,const MarvelFixedHeroBinding *initiator,
    const MarvelFixedHeroBinding *reserve);
#endif

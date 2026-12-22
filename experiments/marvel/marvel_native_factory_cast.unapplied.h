#ifndef MARVEL_NATIVE_FACTORY_CAST_UNAPPLIED_H
#define MARVEL_NATIVE_FACTORY_CAST_UNAPPLIED_H
#include <stddef.h>
#include <stdint.h>
#include "cutscene.h"

typedef enum {
    MARVEL_CAST_UNAVAILABLE = 0,
    MARVEL_CAST_KNOWN_NULL,
    MARVEL_CAST_BOUND
} MarvelCastState;

typedef struct {
    SceneObject* object;              /* existing factory storage, never owned here */
    Scene* scene;
    const LvlObject* row;             /* exact row of authenticated Level blob */
    ObjectKind native_kind;
} MarvelFactoryObservation;

static inline bool marvel_live_member(const Scene* s, const SceneObject* o)
{
    if (!s || !o || s->objectCount < 0 || s->objectCount > SCENE_MAX_OBJECTS)
        return false;
    const int i = o->index;
    return i >= 0 && i < s->objectCount && s->objects[i] == o;
}

/* Call only at the exact constructor branch, for authenticated unique plan slots. */
static inline bool marvel_observe_factory_append(
    MarvelFactoryObservation* out, Scene* s, int previous_count,
    const LvlObject* row, SceneObject* actual, ObjectKind expected_native_kind)
{
    if (!out) return false;
    *out = (MarvelFactoryObservation){0};
    if (!s || !row || !actual || previous_count < 0 ||
        previous_count >= SCENE_MAX_OBJECTS || s->objectCount != previous_count + 1 ||
        !marvel_live_member(s, actual) || actual->index != previous_count ||
        actual->kind != expected_native_kind || actual->name != row->name ||
        !actual->initialized || actual->pooled || actual->transient)
        return false;
    for (int i = 0; i < previous_count; ++i)
        if (s->objects[i] == actual) return false;  /* actual reused constructor storage */
    *out = (MarvelFactoryObservation){ actual, s, row, expected_native_kind };
    return true;
}

typedef struct {
    uint64_t level_generation;        /* nonzero, issued by actual active Level owner */
    const CutscenePlayer* controller; /* exact materialized controller; store only after admitted */
    const CutsceneCast* slot;       /* actual bound slot, not just a shared row */
    size_t cast_ordinal;              /* exact emitted ordinal within this controller */
    const LvlCutsceneCast* cast_row;  /* exact existing cp->casts[j].data, from accepted ordinal */
    const Scene* scene;
    MarvelCastState state;
    MarvelFactoryObservation actor;  /* zero for authenticated KnownNull */
} MarvelCastReceipt;

/* Caller first proves current generation/owner/point-in-time cast membership
   corresponds to source-observed ordinary binding. For reused rooms, it must
   own the live resolution epoch too; no lifetime inferred here.
   current_cast_span is the independently known exact initialized count
   of both current cp->casts and cp->castData spans; don't derive storage
   authority from the embedded castCount. Keep controller, spans and
   metadata live and stable across this synchronous borrow. The ordinal
   comparison only checks structure, not source cast identity or lifetime.
   target is disjoint caller-owned storage. UNAVAILABLE never writes it;
   only an authenticated KNOWN_NULL publishes NULL. The borrow must not
   overwrite the actual cast slot or its receipt's actor pointer. */
static inline MarvelCastState marvel_borrow_existing_cast(
    const MarvelCastReceipt* r, uint64_t current_generation,
    const CutscenePlayer* cp, size_t current_cast_span,
    const CutsceneCast* actual, SceneObject** target)
{
    if (!target) return MARVEL_CAST_UNAVAILABLE;
    if (!r || !current_generation || r->level_generation != current_generation ||
        !cp || !actual || actual != r->slot || r->controller != cp || r->scene != cp->scene ||
        !cp->cs || !cp->casts || !cp->castData || cp->cs->castCount <= 0 ||
        current_cast_span != (size_t)cp->cs->castCount ||
        current_cast_span > SIZE_MAX / sizeof(*cp->casts) ||
        current_cast_span > SIZE_MAX / sizeof(*cp->castData) ||
        r->cast_ordinal >= current_cast_span)
        return MARVEL_CAST_UNAVAILABLE;
    if (actual != &cp->casts[r->cast_ordinal] ||
        r->cast_row != &cp->castData[r->cast_ordinal] || actual->data != r->cast_row ||
        actual->data->kind != CS_CAST_GAMEOBJECT || !marvel_live_member(r->scene, &cp->proxy.obj))
        return MARVEL_CAST_UNAVAILABLE;
    if ((const void*)target == (const void*)&actual->obj ||
        (const void*)target == (const void*)&r->actor.object)
        return MARVEL_CAST_UNAVAILABLE;
    if (r->state == MARVEL_CAST_KNOWN_NULL && !r->actor.object &&
        !r->actor.row && !r->actor.scene) {
        *target = NULL;
        return MARVEL_CAST_KNOWN_NULL;
    }
    if (r->state != MARVEL_CAST_BOUND || !r->actor.row || r->actor.scene != r->scene)
        return MARVEL_CAST_UNAVAILABLE;
    SceneObject* o = r->actor.object;
    if (!marvel_live_member(r->scene, o) || o->kind != r->actor.native_kind ||
        o->name != r->actor.row->name || !o->initialized || o->pooled || o->transient)
        return MARVEL_CAST_UNAVAILABLE;
    *target = o;
    return MARVEL_CAST_BOUND;
}
#endif

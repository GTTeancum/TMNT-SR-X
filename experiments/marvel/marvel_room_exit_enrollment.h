#ifndef MARVEL_ROOM_EXIT_ENROLLMENT_H
#define MARVEL_ROOM_EXIT_ENROLLMENT_H
#include "marvel_room_exit_issuer.h"

typedef struct {
    MarvelSceneIdentity source_scene; /* authenticated source Scene occurrence */
    uint32_t source_ordinal, room_ordinal, object_ordinal, payload_ordinal;
    const Scene *scene;               /* receiving native Scene at actual levelLoad append */
    const SceneObject *address;       /* equality key only; never dereference before resolve */
    MarvelSceneIdentity door;         /* allocator-backed exact enrollment */
} MarvelRoomExitEnrollment;

/* One accepted load transaction. The caller owns both the buffer and Level
 * storage. A nonzero generation comes from the actual Level owner; never
 * reuse it after retirement or manufacture it from a pointer. */
typedef struct {
    const void *level;
    uint64_t level_generation;
    uint32_t room_count, object_count, payload_count;
    MarvelRoomExitEnrollment *rows;
    size_t count, capacity;
    bool published; /* only after final successful load/reserve */
} MarvelRoomExitEnrollments;

static inline bool marvel_room_exit_enrollments_bounded(const MarvelRoomExitEnrollments *v)
{
    return v && v->level && v->level_generation && v->room_count &&
        v->count <= v->capacity && v->count <= v->payload_count &&
        (!v->count || v->rows);
}

static inline bool marvel_room_exit_enrollment_valid(const MarvelRoomExitEnrollments *v,
                                                      const MarvelRoomExitEnrollment *row)
{
    return row && row->source_scene && row->scene && row->address && row->door &&
        row->room_ordinal < v->room_count && row->object_ordinal < v->object_count &&
        row->payload_ordinal < v->payload_count;
}

/* At the actual loader enrollment callback only. Caller must already have
 * joined source occurrence and actual writer append to the validated Level
 * tables and bound this live object. No prospective or fallback row. */
static inline bool marvel_room_exit_stage_enrollment(MarvelRoomExitEnrollments *v,
    const MarvelRoomExitEnrollment *row)
{
    if (!marvel_room_exit_enrollments_bounded(v) || v->published || !v->rows ||
        v->count >= v->capacity || v->count >= v->payload_count ||
        !marvel_room_exit_enrollment_valid(v,row))
        return false;
    for (size_t i = 0; i < v->count; ++i) {
        const MarvelRoomExitEnrollment *old = &v->rows[i];
        if ((old->source_scene == row->source_scene && old->source_ordinal == row->source_ordinal) ||
            old->object_ordinal == row->object_ordinal ||
            old->payload_ordinal == row->payload_ordinal ||
            old->address == row->address || (old->scene == row->scene && old->door == row->door))
            return false;
    }
    v->rows[v->count++] = *row;
    return true;
}

/* Read-only sender admission; live values come from the current Stage and
 * focus owner, independently of this staged record. The caller must keep
 * this owner and issuer valid through the entire synchronous native call.
 * No request-field reads, generation writes, or implicit enrollment. */
static inline bool marvel_room_exit_admit_live_enrollment(const MarvelRoomExitEnrollments *v,
    const void *live_level, uint64_t live_level_generation, uint32_t live_room_ordinal,
    const Scene *active_scene, uint64_t active_room_generation,
    const MarvelSceneIdentityOwner *identity, const SceneObject *sender, MarvelRoomExitIssuer *out)
{
    if (!marvel_room_exit_enrollments_bounded(v) || !v->published ||
        v->level != live_level || v->level_generation != live_level_generation ||
        live_room_ordinal >= v->room_count || !active_scene || !sender || !out)
        return false;
    const MarvelRoomExitEnrollment *found = NULL;
    for (size_t i = 0; i < v->count; ++i) {
        const MarvelRoomExitEnrollment *row = &v->rows[i];
        if (row->address != sender)
            continue;
        if (found || !marvel_room_exit_enrollment_valid(v,row) ||
            row->scene != active_scene || row->room_ordinal != live_room_ordinal)
            return false;
        found = row;
    }
    return found && marvel_room_exit_capture_issuer(identity,active_scene,active_room_generation,
                                                     sender,found->door,out);
}
#endif

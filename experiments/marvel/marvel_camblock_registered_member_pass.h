#ifndef MARVEL_CAMBLOCK_REGISTERED_MEMBER_PASS_H
#define MARVEL_CAMBLOCK_REGISTERED_MEMBER_PASS_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_CAMBLOCK_REGISTERED_PASS_UNAVAILABLE,
    MARVEL_CAMBLOCK_REGISTERED_PASS_INCOMPLETE,
    MARVEL_CAMBLOCK_REGISTERED_PASS_COMPLETE
} MarvelCamBlockRegisteredPassResult;

typedef struct {
    void *ctx;
    /* Original member append to the actual current CameraBlock wave. */
    bool (*append_actual_member)(void *, uint64_t member);
    /* Observe the actual live wave/actor StartActive suppression after
     * append; preserve the original operand evaluation. */
    bool (*read_original_retain_only)(void *, uint64_t member, bool *);
    /* Original authority/invariant-qualified Reset/activate/enqueue
     * branch. Provider keeps the true owner, exact gates and effects;
     * a normal nonauthoritative no-op is not an error. No send here. */
    bool (*reset_activate_enqueue_if_original_admitted)(void *, uint64_t member);
} MarvelCamBlockRegisteredPassOps;

/* One actual registered non-instanced member of InternalStartWave's
 * first pass only. All callbacks target the same retained member and
 * wave; no copied flag obtained before append. A retained-only member
 * cannot enter the activation/enqueue branch. No Pose/visibility-based
 * admission, second-loop PostReset/message, or scheduler change.
 * INCOMPLETE can follow an append and must not be replayed. */
static inline MarvelCamBlockRegisteredPassResult marvel_camblock_visit_registered_member(
    const MarvelCamBlockRegisteredPassOps *ops, uint64_t member)
{
    bool retain_only;
    if (!ops || !member || !ops->append_actual_member || !ops->read_original_retain_only)
        return MARVEL_CAMBLOCK_REGISTERED_PASS_UNAVAILABLE;
    if (!ops->append_actual_member(ops->ctx, member) ||
        !ops->read_original_retain_only(ops->ctx, member, &retain_only))
        return MARVEL_CAMBLOCK_REGISTERED_PASS_INCOMPLETE;
    if (retain_only)
        return MARVEL_CAMBLOCK_REGISTERED_PASS_COMPLETE;
    if (!ops->reset_activate_enqueue_if_original_admitted ||
        !ops->reset_activate_enqueue_if_original_admitted(ops->ctx, member))
        return MARVEL_CAMBLOCK_REGISTERED_PASS_INCOMPLETE;
    return MARVEL_CAMBLOCK_REGISTERED_PASS_COMPLETE;
}

#endif

#ifndef MARVEL_BREAKABLE_SPAWNER_RELEASE_H
#define MARVEL_BREAKABLE_SPAWNER_RELEASE_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_SPAWNER_RELEASE_UNAVAILABLE,
    MARVEL_SPAWNER_RELEASE_INCOMPLETE,
    MARVEL_SPAWNER_RELEASE_COMPLETE
} MarvelSpawnerReleaseResult;

typedef struct {
    void *ctx;
    /* Genuine authoritative typed #48 local broadcast through its real
     * order, not a direct objective callback or new event ID mapping.
     * The live operands are available to the original provider; this leaf
     * does not claim which is the actual sender or payload. */
    bool (*publish_actual_release)(void *, uint64_t spawner, uint64_t child);
    bool (*append_selected_child)(void *, uint64_t spawner, uint64_t child);
    /* Original SpawnAllOnce branch and actual applicable GUID write,
     * including genuine no-write completion; no synthetic GUID. */
    bool (*record_spawn_all_once_if_applicable)(void *, uint64_t spawner, uint64_t child);
    bool (*reset_child)(void *, uint64_t child);
    bool (*post_reset_child)(void *, uint64_t child);
    bool (*activate_child)(void *, uint64_t child);
    /* Original targeted #36, not a duplicate global release. Provider
     * uses the actual payload and receiver contract. */
    bool (*send_original_child_message)(void *, uint64_t spawner, uint64_t child);
} MarvelSpawnerReleaseOps;

/* Positive actual authoritative #123 typed selected-child visit only.
 * Actual Spawner/child and relevant owner state stay retained through
 * all synchronous operations. Earlier allocation/animation, different
 * authority branches and later outer camera-block enrollment are not
 * performed here; no slot policy/transport. Incomplete may follow
 * effects, including a real broadcast, and is not replayable. */
static inline MarvelSpawnerReleaseResult marvel_breakable_spawner_release_selected(
    const MarvelSpawnerReleaseOps *ops, uint64_t actual_spawner, uint64_t actual_child)
{
    if (!ops || !actual_spawner || !actual_child || !ops->publish_actual_release ||
        !ops->append_selected_child || !ops->record_spawn_all_once_if_applicable ||
        !ops->reset_child || !ops->post_reset_child || !ops->activate_child ||
        !ops->send_original_child_message)
        return MARVEL_SPAWNER_RELEASE_UNAVAILABLE;
    if (!ops->publish_actual_release(ops->ctx, actual_spawner, actual_child) ||
        !ops->append_selected_child(ops->ctx, actual_spawner, actual_child) ||
        !ops->record_spawn_all_once_if_applicable(ops->ctx, actual_spawner, actual_child) ||
        !ops->reset_child(ops->ctx, actual_child) ||
        !ops->post_reset_child(ops->ctx, actual_child) ||
        !ops->activate_child(ops->ctx, actual_child) ||
        !ops->send_original_child_message(ops->ctx, actual_spawner, actual_child))
        return MARVEL_SPAWNER_RELEASE_INCOMPLETE;
    return MARVEL_SPAWNER_RELEASE_COMPLETE;
}

#endif

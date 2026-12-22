#ifndef MARVEL_LEVEL_PRODUCT_LAUNCH_ADMISSION_H
#define MARVEL_LEVEL_PRODUCT_LAUNCH_ADMISSION_H

#include "level-packaged-stage-selection.h"
#include "marvel_native_level_key.h"

struct Scene;

/* Caller-owned adapter for the existing opt-in gameRunParty admission hooks.
 * No Level/Stage allocation, fake catalog, or gameplay owner is installed.
 * The product pins one authenticated receipt and its expected artifact
 * leases, and supplies actual selected StageData and renderer/scene owners.
 * All callbacks are synchronous on the native owner thread, non-reentrant. */
typedef struct MarvelProductLevelLaunch {
    void *owner;
    const MarvelPackagedLevelSelection *package;
    const MarvelLevelSelectionOwner *origins;
    MarvelLevelStageAdmission *admission; /* the package's per-attempt instance */
    bool (*read_selected_stage)(void *, const char *actual_stage_path,
                               bool story, uint64_t *stage_data);
    /* Use the native owner's adoption proof for this opaque Level and
     * actual initial Scene; never copy or guess private Level layout.
     * False never leaves a partially published owner. This callback is
     * too late to supply dependencies used during earlier native Reset. */
    bool (*publish_live)(void *, const void *level, const struct Scene *,
                         const void *decoded, size_t decoded_size);
    /* Stop provisional/active product consumers before native teardown. */
    void (*revoke_live)(void *);
    size_t rooms_seen;
    enum {
        MARVEL_PRODUCT_LEVEL_IDLE = 0, MARVEL_PRODUCT_LEVEL_CHECKING,
        MARVEL_PRODUCT_LEVEL_KEY, MARVEL_PRODUCT_LEVEL_DECODED,
        MARVEL_PRODUCT_LEVEL_CLOSED, MARVEL_PRODUCT_LEVEL_PUBLISHED
    } phase;
} MarvelProductLevelLaunch;

/* Reuse native's separate writable base and selected key buffers.
 * Caller keeps both actual output spans separate from the launch state,
 * owner inputs and retained receipt; numeric comparison here cannot prove
 * allocation or lifetime. The two writes must not overwrite each other. */
static inline bool marvel_product_level_select_keys(void *opaque, const char *chosen_stage,
    bool story, char *base, size_t base_capacity, char *selected, size_t selected_capacity)
{
    MarvelProductLevelLaunch *p = opaque;
    MarvelNativeLevelKey keys;
    uint64_t stage = 0;
    if (!p || p->phase != MARVEL_PRODUCT_LEVEL_IDLE || !p->package ||
        !p->admission || p->package->admission != p->admission ||
        p->admission->admitted || !p->read_selected_stage ||
        !p->publish_live || !p->revoke_live || !base || !selected ||
        base_capacity < sizeof keys.base || selected_capacity < sizeof keys.selected ||
        !marvel_level_stage_disjoint(base, sizeof keys.base, selected, sizeof keys.selected))
        return false;

    p->phase = MARVEL_PRODUCT_LEVEL_CHECKING;
    p->rooms_seen = 0;
    if (!chosen_stage || !p->read_selected_stage(p->owner, chosen_stage, story, &stage) ||
        !marvel_packaged_level_matches_stage(p->origins, p->package, stage, story) ||
        !marvel_native_level_key(chosen_stage, story,
            p->admission->expected_level.selected_path, &keys))
        return false;

    memcpy(base, keys.base, sizeof keys.base);
    memcpy(selected, keys.selected, sizeof keys.selected);
    p->phase = MARVEL_PRODUCT_LEVEL_KEY;
    return true;
}

static inline bool marvel_product_level_admit_decoded(void *opaque, const char *path,
    const void *decoded, size_t size)
{
    MarvelProductLevelLaunch *p = opaque;
    if (!p || p->phase != MARVEL_PRODUCT_LEVEL_KEY)
        return false;
    p->phase = MARVEL_PRODUCT_LEVEL_CHECKING;
    if (!marvel_level_stage_admit_level(p->admission, path, decoded, size))
        return false;
    p->phase = MARVEL_PRODUCT_LEVEL_DECODED;
    return true;
}

static inline bool marvel_product_level_admit_stage(void *opaque, const void *decoded,
    size_t decoded_size, unsigned room, const char *path, const void *stage, size_t stage_size)
{
    MarvelProductLevelLaunch *p = opaque;
    if (!p || p->phase != MARVEL_PRODUCT_LEVEL_DECODED)
        return false;
    if (room != p->rooms_seen ||
        !marvel_level_stage_admit_room(p->admission, decoded, decoded_size, room, path,
                                      stage, stage_size)) {
        p->phase = MARVEL_PRODUCT_LEVEL_CHECKING;
        return false;
    }
    ++p->rooms_seen;
    return true;
}

static inline bool marvel_product_level_publish(void *opaque, const void *level,
    const struct Scene *initial_scene, const void *adopted_bytes, size_t adopted_size)
{
    MarvelProductLevelLaunch *p = opaque;
    if (!p || p->phase != MARVEL_PRODUCT_LEVEL_DECODED)
        return false;
    p->phase = MARVEL_PRODUCT_LEVEL_CHECKING;
    if (!level || !initial_scene || !adopted_bytes ||
        adopted_bytes != p->admission->admitted || adopted_size != p->admission->admitted_size ||
        p->rooms_seen != p->admission->expected_room_count ||
        !p->publish_live(p->owner, level, initial_scene, adopted_bytes, adopted_size))
        return false;
    p->phase = MARVEL_PRODUCT_LEVEL_PUBLISHED;
    return true;
}

static inline void marvel_product_level_revoke(void *opaque)
{
    MarvelProductLevelLaunch *p = opaque;
    if (!p || p->phase == MARVEL_PRODUCT_LEVEL_IDLE || p->phase == MARVEL_PRODUCT_LEVEL_CLOSED)
        return;
    p->phase = MARVEL_PRODUCT_LEVEL_CLOSED;
    p->revoke_live(p->owner);
    marvel_level_stage_revoke(p->admission);
    p->rooms_seen = 0;
    p->phase = MARVEL_PRODUCT_LEVEL_IDLE;
}

#endif

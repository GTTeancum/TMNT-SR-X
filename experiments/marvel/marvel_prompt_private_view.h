#ifndef MARVEL_PROMPT_PRIVATE_VIEW_H
#define MARVEL_PROMPT_PRIVATE_VIEW_H
/* Xbox-only, render thread. Never register this sheet owner in gSheetSets. */
#include "anim.h"
#include "pal.h"

typedef struct {
    void *ctx;
    /* Acquire the actual accepted metadata owner's lifetime, not a cache lookup or
       a momentary borrow. This pins all metadata used by animFreeSheets. */
    bool (*retain)(void *, const AnimSet *, uint64_t *);
    void (*release)(void *, uint64_t);
    /* Revoke only receipt identities for this view; do not free any backing. */
    void (*revoke_installs)(void *, const AnimSet *);
    /* For private draw only: revalidate this exact parent's current pin
     * and return its verifier-approved resident extent, without reentry. */
    bool (*read_retained_extent)(void *, const AnimSet *, uint64_t, size_t *);
} MarvelPromptPrivateViewOps;

typedef struct {
    AnimSet view;
    const AnimSet *retained_data;
    MarvelPromptPrivateViewOps ops;
    uint64_t metadata_lease;
    bool opened;
} MarvelPromptPrivateView;

/* Pass caller-owned zero-initialized storage that stays at the same address
 * through close. The supplied data must already be the accepted prompt
 * TANM. Only exclusive verified installs may fill the resulting sheets. */
static inline bool marvel_prompt_private_view_open(MarvelPromptPrivateView *out,
    const AnimSet *data, int palette_row, const MarvelPromptPrivateViewOps *ops)
{
    if (!out || out->opened || out->metadata_lease || !data || !ops ||
        !ops->retain || !ops->release || !ops->revoke_installs)
        return false;

    uint64_t pin = 0;
    if (!ops->retain(ops->ctx,data,&pin) || !pin)
        return false;
    /* The successful retain makes it safe to touch the native metadata. */
    AnimSet candidate = {0};
    if (!data->hdr || data->sheets || data->sheetState ||
        !animLoadSheets(&candidate,data,palette_row)) {
        ops->release(ops->ctx,pin);
        return false;
    }
    *out = (MarvelPromptPrivateView){
        .view=candidate,.retained_data=data,.ops=*ops,.metadata_lease=pin,.opened=true
    };
    return true;
}

static inline void marvel_prompt_private_view_close(MarvelPromptPrivateView *owner)
{
    if (!owner || !owner->opened) return;
    const MarvelPromptPrivateViewOps ops = owner->ops;
    const uint64_t pin = owner->metadata_lease;
    owner->opened = false; /* deny new draws before draining queued ones */
    ops.revoke_installs(ops.ctx,&owner->view);
    C2D_Flush();
    palEnd(); /* also clear Xbox's retained palette key before data release */
    animFreeSheets(&owner->view);
    *owner = (MarvelPromptPrivateView){0};
    ops.release(ops.ctx,pin);
}
#endif

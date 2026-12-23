#ifndef MARVEL_NY_NATIVE_CONTEXT_OWNER_H
#define MARVEL_NY_NATIVE_CONTEXT_OWNER_H
#include "cooked_story_stage01.h"

typedef enum MarvelNYNativeContextKind {
    MARVEL_NY_NATIVE_CHARACTER_SELECT,
    MARVEL_NY_NATIVE_ILLUSTRATION,
    MARVEL_NY_NATIVE_STAGE
} MarvelNYNativeContextKind;
typedef struct MarvelNYNativeCurrentContext {
    MarvelNYNativeContextKind kind;
    MarvelStage01Id actual_context;
} MarvelNYNativeCurrentContext;
typedef struct MarvelNYNativeContextOps {
    void *ctx;
    /* Real current native product/frontend registry, not a queued ID. */
    bool (*read_active)(void *,MarvelNYNativeCurrentContext *);
    /* Existing owned original AudioManager fade; invoked exactly for the
     * actual original switch request's fadeOutMusic branch. */
    bool (*fade_original_music)(void *,float duration);
    /* Real context manager switch at the reached black-frame edge:
     * Uninit old, install actual destination context in owner registry.
     * The destination's Init/Reset visit follows through reached_entry. */
    bool (*switch_active)(void *,const MarvelNYNativeCurrentContext *old,
        MarvelNYNativeContextKind target,MarvelStage01Id ticket);
    /* Reached actual new context entry, with the owner already recognizing
     * its live context/ticket. This executes real source Init/Reset
     * (illustration or Stage launch) once, never a queued-only callback. */
    bool (*reached_entry)(void *,MarvelNYNativeContextKind,MarvelStage01Id ticket,
        MarvelStage01Id actual_context);
} MarvelNYNativeContextOps;
typedef struct MarvelNYNativeContextOwner {
    const MarvelNYNativeContextOps *ops;
    MarvelNYStoryStartup *story;
    uint64_t *serial;
    MarvelNYNativeCurrentContext current;
    MarvelStage01Id entered_ticket,pending_ticket;
    MarvelNYNativeContextKind pending_target;
    bool pending,live,failed,ticking;
} MarvelNYNativeContextOwner;

/* Attach only to actual registered current CharacterSelect context in
 * real product frontend. Own native ContextFade exclusively until retire.
 * This does not select/create a participant, confirm or fabricate a context. */
bool marvel_ny_native_context_attach(MarvelNYNativeContextOwner *,
    MarvelNYStoryStartup *,const MarvelNYNativeContextOps *,uint64_t *durable_serial);
/* Adapters in actual composite MarvelNYStoryOps request_context and
 * owns_entered_context callbacks. The accepted ticket is a real pending
 * native fade transaction, never an entered-context claim. */
bool marvel_ny_native_context_request(MarvelNYNativeContextOwner *,
    const MarvelNYStorySwitch *,MarvelStage01Id *);
bool marvel_ny_native_context_owns(const MarvelNYNativeContextOwner *,
    MarvelNYStoryContext,MarvelStage01Id ticket,MarvelStage01Id context);
/* Tick at actual native ContextManager pre-visit, using actual frame dt,
 * not a fabricated elapsed time. True switched means reached real source
 * native context entry (old context no longer ticks in this frame). */
bool marvel_ny_native_context_tick(MarvelNYNativeContextOwner *,float dt,bool *switched);
/* Owner must retire before actual source context ownership is destroyed. */
void marvel_ny_native_context_retire(MarvelNYNativeContextOwner *);
#endif

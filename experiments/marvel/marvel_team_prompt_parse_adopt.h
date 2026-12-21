#ifndef MARVEL_TEAM_PROMPT_PARSE_ADOPT_H
#define MARVEL_TEAM_PROMPT_PARSE_ADOPT_H

#include "marvel_team_prompt_parse_bounds.h"
#include "marvel_team_special_prompt_overlay.h"
#include <stdlib.h>

/* Product-only metadata boundary, independent of the stock DataSet cache.
 * Caller already proved the effective winner and the source-to-native
 * row mapping including loop configuration. Supply an exclusive, free-
 * compatible buffer and exact accepted extent, plus empty stable storage.
 * Invalid output storage is not a transfer. Once accepted, this consumes
 * the buffer whether or not it successfully installs the metadata.
 * Close with animDataFree after all dependent Animators/views are retired.
 * This deliberately does not mint a stock PackBorrow or load sheet data. */
static inline bool marvel_team_prompt_parse_adopt(AnimSet *out, void *blob, size_t size,
    uint32_t verified_clip_count, int32_t teamattack1, int32_t teamattack2)
{
    if (!out || out->blob || out->hdr || !blob)
        return false;
    if (!marvel_team_prompt_parse_bounds(blob,size)) {
        free(blob);
        return false;
    }
    AnimSet candidate;
    if (!animDataParse(&candidate,blob,size))
        return false; /* parser owns the failed buffer */
    if (!marvel_team_prompt_exact_schedule(&candidate,verified_clip_count,teamattack1,teamattack2)) {
        animDataFree(&candidate);
        return false;
    }
    *out = candidate;
    return true;
}


/* Private dedicated Player prompt only. The Player must own these cells
 * and retain the admitted AnimSet before and throughout any Animator use.
 * Color RGB is white on this overlay; alpha, texture and palette are owner
 * fields, not properties of the native Animator. No sheets or event
 * callbacks are installed here. */
static inline bool marvel_team_prompt_init_adopted(Animator *prompt, const AnimSet *set,
    uint32_t verified_clip_count, int32_t teamattack1, int32_t teamattack2,
    uint8_t *alpha, uint16_t *variant, int *palette_row)
{
    if (!prompt || prompt->set || !alpha || !variant || !palette_row ||
        !marvel_team_prompt_exact_schedule(set,verified_clip_count,teamattack1,teamattack2))
        return false;
    animatorInit(prompt,set);
    /* Retail marks entry into clip zero, then SetAnimationData leaves a
     * zero delay. Safe to set the latch directly on this message-free set. */
    prompt->justChangedFrame = true;
    prompt->delay = 0.0f;
    *alpha = UINT8_MAX;
    *variant = 0;
    *palette_row = 0;
    return true;
}

/* At the genuine Player Reset site only, while the same dedicated Animator
 * and metadata remain alive. Reset the current clip silently; do not
 * rebind to the startup clip, hide it or simulate a first tick. */
static inline bool marvel_team_prompt_reset_adopted(Animator *prompt, const AnimSet *set,
    uint32_t verified_clip_count, int32_t teamattack1, int32_t teamattack2,
    uint8_t *alpha, uint16_t *variant, int *palette_row)
{
    if (!prompt || !set || prompt->set != set || !alpha || !variant || !palette_row ||
        !marvel_team_prompt_exact_schedule(set,verified_clip_count,teamattack1,teamattack2) ||
        !marvel_team_prompt_clip_ok(set,prompt->anim))
        return false;
    animatorReset(prompt);
    *alpha = UINT8_MAX;
    *variant = 0;
    *palette_row = 0;
    return true;
}

static inline MarvelTeamPromptTickResult marvel_team_prompt_admit_adopted_animator(
    const Animator *prompt, const AnimSet *set, uint32_t verified_clip_count,
    int32_t teamattack1, int32_t teamattack2)
{
    if (!prompt || !set || prompt->set != set)
        return MARVEL_TEAM_PROMPT_UNBOUND;
    if (!marvel_team_prompt_exact_schedule(set,verified_clip_count,teamattack1,teamattack2) ||
        !marvel_team_prompt_clip_ok(set,prompt->anim) || prompt->frame != 0)
        return MARVEL_TEAM_PROMPT_UNSUPPORTED;
    return MARVEL_TEAM_PROMPT_READY;
}

/* Player-owned private alternative. The caller must prove this is that
 * live Player's dedicated Animator and retain the same adopted metadata
 * throughout the call, with no teardown, rebind or reentry. Availability
 * of texture sheets affects draw only, never the logical prompt clock. */
static inline MarvelTeamPromptTickResult marvel_team_prompt_post_tick_adopted(
    Animator *prompt, const AnimSet *set, uint32_t verified_clip_count,
    int32_t teamattack1, int32_t teamattack2, uint8_t *alpha,
    const MarvelTeamPromptRead *live, const MarvelTeamPromptSettings *settings, float dt)
{
    const MarvelTeamPromptTickResult gate = marvel_team_prompt_post_tick_gate(live);
    if (gate != MARVEL_TEAM_PROMPT_READY) return gate;
    const MarvelTeamPromptTickResult admitted = marvel_team_prompt_admit_adopted_animator(
        prompt,set,verified_clip_count,teamattack1,teamattack2);
    if (admitted != MARVEL_TEAM_PROMPT_READY) return admitted;
    return marvel_team_prompt_step_admitted(prompt,alpha,teamattack1,teamattack2,live,settings,dt);
}
#endif

#ifndef MARVEL_TEAM_PROMPT_PARSE_ADOPT_H
#define MARVEL_TEAM_PROMPT_PARSE_ADOPT_H

#include "marvel_team_prompt_parse_bounds.h"
#include "marvel_team_special_prompt_overlay.h"
#include <stdio.h>
#include <stdlib.h>

enum { MARVEL_PROMPT_STAGED_ANM_LIMIT = 16u << 20 };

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

typedef struct MarvelPromptSelectedAnimation {
    /* Product-issued identities, from the same actual live mount. */
    uint64_t verified_anm_key, mount_epoch, anm_generation, selected_occurrence;
    const uint8_t *requested_key;
    size_t requested_size;
    const char *relative_path;
    size_t path_size, anm_size;
    uint8_t staged_digest[32];
    uint32_t verified_clip_count;
    int32_t teamattack1,teamattack2;
} MarvelPromptSelectedAnimation;

typedef struct MarvelPromptAnimationReadOps {
    void *ctx;
    /* Read the mounted exact staged occurrence for this requested key,
     * including original source clip and loop verification. Not lookup by
     * basename, digest, or root path alone. All views borrow the mount pin. */
    bool (*read_selected)(void *,uint64_t,const uint8_t *,size_t,MarvelPromptSelectedAnimation *);
    /* One acquisition at the authenticated pack-relative path, bounded by
     * the selected extent. Any nonnull result is exclusive and free-
     * compatible, even on failure. Never publish/cache or reopen it. */
    bool (*read_owned)(void *,uint64_t,const MarvelPromptSelectedAnimation *,void **,size_t *);
    bool (*verify_digest)(void *,const uint8_t[32],const void *,size_t);
} MarvelPromptAnimationReadOps;

typedef struct MarvelPromptAnimationImport {
    const AnimSet *set;
    size_t resident_size;
    uint64_t verified_anm_key,mount_epoch,anm_generation,selected_occurrence;
} MarvelPromptAnimationImport;

static inline bool marvel_team_prompt_anm_relative(const char *path,size_t n)
{
    if (!path||n<10||n>255||memcmp(path,"anim/",5)||memcmp(path+n-4,".anm",4))
        return false;
    size_t start=5;
    for (size_t i=5;i<=n;++i) {
        if (i<n && path[i]!='/') {
            const unsigned char c=(unsigned char)path[i];
            if (c<32||c==127||c=='\\'||c==':')
                return false;
            continue;
        }
        const size_t span=i-start;
        if (!span||(span==1&&path[start]=='.')||
            (span==2&&path[start]=='.'&&path[start+1]=='.'))
            return false;
        start=i+1;
    }
    return true;
}

/* Read only from the fresh binary read stream that the actual pinned
 * product mount opened for this exact issued selection. Always consume
 * the stream, including when arguments are rejected. A successful read
 * yields one exclusive malloc/free buffer; no file-size probe, seek,
 * cache, second open, namespace lookup, or verification is done here. */
static inline bool marvel_team_prompt_read_open_stream(FILE *stream,
    const MarvelPromptSelectedAnimation *selected,void **owned,size_t *size)
{
    if (!stream)
        return false;
    if (!selected||!owned||!size||*owned||
        selected->anm_size<sizeof(TanmHeader)||
        selected->anm_size>MARVEL_PROMPT_STAGED_ANM_LIMIT) {
        fclose(stream);
        return false;
    }
    const size_t extent=selected->anm_size;
    void *buffer=malloc(extent);
    bool exact=false;
    if (buffer&&fread(buffer,1,extent,stream)==extent) {
        const int extra=fgetc(stream);
        exact=extra==EOF&&feof(stream)&&!ferror(stream);
    }
    if (fclose(stream)!=0)
        exact=false;
    if (!exact) {
        free(buffer);
        return false;
    }
    *owned=buffer;
    *size=extent;
    return true;
}

/* Caller pins the same actual mount for the whole nonreentrant operation.
 * Import establishes metadata only; the stable owning AnimSet must outlive
 * every dependent Animator/private sheet view. Neither the digest nor
 * this receipt grants mount authority. Output and result are unpublished
 * on failure, with ownership passed to the native parser exactly once. */
static inline bool marvel_team_prompt_import_selected(AnimSet *out,
    const MarvelPromptAnimationReadOps *ops,uint64_t mount_pin,
    const uint8_t *requested_key,size_t requested_size,MarvelPromptAnimationImport *result)
{
    if (!out||out->blob||out->hdr||out->sheets||out->sheetState||!result||
        !ops||!ops->read_selected||!ops->read_owned||!ops->verify_digest||
        !mount_pin||!requested_key||!requested_size)
        return false;
    MarvelPromptSelectedAnimation selected={0};
    if (!ops->read_selected(ops->ctx,mount_pin,requested_key,requested_size,&selected)||
        !selected.verified_anm_key||!selected.mount_epoch||!selected.anm_generation||
        !selected.selected_occurrence||!selected.requested_key||
        selected.requested_size!=requested_size||
        memcmp(requested_key,selected.requested_key,requested_size)||
        !marvel_team_prompt_anm_relative(selected.relative_path,selected.path_size)||
        selected.anm_size<sizeof(TanmHeader)||selected.anm_size>MARVEL_PROMPT_STAGED_ANM_LIMIT)
        return false;

    void *data=NULL;
    size_t size=0;
    if (!ops->read_owned(ops->ctx,mount_pin,&selected,&data,&size)||!data||
        size!=selected.anm_size||
        !ops->verify_digest(ops->ctx,selected.staged_digest,data,size)||
        out->blob||out->hdr||out->sheets||out->sheetState) {
        free(data);
        return false;
    }
    /* parse_adopt consumes the exclusive input on every path from here. */
    if (!marvel_team_prompt_parse_adopt(out,data,size,selected.verified_clip_count,
                                        selected.teamattack1,selected.teamattack2))
        return false;
    *result=(MarvelPromptAnimationImport){
        out,size,selected.verified_anm_key,selected.mount_epoch,selected.anm_generation,
        selected.selected_occurrence
    };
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

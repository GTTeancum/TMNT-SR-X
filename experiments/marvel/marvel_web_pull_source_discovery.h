#ifndef MARVEL_WEB_PULL_SOURCE_DISCOVERY_H
#define MARVEL_WEB_PULL_SOURCE_DISCOVERY_H
#include "animdata.h"
#include "stock_animation_catalog.h"
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    const AnimSet *native_tip_set;       /* existing dataSet result, same authored set */
    uint32_t actual_idle_clip, actual_graze_clip; /* authoritatively mapped after pack/subset */
    const void *source_atlas_schema;     /* verified same set's separate metadata provider */
} MarvelWebPullDiscovered;

typedef struct {
    const char *authored_set_path;      /* typed WebUsingPlayer/GhostRider asset reference */
    const char *authored_idle_id, *authored_graze_id;
    bool actual_can_activate;
} MarvelWebPullAssetDemand;

/* Native profile wrapper resolves canonical path through existing manifest/dataSet,
 * returns true only with the real resolved clip identities. It may provide NULL
 * source_atlas_schema for an ordinary tip-only record; do not enable rope then. */
typedef bool (*MarvelWebPullMetadataBinder)(void *, const MarvelWebPullAssetDemand *, MarvelWebPullDiscovered *);

static inline bool marvel_web_pull_discover_metadata(const MarvelWebPullAssetDemand *owner,
    MarvelWebPullMetadataBinder bind, void *ctx, MarvelWebPullDiscovered *out)
{
    if (!owner || !owner->actual_can_activate || !owner->authored_set_path ||
        !*owner->authored_set_path || !owner->authored_idle_id || !*owner->authored_idle_id ||
        !owner->authored_graze_id || !*owner->authored_graze_id || !bind || !out) return false;
    MarvelWebPullDiscovered staged = {0};
    if (!bind(ctx, owner, &staged) || !staged.native_tip_set || !staged.native_tip_set->hdr ||
        !staged.native_tip_set->anims ||
        staged.actual_idle_clip >= staged.native_tip_set->hdr->animCount ||
        staged.actual_graze_clip >= staged.native_tip_set->hdr->animCount ||
        !staged.native_tip_set->anims[staged.actual_idle_clip].frameCount ||
        !staged.native_tip_set->anims[staged.actual_graze_clip].frameCount) return false;
    *out = staged;
    return true;
}

typedef enum {
    MARVEL_WEB_PULL_TIP_CONTACT_OR_MISS,
    MARVEL_WEB_PULL_TIP_IDLE_REFRESH
} MarvelWebPullTipSourceVisit;

typedef enum {
    MARVEL_WEB_PULL_SAME_TIP_UNQUALIFIED,
    MARVEL_WEB_PULL_SAME_TIP_CALL_SETTER,
    MARVEL_WEB_PULL_SAME_TIP_SKIP_SETTER
} MarvelWebPullSameTipSelection;

/* Decide only the affirmative same-index case on the retained tip. The
 * caller supplies actual source call-site and resolved index (not inferred
 * from these packed names) and pins the discovered set and Animator for
 * this visit. same_authored_clip is positively observed on the original
 * resolved clip identities, never inferred from equal packed ordinals.
 * Never treat UNQUALIFIED as ordinary idle skip or clip zero.
 * No actor/target gates, changed-index behavior, or Animator write here. */
static inline MarvelWebPullSameTipSelection marvel_web_pull_same_tip_selection(
    const MarvelWebPullDiscovered *binding, const Animator *tip,
    int selected_index, bool same_authored_clip, MarvelWebPullTipSourceVisit visit)
{
    if (!binding || !same_authored_clip || binding->actual_idle_clip == binding->actual_graze_clip ||
        !tip || !tip->set || tip->set != binding->native_tip_set ||
        !tip->set->hdr || selected_index < 0 ||
        (uint32_t)selected_index >= tip->set->hdr->animCount ||
        selected_index != tip->anim)
        return MARVEL_WEB_PULL_SAME_TIP_UNQUALIFIED;

    const uint32_t index = (uint32_t)selected_index;
    if (visit == MARVEL_WEB_PULL_TIP_IDLE_REFRESH && index == binding->actual_idle_clip)
        return MARVEL_WEB_PULL_SAME_TIP_SKIP_SETTER;
    if (visit == MARVEL_WEB_PULL_TIP_CONTACT_OR_MISS &&
        (index == binding->actual_idle_clip || index == binding->actual_graze_clip))
        return MARVEL_WEB_PULL_SAME_TIP_CALL_SETTER;
    return MARVEL_WEB_PULL_SAME_TIP_UNQUALIFIED;
}

/* Checks only static clock metadata for a writer-mapped clip in the same
 * accepted authored catalog and actually mounted native set. The caller
 * must prove those owners, bounds and mapping independently. It must also
 * qualify the live forward unit-speed animator and tick phase separately. */
static inline bool marvel_web_pull_tip_clock_matches(const MarvelStockAnimCatalog *source,
    size_t source_clip, const AnimSet *packed, uint32_t packed_clip)
{
    if (!source || !source->clips || !source->frames || source_clip >= source->nclips ||
        !packed || !packed->hdr || !packed->anims || !packed->frames ||
        packed_clip >= packed->hdr->animCount) return false;

    const MarvelStockAnimClipRecord *src = &source->clips[source_clip];
    const TanmAnim *dst = &packed->anims[packed_clip];
    const size_t frames = src->value.frame_count;
    const bool hold_last = (dst->flags & TANM_ANIM_CYCLE_ON_LAST_FRAME) != 0;
    if (!frames || frames != dst->frameCount || src->first_frame > source->nframes ||
        frames > source->nframes - src->first_frame ||
        dst->firstFrame > packed->hdr->frameCount ||
        frames > packed->hdr->frameCount - dst->firstFrame ||
        src->value.cycle_last != hold_last ||
        (!hold_last && src->value.loop_frame != 0) ||
        src->value.freeze_allowed_only || (dst->flags & TANM_ANIM_FREEZE_ON_ALLOWED))
        return false;

    for (size_t i = 0; i < frames; ++i) {
        const MarvelStockAnimFrameRecord *a = &source->frames[src->first_frame + i];
        const TanmFrame *b = &packed->frames[(size_t)dst->firstFrame + i];
        if (a->messages.count || b->msgCount || a->value.freezable ||
            (b->flags & TANM_FRAME_FREEZABLE) || !isfinite(a->value.duration) ||
            !(a->value.duration > 0.0f) || a->value.duration != b->duration)
            return false;
    }
    return true;
}

/* CurrentAnimationTextureID is a variant, not palette index. In the
 * nonnegative signed-index domain, preserve TryGetDrawArguments' true
 * upper-index fallback to texture 0. Refuse operands outside the original
 * scalar domains or evaluation overflow, not a fabricated fallback. */
static inline bool marvel_web_pull_source_texture(uint32_t base_count, int32_t variant,
    uint32_t texture_id, uint32_t texture_count, uint32_t *out)
{
    if (!out || !texture_count || texture_count > INT32_MAX ||
        base_count > INT32_MAX || variant < 0 || texture_id > UINT8_MAX)
        return false;
    const uint64_t i = (uint64_t)(uint32_t)variant * base_count + texture_id;
    if (i > INT32_MAX)
        return false;
    *out = i < texture_count ? (uint32_t)i : 0;
    return true;
}

typedef struct {
    const MarvelCookedFrame *frame;
    uint32_t texture_ordinal;
    MarvelCookedBytes authored_texture_name;
} MarvelWebPullAuthoredTipTexture;

/* Select the actual authored texture-table row for an independently
 * resolved retained tip clip/frame and live variant. Use only the real
 * complete accepted catalog from the held selected bytes. The result
 * borrows frame and raw name until that catalog/backing is released.
 * This is not resource-name normalization, loading, effective override
 * selection, a native packed-variant proof, or a PointClamp sample.
 * Output must be disjoint from all held inputs. */
static inline bool marvel_web_pull_authored_tip_texture(
    const MarvelStockAnimCatalog *catalog, MarvelCookedBytes selected_cooked,
    int32_t clip, int32_t local_frame, int32_t current_variant,
    MarvelWebPullAuthoredTipTexture *out)
{
    if (!catalog || !out || !selected_cooked.data || !selected_cooked.size ||
        catalog->backing.data != selected_cooked.data ||
        catalog->backing.size != selected_cooked.size ||
        !catalog->clips || !catalog->frames || !catalog->textures ||
        catalog->nclips != catalog->meta.clips || catalog->nclips > catalog->clip_capacity ||
        catalog->nframes > catalog->frame_capacity ||
        catalog->ntextures != catalog->meta.texture_count ||
        catalog->ntextures > catalog->texture_capacity || catalog->ntextures > INT32_MAX ||
        catalog->meta.base_texture_count < 0 || clip < 0 ||
        (size_t)clip >= catalog->nclips || local_frame < 0)
        return false;

    const MarvelStockAnimClipRecord *row = &catalog->clips[clip];
    if (row->first_frame > catalog->nframes ||
        row->value.frame_count > catalog->nframes - row->first_frame ||
        (size_t)local_frame >= row->value.frame_count)
        return false;
    const MarvelCookedFrame *frame = &catalog->frames[row->first_frame + (size_t)local_frame].value;
    uint32_t slot;
    if (!marvel_web_pull_source_texture((uint32_t)catalog->meta.base_texture_count,
                                        current_variant, frame->texture_id,
                                        (uint32_t)catalog->ntextures, &slot))
        return false;
    const MarvelCookedBytes name = catalog->textures[slot];
    if (!name.data)
        return false;
    *out = (MarvelWebPullAuthoredTipTexture){frame, slot, name};
    return true;
}

/* Native packed frameImage selects variant 0 on an out-of-range variant,
 * not source texture slot 0. Qualify that existing draw choice only where
 * both routes resolve to the same source slot for this very frame.
 * Caller proves the exact writer used the unchanged source texture order
 * and base (no palette expansion/replacement), and the same retained
 * authored frame maps to this packed frame. This is not a sheet lease. */
static inline bool marvel_web_pull_packed_variant_matches(
    uint32_t base_count, int32_t live_variant, uint32_t frame_texture_id,
    uint32_t source_texture_count, uint16_t actual_packed_variants, int32_t *out)
{
    if (!out || !base_count || !source_texture_count || !actual_packed_variants ||
        base_count > INT32_MAX || source_texture_count > INT32_MAX || live_variant < 0)
        return false;
    const uint32_t full_variants = source_texture_count / base_count;
    const uint32_t writer_variants = full_variants ? full_variants : 1u;
    if (writer_variants != actual_packed_variants)
        return false;

    const int32_t drawn_variant =
        live_variant < actual_packed_variants ? live_variant : 0;
    uint32_t source_slot, packed_slot;
    if (!marvel_web_pull_source_texture(base_count, live_variant,
                                         frame_texture_id, source_texture_count, &source_slot) ||
        !marvel_web_pull_source_texture(base_count, drawn_variant,
                                         frame_texture_id, source_texture_count, &packed_slot) ||
        source_slot != packed_slot)
        return false;
    *out = drawn_variant;
    return true;
}

/* Nonnegative length and positive integer width/thickness, for Axis1.
 * Before source slice lookup, stock walks
 * ceil((wrap ? CurrentLength : min(CurrentLength, FrameRect.Width)) /
 * Thickness). Restrict source operands to u16-exact range: integer division
 * with remainder gives the same count even if the quotient is binary32.
 * This is not phase/displacement, a camera gate, a draw or a material. */
static inline bool marvel_web_pull_source_slice_count(uint32_t current_length,
    uint32_t frame_width, uint32_t thickness, bool wrap, uint32_t *out)
{
    if (!out || !frame_width || !thickness ||
        current_length > UINT16_MAX || frame_width > UINT16_MAX || thickness > UINT16_MAX)
        return false;

    const uint32_t extent = wrap || current_length <= frame_width ? current_length : frame_width;
    *out = extent / thickness + (extent % thickness != 0);
    return true;
}

typedef enum {
    MARVEL_WEB_PULL_SAMPLE_UNQUALIFIED,
    MARVEL_WEB_PULL_SAMPLE_ZERO,
    MARVEL_WEB_PULL_SAMPLE_INDEX
} MarvelWebPullSampleSelection;

/* Axis1 sample address only, with admitted nonnegative integral phase.
 * Recovered Draw reads i + phaseOffset, wrapping by live CurrentLength
 * only on the actual wrap branch. Non-wrap exterior is observed zero.
 * The callback owner must still supply the real initialized sample span;
 * no synthetic displacement values, intensity, or artist timing. */
static inline MarvelWebPullSampleSelection marvel_web_pull_source_sample_index(
    uint32_t current_length, uint32_t admitted_slice_count, uint32_t slice_index,
    int32_t observed_phase_offset, bool wrap, uint32_t *out)
{
    if (!out || !current_length || current_length > UINT16_MAX ||
        admitted_slice_count > current_length || slice_index >= admitted_slice_count ||
        observed_phase_offset < 0 || observed_phase_offset > UINT16_MAX)
        return MARVEL_WEB_PULL_SAMPLE_UNQUALIFIED;

    uint32_t i = slice_index + (uint32_t)observed_phase_offset;
    if (wrap)
        i %= current_length;
    else if (i >= current_length)
        return MARVEL_WEB_PULL_SAMPLE_ZERO;
    *out = i;
    return MARVEL_WEB_PULL_SAMPLE_INDEX;
}

typedef struct { uint32_t x, y, w, h; } MarvelWebPullUV;

/* Axis1 horizontal slices used by recovered rope path. Bounds the actual source
 * request against entire source texture only: never trims at the frame edge.
 * Caller computes stock draw count from CurrentLength and wrap state separately. */
static inline bool marvel_web_pull_source_slice(MarvelWebPullUV full_source_frame,
    uint32_t source_texture_w, uint32_t source_texture_h, uint32_t thickness,
    uint32_t slice_index, MarvelWebPullUV *out)
{
    if (!full_source_frame.w || !full_source_frame.h || !source_texture_w ||
        !source_texture_h || !thickness || !out) return false;
    const uint64_t stride = ((uint64_t)slice_index * thickness) % full_source_frame.w;
    const uint64_t x = (uint64_t)full_source_frame.x + stride;
    const uint32_t width = thickness < full_source_frame.w ? thickness : full_source_frame.w;
    if (x + width > source_texture_w ||
        (uint64_t)full_source_frame.y + full_source_frame.h > source_texture_h) return false;
    *out = (MarvelWebPullUV){(uint32_t)x, full_source_frame.y, width, full_source_frame.h};
    return true;
}

typedef enum {
    MARVEL_WEB_PULL_WINDOW_UNQUALIFIED,
    MARVEL_WEB_PULL_WINDOW_EMPTY,
    MARVEL_WEB_PULL_WINDOW_BOUNDED
} MarvelWebPullSourceWindow;

/* Exact rectangular hull of the positive Axis1 logical source requests in
 * one admitted layout, before sampling. Reuse the stock slice helpers so
 * a request crossing the authored frame edge is kept, not narrowed.
 * This is not a texel/halo proof, copied backing, or per-frame draw path. */
static inline MarvelWebPullSourceWindow marvel_web_pull_source_window(
    MarvelWebPullUV authored_frame, uint32_t tex_width, uint32_t tex_height,
    uint32_t current_length, uint32_t thickness, bool wrap, MarvelWebPullUV *out)
{
    uint32_t count;
    if (!out || !authored_frame.h || !tex_width || !tex_height ||
        !marvel_web_pull_source_slice_count(current_length, authored_frame.w, thickness, wrap, &count))
        return MARVEL_WEB_PULL_WINDOW_UNQUALIFIED;
    if (!count)
        return MARVEL_WEB_PULL_WINDOW_EMPTY;

    uint32_t right = 0;
    for (uint32_t i = 0; i < count; ++i) {
        MarvelWebPullUV slice;
        if (!marvel_web_pull_source_slice(authored_frame, tex_width, tex_height, thickness, i, &slice))
            return MARVEL_WEB_PULL_WINDOW_UNQUALIFIED;
        const uint32_t end = slice.x + slice.w; /* bounded by tex_width */
        if (end > right)
            right = end;
    }

    /* i=0 has zero stride; all later source starts are at or after it. */
    *out = (MarvelWebPullUV){authored_frame.x, authored_frame.y,
        right - authored_frame.x, authored_frame.h};
    return MARVEL_WEB_PULL_WINDOW_BOUNDED;
}
#endif

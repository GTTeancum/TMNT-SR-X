#ifndef MARVEL_LEVEL01_BASIC_BLOB_SHADOW_H
#define MARVEL_LEVEL01_BASIC_BLOB_SHADOW_H

#include <math.h>
#include <string.h>
#include "fx.h"
#include "stage.h"

/* Original Game.exe BasicShadow.Init gives ShadowRenderer this actual
 * Animator; its default ShadowType=0 calls GameSettings.ShadowType. Original
 * typed GameSettings for this run is 2 (Blob). SetupShadowType loads
 * Animations/Shadow/Shadow and associates the actual authored BlobAnimation.
 * The verified original supported clips are single-frame, no messages,
 * no nonzero loop frame, one image variant and no shader palette rows.
 * Never use TMNT Proto_shadow, a silhouette, a default blob or another actor.
 * Owner must bind the exact native view from accepted
 * anim/Animations/Shadow/Shadow.anm, hold it and source/room identity across
 * decoding, native eviction, frame gather and publication.
 */
typedef struct {
    const Scene *room;
    const BasicAnim *body;
    const LvlBasicAnim *native_data;
    AnimSet *blob_view;
    unsigned original_clip;
    uint32_t native_frame;
} MarvelLevel01BasicBlobShadow;

static inline bool marvel_level01_prepare_basic_blob_shadow(
    const Scene *room, const BasicAnim *body, const char *original_blob_name,
    int actual_original_effective_shadow_type, AnimSet *owned_blob_view,
    bool actual_exact_shadow_asset_receipt, MarvelLevel01BasicBlobShadow *out)
{
    if (!room || !body || !body->data || body->scene != room ||
        body->obj.kind != OBJ_BASICANIM || !body->data->hasShadow ||
        !original_blob_name || !*original_blob_name ||
        actual_original_effective_shadow_type != 2 || !actual_exact_shadow_asset_receipt ||
        !owned_blob_view || !owned_blob_view->hdr || !owned_blob_view->blob ||
        !owned_blob_view->strings || !owned_blob_view->anims || !out ||
        owned_blob_view->hdr->variantCount != 1 || owned_blob_view->hdr->paletteRows)
        return false;

    const int clip = animFind(owned_blob_view, original_blob_name);
    if (clip < 0 || clip >= owned_blob_view->hdr->animCount)
        return false;
    const TanmAnim *a = &owned_blob_view->anims[clip];
    if (a->name >= owned_blob_view->hdr->stringBytes ||
        !memchr(owned_blob_view->strings + a->name, 0,
            owned_blob_view->hdr->stringBytes - a->name) ||
        strcmp(animString(owned_blob_view,a->name),original_blob_name) ||
        a->frameCount != 1 || a->firstFrame >= owned_blob_view->hdr->frameCount ||
        !animLoadRequiredVariantClip(owned_blob_view,(unsigned)clip,0))
        return false;

    *out=(MarvelLevel01BasicBlobShadow){room,body,body->data,owned_blob_view,
                                      (unsigned)clip,a->firstFrame};
    return true;
}

/* For the actual BasicAnim live actor gather, once the original PostTick
 * shadow floor/XY have been updated from the admitted true room map/body
 * detection zone or genuine authored floor override. The caller must
 * provide the actual current actor draw and current original shadow state;
 * not a new position or a re-looked-up source actor. Single-frame normal
 * state is proven; source ShadowAnimationState=1 hide-on-finished and
 * unsupported overrides cannot be silently rendered as this state.
 *
 * This attaches the source's exact blob geometry and scale to native draw
 * actor. The room renderer's separate original shadow composition/opacity
 * must still be proven: do not claim pixel parity from this routine alone.
 * False means the product room owner fails required draw admission rather
 * than keeping the stock silhouette.
 */
static inline bool marvel_level01_attach_basic_blob_shadow(
    const MarvelLevel01BasicBlobShadow *binding, const Scene *actual_room,
    const BasicAnim *actual_body, bool actual_original_normal_shadow_state,
    bool original_posttick_floor_current, StageActor *actual_draw)
{
    if (!binding || !actual_room || !actual_body || !actual_draw ||
        binding->room != actual_room || binding->body != actual_body ||
        binding->native_data != actual_body->data || actual_body->scene != actual_room ||
        actual_body->obj.kind != OBJ_BASICANIM || !actual_body->data->hasShadow ||
        !actual_body->anim.visible || !original_posttick_floor_current ||
        !actual_original_normal_shadow_state || !actual_draw->shadow ||
        !binding->blob_view || !binding->blob_view->hdr ||
        binding->blob_view->hdr->variantCount != 1 ||
        !animRequiredVariantClipReady(binding->blob_view,binding->original_clip,0) ||
        !isfinite(actual_draw->floorHeight) || !isfinite(actual_draw->x) ||
        !isfinite(actual_draw->y) || !isfinite(actual_draw->z) ||
        actual_draw->x != actual_body->obj.pos.x ||
        actual_draw->y != actual_body->obj.pos.y ||
        actual_draw->z != actual_body->obj.pos.z)
        return false;

    /* ShadowRenderer.Render original Blob branch: continuous scaling, not
     * native generic TMNT's thresholded 0.75/1 behavior. UpdateShadowPosition
     * uses object XY then subtracts max(0, floor) in the actual 3D Scene.
     * drawShadow performs the same negative height gate and subtraction.
     */
    const float air=fmaxf(actual_draw->z-fmaxf(actual_draw->floorHeight,0.f),0.f);
    actual_draw->shadowBlobSet=binding->blob_view;
    actual_draw->shadowBlobFrame=binding->native_frame;
    actual_draw->shadowBlobScale=.75f+.25f*(1.f-fminf(air/80.f,1.f));
    actual_draw->shadowReticle=false;
    return true;
}

#endif


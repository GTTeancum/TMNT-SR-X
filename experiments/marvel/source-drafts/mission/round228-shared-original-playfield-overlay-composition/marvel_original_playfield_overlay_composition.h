#ifndef MARVEL_ORIGINAL_PLAYFIELD_OVERLAY_COMPOSITION_H
#define MARVEL_ORIGINAL_PLAYFIELD_OVERLAY_COMPOSITION_H
#include "marvel_original_color_overlay_base_composition.h"
typedef struct MarvelOriginalPlayfieldOverlayCall {
    MarvelOriginalPlayfieldCtorRef actual;
    MarvelOriginalColorOverlayCtorRef child;
    uint32_t parent_method,child_newobj_il,child_method;
} MarvelOriginalPlayfieldOverlayCall;
typedef enum MarvelOriginalPlayfieldOverlayPhase {
    MARVEL_ORIGINAL_PF_OVERLAY_PREFIX,
    MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_BACKGROUND,
    MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_BACKGROUND_RETURN,
    MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_FOREGROUND,
    MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_FOREGROUND_RETURN,
    MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_SPECIAL_LAYER,
    MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_PARENT_RETURN,
    MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE
} MarvelOriginalPlayfieldOverlayPhase;
typedef struct MarvelOriginalPlayfieldOverlayCompositionOps {
    void *ctx;
    bool (*owns_phase)(void *,const MarvelOriginalPlayfieldCtorRef*,MarvelOriginalPlayfieldOverlayPhase);
    /* Actual newobj source receiver/ctor occurrence, retained exact
     * caller and child instruction; no synthetic child allocation. */
    bool (*owns_actual_child_call)(void *,const MarvelOriginalPlayfieldCtorRef*,const MarvelOriginalPlayfieldOverlayCall*);
    /* Independent parent newobj return authority, including actual
     * child constructor/source return, not callback completion. */
    bool (*owns_actual_child_return)(void *,const MarvelOriginalPlayfieldCtorRef*,const MarvelOriginalPlayfieldOverlayCall*,const MarvelOriginalColorOverlayReturnReceipt*);
    const MarvelOriginalPlayfieldCtorOps *source;
    const MarvelOriginalColorOverlayCompositionOps *child;
} MarvelOriginalPlayfieldOverlayCompositionOps;
typedef struct MarvelOriginalPlayfieldOverlayComposition {
    MarvelOriginalPlayfieldCtorRef same;
    MarvelOriginalPlayfieldOverlayCall pending,background;
    MarvelOriginalColorOverlayComposition child;
    MarvelOriginalPlayfieldSpecialLayerBoundary special_boundary;
    const MarvelOriginalPlayfieldOverlayCompositionOps *ops;
    MarvelOriginalPlayfieldOverlayPhase phase;
    bool begun,special,background_finished;
} MarvelOriginalPlayfieldOverlayComposition;
static inline bool mopfoc_contexts(const MarvelOriginalPlayfieldCtorRef*r,const MarvelOriginalPlayfieldOverlayCompositionOps*o)
{
    return r&&marvel_original_representative_valid(r->playfield)&&marvel_original_representative_valid(r->occurrence)&&
       o&&o->owns_phase&&o->owns_actual_child_call&&o->owns_actual_child_return&&o->source&&o->source->ctx==o->ctx&&
       o->child&&o->child->ctx==o->ctx;
}
static inline bool marvel_original_playfield_overlay_call_matches(const MarvelOriginalPlayfieldCtorRef*r,const MarvelOriginalPlayfieldOverlayCall*b,bool foreground)
{
    return r&&b&&marvel_original_representative_valid(r->playfield)&&marvel_original_representative_valid(r->occurrence)&&
       mgocc_same(r->playfield,b->actual.playfield)&&mgocc_same(r->occurrence,b->actual.occurrence)&&moco2_ref(&b->child)&&
       !mgocc_same(r->playfield,b->child.overlay)&&!mgocc_same(r->occurrence,b->child.occurrence)&&
       b->parent_method==16502u&&b->child_newobj_il==(foreground?0x48u:0x22u)&&b->child_method==17653u;
}
static inline bool mopfoc_distinct_after_background(const MarvelOriginalPlayfieldOverlayComposition*c,const MarvelOriginalPlayfieldOverlayCall*b)
{
    return c&&b&&(!c->background_finished||(!mgocc_same(c->background.child.overlay,b->child.overlay)&&
       !mgocc_same(c->background.child.occurrence,b->child.occurrence)));
}
static inline bool mopfoc_child_matches(const MarvelOriginalPlayfieldOverlayComposition*c)
{
    return c&&c->ops&&c->child.begun&&c->child.ops==c->ops->child&&
       mgocc_same(c->pending.child.overlay,c->child.same.overlay)&&mgocc_same(c->pending.child.occurrence,c->child.same.occurrence);
}
static inline MarvelOriginalPlayfieldOverlayPhase mopfoc_fail(MarvelOriginalPlayfieldOverlayComposition*c)
{c->phase=MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE;return c->phase;}
/* Source prefix before first ColorOverlay newobj IL0022. Actual
 * logical callback sequence only, no fabricated child occurrence. */
static inline MarvelOriginalPlayfieldOverlayPhase marvel_original_playfield_overlay_ctor_begin(
    MarvelOriginalPlayfieldOverlayComposition*c,const MarvelOriginalPlayfieldCtorRef*r,const MarvelOriginalPlayfieldOverlayCompositionOps*o,bool special)
{
    if(!c||c->begun||!mopfoc_contexts(r,o)||!o->owns_phase(o->ctx,r,MARVEL_ORIGINAL_PF_OVERLAY_PREFIX))
        return MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE;
    c->same=*r;c->ops=o;c->begun=true;c->special=special;c->background_finished=false;c->phase=MARVEL_ORIGINAL_PF_OVERLAY_PREFIX;
    if(!mopfc_collection_prefix(&c->same,o->source)||!o->owns_phase(o->ctx,&c->same,MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_BACKGROUND))
        return mopfoc_fail(c);
    c->phase=MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_BACKGROUND;return c->phase;
}
/* Actual child #17653 source call, direct R227 composition. The caller
 * must drive c->child's genuine base/return stages using existing R227
 * source owner and actual receipts. Parent must remain qualified. */
static inline MarvelOriginalPlayfieldOverlayPhase marvel_original_playfield_overlay_ctor_begin_child(
    MarvelOriginalPlayfieldOverlayComposition*c,const MarvelOriginalPlayfieldOverlayCall*b)
{
    if(!c||!c->begun||!mopfoc_contexts(&c->same,c->ops))return MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE;
    bool foreground=c->phase==MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_FOREGROUND;
    if((!foreground&&c->phase!=MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_BACKGROUND)||foreground!=c->background_finished||
       !marvel_original_playfield_overlay_call_matches(&c->same,b,foreground)||!mopfoc_distinct_after_background(c,b)||
       !c->ops->owns_phase(c->ops->ctx,&c->same,c->phase)||!c->ops->owns_actual_child_call(c->ops->ctx,&c->same,b))
        return MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE;
    c->pending=*b;c->child=(MarvelOriginalColorOverlayComposition){0};
    if(marvel_original_color_overlay_ctor_begin(&c->child,&c->pending.child,c->ops->child)!=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_CALL||
       !c->ops->owns_actual_child_call(c->ops->ctx,&c->same,&c->pending))
        return mopfoc_fail(c);
    MarvelOriginalPlayfieldOverlayPhase next=foreground?MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_FOREGROUND_RETURN:MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_BACKGROUND_RETURN;
    if(!c->ops->owns_phase(c->ops->ctx,&c->same,next))return mopfoc_fail(c);
    c->phase=next;return next;
}
/* Only actual derived return receipt via R227 + independently
 * qualified parent newobj return permits Name/priority/field publish.
 * No setter, priority or publication before actual child return. */
static inline MarvelOriginalPlayfieldOverlayPhase marvel_original_playfield_overlay_ctor_finish_child(
    MarvelOriginalPlayfieldOverlayComposition*c,const MarvelOriginalColorOverlayReturnReceipt*s)
{
    if(!c||!c->begun||!mopfoc_contexts(&c->same,c->ops)||!mopfoc_child_matches(c))return MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE;
    bool foreground=c->phase==MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_FOREGROUND_RETURN;
    if((!foreground&&c->phase!=MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_BACKGROUND_RETURN)||foreground!=c->background_finished||
       !marvel_original_playfield_overlay_call_matches(&c->same,&c->pending,foreground)||!mopfoc_distinct_after_background(c,&c->pending)||
       !c->ops->owns_phase(c->ops->ctx,&c->same,c->phase)||!c->ops->owns_actual_child_call(c->ops->ctx,&c->same,&c->pending)||
       !marvel_original_color_overlay_return_structure_matches(&c->pending.child,&c->child.call,&c->child.base.nested,s)||
       !c->ops->owns_actual_child_return(c->ops->ctx,&c->same,&c->pending,s))
        return MARVEL_ORIGINAL_PF_OVERLAY_INCOMPLETE;
    if(marvel_original_color_overlay_ctor_observe_return(&c->child,s)!=MARVEL_ORIGINAL_COLOR_OVERLAY_RETURN_OBSERVED||
       !c->ops->owns_actual_child_return(c->ops->ctx,&c->same,&c->pending,s))
        return mopfoc_fail(c);
    const MarvelOriginalPlayfieldCtorOps*o=c->ops->source;const MarvelOriginalPlayfieldCtorRef*r=&c->same;
    MarvelOriginalRepresentativeRef actor=c->pending.child.overlay;
    if(!mopfc_overlay_after_constructor(r,o,actor,foreground?"OVERLAY_ForegroundColorOverlay":"OVERLAY_BackgroundColorOverlay",
       foreground?"AboveForegroundVFX":"BackgroundFlash")||
       !c->ops->owns_actual_child_return(c->ops->ctx,r,&c->pending,s)||!c->ops->owns_phase(c->ops->ctx,r,c->phase))
        return mopfoc_fail(c);
    if(!foreground){
        if(!o->write_background_overlay||!o->write_background_overlay(o->ctx,r->playfield,actor)||!mopfc_owned(r,o)||
           !c->ops->owns_phase(c->ops->ctx,r,MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_FOREGROUND))return mopfoc_fail(c);
        c->background=c->pending;c->background_finished=true;c->phase=MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_FOREGROUND;return c->phase;
    }
    if(!o->write_foreground_overlay||!o->write_foreground_overlay(o->ctx,r->playfield,actor)||!mopfc_owned(r,o)||!c->ops->owns_phase(c->ops->ctx,r,c->phase))
        return mopfoc_fail(c);
    MarvelOriginalPlayfieldCtorResult result=mopfc_after_overlays(r,o,c->special,&c->special_boundary);
    MarvelOriginalPlayfieldOverlayPhase next=c->special?MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_SPECIAL_LAYER:MARVEL_ORIGINAL_PF_OVERLAY_AWAIT_PARENT_RETURN;
    if(result!=(c->special?MARVEL_ORIGINAL_PLAYFIELD_CTOR_AWAIT_SPECIAL_LAYER:MARVEL_ORIGINAL_PLAYFIELD_CTOR_LOGICAL_FALSE_PATH_COMPLETE)||
       !c->ops->owns_phase(c->ops->ctx,r,next))return mopfoc_fail(c);
    c->phase=next;return next;
}
#endif

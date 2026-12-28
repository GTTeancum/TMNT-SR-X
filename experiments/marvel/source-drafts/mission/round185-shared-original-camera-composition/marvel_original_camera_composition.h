#ifndef MARVEL_ORIGINAL_CAMERA_COMPOSITION_H
#define MARVEL_ORIGINAL_CAMERA_COMPOSITION_H
#include "marvel_original_camera_target_position.h"
#include "marvel_original_camera_closest_projection.h"
#include "marvel_original_camera_group_target.h"
/* These identify actual original method bodies, not a virtual fallback
 * name. Caller must qualify the real receiver/body at reached calls. */
typedef enum MarvelOriginalCameraMethodBody {
    MARVEL_ORIGINAL_CAMERA_UPDATE_DERIVED_4128,
    MARVEL_ORIGINAL_CAMERA_UPDATE_BASE_12942,
    MARVEL_ORIGINAL_CAMERA_TAKEOVER_4096,
    MARVEL_ORIGINAL_CAMERA_DOFOLLOW_4092,
    MARVEL_ORIGINAL_CAMERA_TARGET_4132,
    MARVEL_ORIGINAL_CAMERA_GROUP_12955,
    MARVEL_ORIGINAL_CAMERA_LEGACY_4107,
    MARVEL_ORIGINAL_CAMERA_CLOSEST_4131
} MarvelOriginalCameraMethodBody;

typedef struct MarvelOriginalCameraComposition {
    MarvelOriginalRepresentativeRef actual;
    bool (*owns_body)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraMethodBody);
    /* Stateless callback table copies, not duplicate Scene/camera data.
     * Every supplied callback context must be this same owner address.
     * Actual owner can embed this struct first, with real state beyond
     * it. No callback adapter substitutes or caches a source getter. */
    MarvelOriginalBeatEmUpUpdateOps derived;
    MarvelOriginalCameraUpdateOps base;
    MarvelOriginalBeatEmUpClampOps takeover;
    MarvelOriginalCameraTargetPositionOps target;
    MarvelOriginalCameraGroupTargetOps group;
    MarvelOriginalClosestProjectionOps closest;
    bool (*owns_derived_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_base_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_takeover_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_target_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_group_camera)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_closest_camera)(void *,MarvelOriginalRepresentativeRef);
    bool bound;
} MarvelOriginalCameraComposition;
static inline bool marvel_original_camera_composition_body(MarvelOriginalCameraComposition *c,
    MarvelOriginalRepresentativeRef camera,MarvelOriginalCameraMethodBody body)
{
    return c&&c->bound&&c->owns_body&&marvel_original_representative_valid(camera)&&
        c->actual.object==camera.object&&c->actual.lifetime==camera.lifetime&&c->owns_body(c,camera,body);
}
/* Per-method original authority remains active through callback table
 * guards; keep the actual provider's own lifetime validation too. */
#define MCC_GUARD(name,member,body) \
static inline bool name(void *ctx,MarvelOriginalRepresentativeRef camera) { \
    MarvelOriginalCameraComposition *c=ctx; \
    return marvel_original_camera_composition_body(c,camera,body)&&c->member&&c->member(ctx,camera); \
}
MCC_GUARD(mcc_owns_derived,owns_derived_camera,MARVEL_ORIGINAL_CAMERA_UPDATE_DERIVED_4128)
MCC_GUARD(mcc_owns_base,owns_base_camera,MARVEL_ORIGINAL_CAMERA_UPDATE_BASE_12942)
MCC_GUARD(mcc_owns_takeover,owns_takeover_camera,MARVEL_ORIGINAL_CAMERA_TAKEOVER_4096)
MCC_GUARD(mcc_owns_target,owns_target_camera,MARVEL_ORIGINAL_CAMERA_TARGET_4132)
MCC_GUARD(mcc_owns_group,owns_group_camera,MARVEL_ORIGINAL_CAMERA_GROUP_12955)
MCC_GUARD(mcc_owns_closest,owns_closest_camera,MARVEL_ORIGINAL_CAMERA_CLOSEST_4131)
#undef MCC_GUARD
static inline bool marvel_original_camera_composition_bind_takeover(void *ctx,MarvelOriginalRepresentativeRef camera,
    const MarvelOriginalBeatEmUpClampOps **out)
{
    MarvelOriginalCameraComposition *c=ctx;
    if(!out||!marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_TAKEOVER_4096))return false;
    *out=&c->takeover;return true;
}
static inline bool marvel_original_camera_composition_bind_base(void *ctx,MarvelOriginalRepresentativeRef camera,
    const MarvelOriginalCameraUpdateOps **out)
{
    MarvelOriginalCameraComposition *c=ctx;
    if(!out||!marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_UPDATE_BASE_12942))return false;
    *out=&c->base;return true;
}
static inline bool marvel_original_camera_composition_do_follow(void *ctx,MarvelOriginalRepresentativeRef camera,bool *out)
{
    MarvelOriginalCameraComposition *c=ctx;
    return marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_DOFOLLOW_4092)&&
        marvel_original_beatemup_camera_do_follow(camera,&c->derived,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
        marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_DOFOLLOW_4092);
}
static inline bool marvel_original_camera_composition_target(void *ctx,MarvelOriginalRepresentativeRef camera,float delta,bool force)
{
    MarvelOriginalCameraComposition *c=ctx;
    return marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_TARGET_4132)&&
        marvel_original_beatemup_update_target_position(camera,&c->target,delta,force)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
        marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_TARGET_4132);
}
static inline bool marvel_original_camera_composition_group(void *ctx,MarvelOriginalRepresentativeRef camera,float delta,bool force)
{
    MarvelOriginalCameraComposition *c=ctx;
    return marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_GROUP_12955)&&
        marvel_original_camera_update_group_target_position(camera,&c->group,delta,force)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
        marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_GROUP_12955);
}
static inline bool marvel_original_camera_composition_legacy(void *ctx,MarvelOriginalRepresentativeRef camera,bool *out)
{
    MarvelOriginalCameraComposition *c=ctx;
    return marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_LEGACY_4107)&&
        marvel_original_beatemup_use_legacy_camera_averaging(camera,&c->group,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
        marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_LEGACY_4107);
}
static inline bool marvel_original_camera_composition_closest(void *ctx,MarvelOriginalRepresentativeRef camera,
    MarvelOriginalScreenVec2 group,int32_t mode,float *ratio,MarvelOriginalScreenVec2 previous,float distance,bool debug,MarvelOriginalScreenVec2 *out)
{
    MarvelOriginalCameraComposition *c=ctx;
    return marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_CLOSEST_4131)&&
        marvel_original_beatemup_get_closest_pos(camera,&c->closest,group,mode,ratio,previous,distance,debug,out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
        marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_CLOSEST_4131);
}
/* Explicit opt-in binding. Caller-supplied genuine source callbacks
 * retain their shared context and same actual camera ref. No live
 * binding is created by this declaration or source-only fixture. */
static inline bool marvel_original_camera_composition_bind(MarvelOriginalCameraComposition *c,
    MarvelOriginalRepresentativeRef actual,
    bool (*owns_body)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraMethodBody),
    const MarvelOriginalBeatEmUpUpdateOps *derived,const MarvelOriginalCameraUpdateOps *base,
    const MarvelOriginalBeatEmUpClampOps *takeover,const MarvelOriginalCameraTargetPositionOps *target,
    const MarvelOriginalCameraGroupTargetOps *group,const MarvelOriginalClosestProjectionOps *closest)
{
    if(!c||c->bound||!marvel_original_representative_valid(actual)||!owns_body||
       !derived||derived->ctx!=c||!base||base->ctx!=c||!takeover||takeover->ctx!=c||
       !target||target->ctx!=c||!group||group->ctx!=c||!closest||closest->entry.ctx!=c)return false;
    if(!owns_body(c,actual,MARVEL_ORIGINAL_CAMERA_UPDATE_DERIVED_4128))return false;
    c->actual=actual;c->owns_body=owns_body;
    c->derived=*derived;c->base=*base;c->takeover=*takeover;c->target=*target;c->group=*group;c->closest=*closest;
    c->owns_derived_camera=derived->owns_camera;c->derived.owns_camera=mcc_owns_derived;
    c->owns_base_camera=base->owns_camera;c->base.owns_camera=mcc_owns_base;
    c->owns_takeover_camera=takeover->owns_camera;c->takeover.owns_camera=mcc_owns_takeover;
    c->owns_target_camera=target->owns_camera;c->target.owns_camera=mcc_owns_target;
    c->owns_group_camera=group->owns_camera;c->group.owns_camera=mcc_owns_group;
    c->owns_closest_camera=closest->entry.owns_camera;c->closest.entry.owns_camera=mcc_owns_closest;
    c->derived.bind_takeover=marvel_original_camera_composition_bind_takeover;
    c->derived.bind_base_update=marvel_original_camera_composition_bind_base;
    c->base.get_do_follow=marvel_original_camera_composition_do_follow;
    c->base.update_target_position=marvel_original_camera_composition_target;
    c->target.bind_takeover=marvel_original_camera_composition_bind_takeover;
    c->target.update_group_target_position=marvel_original_camera_composition_group;
    c->target.get_closest_pos=marvel_original_camera_composition_closest;
    c->group.get_use_legacy=marvel_original_camera_composition_legacy;
    c->bound=true;return true;
}
static inline MarvelOriginalRepresentativeResult marvel_original_camera_composition_update(
    MarvelOriginalCameraComposition *c,MarvelOriginalRepresentativeRef camera,float delta)
{
    if(!marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_UPDATE_DERIVED_4128))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeResult status=marvel_original_beatemup_camera_update_position(camera,&c->derived,delta);
    if(status!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !marvel_original_camera_composition_body(c,camera,MARVEL_ORIGINAL_CAMERA_UPDATE_DERIVED_4128))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#endif

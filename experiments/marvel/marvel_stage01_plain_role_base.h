#ifndef MARVEL_STAGE01_PLAIN_ROLE_BASE_H
#define MARVEL_STAGE01_PLAIN_ROLE_BASE_H
#include "scene.h"
/* Only original placed plain GameObject2d roles whose original derived
 * class has no AddMessageLinks/Disposed/SetPosition/SetActive override.
 * Source Trigger allocates its own body before using this exact base. */
typedef struct MarvelStage01PlainRoleBase {
    bool has_focus,activate_by_visibility,force_network_sync;
    int32_t link_type,hand_off_reason;
    size_t render_override_count,hits_processed_count;
    float hand_off_timer;
} MarvelStage01PlainRoleBase;
static inline bool marvel_stage01_plain_role_base_init(SceneObject*o,MarvelStage01PlainRoleBase*b)
{
    if(!o||!b||!o->vt||o->initialized||o->pooled||o->transient)return false;
    /* ParisObject.Init -> HasFocus, Initialized, AddMessageLinks. Exact
     * source ParisObject.AddMessageLinks empty, GameObject2d adds #18 only
     * for PoolObject=true (these genuine placed rows false).
     * InitDefaultPropertyValues(false) actual empty; Disposed=false. */
    b->has_focus=true;o->initialized=true;o->disposed=false;
    return true;
}
static inline bool marvel_stage01_plain_role_base_reset(SceneObject*o,MarvelStage01PlainRoleBase*b,Scene*s)
{
    if(!o||!b||!s||!o->initialized||o->pooled||o->transient)return false;
    /* Source offline placed nonvisibility-group Reset. No source class
     * message registration here because PoolObject=false. */
    b->has_focus=true;b->activate_by_visibility=false;o->active=o->startActive;o->flipped=false;
    b->force_network_sync=false;o->link=NULL;b->link_type=0;b->render_override_count=0;b->hits_processed_count=0;
    b->hand_off_timer=0;b->hand_off_reason=0;o->pos=o->initialPos;
    sceneInvalidate(s,o);
    return true;
}
#endif

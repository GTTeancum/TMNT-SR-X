#ifndef MARVEL_ORIGINAL_SCENE_RESET_CAMERA_TAIL_H
#define MARVEL_ORIGINAL_SCENE_RESET_CAMERA_TAIL_H
#include "marvel_original_scene_update_cameras.h"
#include "marvel_original_camera_composition.h"
/* Real occurrence of original #13172 after actual SpawnPlayers returned;
 * no substitute for the prior source Reset prefix. */
typedef struct MarvelOriginalSceneResetCameraTailRef {
    MarvelOriginalRepresentativeRef scene;
    MarvelOriginalRepresentativeRef actual_reset_occurrence;
} MarvelOriginalSceneResetCameraTailRef;
typedef enum MarvelOriginalSceneResetCameraBody {
    MARVEL_ORIGINAL_RESET_CAMERA_BASE_12942,
    MARVEL_ORIGINAL_RESET_CAMERA_BEATEMUP_4128
} MarvelOriginalSceneResetCameraBody;
typedef struct MarvelOriginalSceneResetCameraBinding {
    MarvelOriginalRepresentativeRef camera;
    MarvelOriginalSceneResetCameraBody body;
    const MarvelOriginalCameraUpdateOps *base;
    MarvelOriginalCameraComposition *derived;
} MarvelOriginalSceneResetCameraBinding;
typedef struct MarvelOriginalSceneResetCameraTailOps {
    void *ctx;
    bool (*owns_tail)(void *,const MarvelOriginalSceneResetCameraTailRef *);
    bool (*get_game_cameras)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_force_reset)(void *,MarvelOriginalRepresentativeRef,bool);
    /* Actual virtual body, never a guessed base fallback. Binding only
     * for the occurrence of original virtual UpdatePosition(0). */
    bool (*bind_update_position)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneResetCameraBinding *);
    bool (*owns_binding)(void *,const MarvelOriginalSceneResetCameraTailRef *,const MarvelOriginalSceneResetCameraBinding *);
    bool (*set_started)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*hud_post_reset)(void *,MarvelOriginalRepresentativeRef);
    bool (*set_editor_has_changes)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalSceneResetCameraTailOps;
static inline bool msrc_owned(const MarvelOriginalSceneResetCameraTailRef *r,const MarvelOriginalSceneResetCameraTailOps *o)
{
    return r&&o&&o->owns_tail&&marvel_original_representative_valid(r->scene)&&
        marvel_original_representative_valid(r->actual_reset_occurrence)&&o->owns_tail(o->ctx,r);
}
#define MSRC_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msrc_owned(r,o))
static inline bool msrc_update(const MarvelOriginalSceneResetCameraTailRef *r,const MarvelOriginalSceneResetCameraTailOps *o,MarvelOriginalRepresentativeRef camera)
{
    MarvelOriginalSceneResetCameraBinding binding={0};
    if(!MSRC_CALL(bind_update_position,camera,&binding)||binding.camera.object!=camera.object||
       binding.camera.lifetime!=camera.lifetime||!o->owns_binding||!o->owns_binding(o->ctx,r,&binding))return false;
    MarvelOriginalRepresentativeResult status;
    switch(binding.body){
        case MARVEL_ORIGINAL_RESET_CAMERA_BASE_12942:
            if(!binding.base||binding.derived)return false;
            status=marvel_original_camera_update_position_base(camera,binding.base,0.0f);
            break;
        case MARVEL_ORIGINAL_RESET_CAMERA_BEATEMUP_4128:
            if(!binding.derived||binding.base)return false;
            status=marvel_original_camera_composition_update(binding.derived,camera,0.0f);
            break;
        default:return false; /* unsupported actual virtual body */
    }
    return status==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&msrc_owned(r,o)&&o->owns_binding(o->ctx,r,&binding);
}
/* Original ParisEngine #13172 IL0280-02e5. Direct R180/R185 update
 * source owners and R174 source layout; actual Scene.Reset authority
 * needed, no standalone live/forced Started or actor activation. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_reset_camera_tail(
    const MarvelOriginalSceneResetCameraTailRef *r,const MarvelOriginalSceneResetCameraTailOps *o,const MarvelOriginalSceneUpdateCameraOps *layout)
{
    if(!msrc_owned(r,o)||!layout||layout->ctx!=o->ctx||!marvel_original_scene_update_camera_owned(r->scene,layout))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},en={0},camera={0},hud={0};
    if(!MSRC_CALL(get_game_cameras,r->scene,&list)||!marvel_original_representative_valid(list)||
       !MSRC_CALL(get_enumerator,list,&en)||!marvel_original_representative_valid(en))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool done=false,more;
    for(;;){
        if(!MSRC_CALL(move_next,en,&more))break;
        if(!more){done=true;break;}
        if(!MSRC_CALL(get_current,en,&camera)||!marvel_original_representative_valid(camera)||
           !MSRC_CALL(set_force_reset,camera,true)||!msrc_update(r,o,camera))break;
    }
    bool disposed=MSRC_CALL(dispose,en);
    if(!done||!disposed||marvel_original_scene_update_cameras(r->scene,layout)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !msrc_owned(r,o)||!MSRC_CALL(set_started,r->scene,true)||!MSRC_CALL(get_hud,r->scene,&hud)||
       !marvel_original_representative_nullable(hud)||(hud.object&&!MSRC_CALL(hud_post_reset,hud))||
       !MSRC_CALL(set_editor_has_changes,r->scene,false))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MSRC_CALL
#endif

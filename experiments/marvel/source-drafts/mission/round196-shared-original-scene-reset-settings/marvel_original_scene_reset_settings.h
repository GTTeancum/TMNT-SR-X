#ifndef MARVEL_ORIGINAL_SCENE_RESET_SETTINGS_H
#define MARVEL_ORIGINAL_SCENE_RESET_SETTINGS_H
#include "marvel_original_camera_reset_lifecycle.h"
typedef struct MarvelOriginalSceneShakeOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_disable_camera_shake_field)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_game_cameras)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    /* Original #12886 is direct camera backing field store. */
    bool (*write_camera_disable_shake_field)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*bind_camera_reset_ops)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalCameraResetOps **);
} MarvelOriginalSceneShakeOps;
#define MSS_VALID(r) marvel_original_representative_valid(r)
#define MSS_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene(o->ctx,scene))
/* Original nonvirtual #12952 exact two original operations on same
 * R186 shared camera state, no camera movement or fader operation. */
static inline MarvelOriginalRepresentativeResult marvel_original_camera_clear_shake(
    MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraResetOps *r)
{
    if(!marvel_original_camera_reset_owned(camera,r))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalScreenVec2 z;
#define MCS_CALL(op,...) (r->op&&r->op(r->ctx,__VA_ARGS__)&&marvel_original_camera_reset_owned(camera,r))
    return MCS_CALL(vector2_zero,&z)&&MCS_CALL(set_shake_offset,camera,z)&&
        MCS_CALL(write_float_field,camera,MARVEL_ORIGINAL_CAMERA_SHAKE_TIMER_1EA8,0.0f)?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
#undef MCS_CALL
}
static inline bool mss_each_camera(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneShakeOps *o,bool clear,bool value)
{
    MarvelOriginalRepresentativeRef list={0},en={0},camera={0};
    if(!MSS_CALL(get_game_cameras,scene,&list)||!MSS_VALID(list)||!MSS_CALL(get_enumerator,list,&en)||!MSS_VALID(en))
        return false;
    bool complete=false,more;
    for(;;){
        if(!MSS_CALL(move_next,en,&more))break;
        if(!more){complete=true;break;}
        if(!MSS_CALL(get_current,en,&camera)||!MSS_VALID(camera))break;
        if(clear){
            const MarvelOriginalCameraResetOps *r=NULL;
            if(!MSS_CALL(bind_camera_reset_ops,camera,&r)||
                marvel_original_camera_clear_shake(camera,r)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!o->owns_scene(o->ctx,scene))break;
        }else if(!MSS_CALL(write_camera_disable_shake_field,camera,value))break;
    }
    bool disposed=MSS_CALL(dispose,en);return complete&&disposed;
}
/* Original Scene2d #13196 independent actual enumeration. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_clear_general_camera_shake(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneShakeOps *o)
{
    if(!o||!o->owns_scene||!MSS_VALID(scene)||!o->owns_scene(o->ctx,scene))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return mss_each_camera(scene,o,true,false)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* Original #13137 field store, retained camera enumeration and if
 * disabled, original independent ClearGeneralCameraShake call. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_set_disable_camera_shake(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneShakeOps *o,bool value)
{
    if(!o||!o->owns_scene||!MSS_VALID(scene)||!o->owns_scene(o->ctx,scene))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!MSS_CALL(write_disable_camera_shake_field,scene,value)||!mss_each_camera(scene,o,false,value)||
       (value&&marvel_original_scene_clear_general_camera_shake(scene,o)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MSS_CALL
typedef enum MarvelOriginalSceneAmbientOverlay {
    MARVEL_ORIGINAL_SCENE_BACKGROUND_AMBIENT,
    MARVEL_ORIGINAL_SCENE_FOREGROUND_AMBIENT
} MarvelOriginalSceneAmbientOverlay;
typedef struct MarvelOriginalSceneAmbientOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_overlay_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneAmbientOverlay,MarvelOriginalRepresentativeRef *);
    bool (*write_overlay_ambient_color)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraColor);
} MarvelOriginalSceneAmbientOps;
#define MSA_CALL(op,...) (a->op&&a->op(a->ctx,__VA_ARGS__)&&a->owns_scene(a->ctx,scene))
/* Original #13127/#13129 with corresponding actual Playfield backing
 * getters #13130/#13131 and #16514/#16516; actual overlay field setter
 * #17643, no synthetic overlay or renderer operation. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_set_ambient_color(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneAmbientOps *a,MarvelOriginalSceneAmbientOverlay which,MarvelOriginalCameraColor color)
{
    if(!a||!a->owns_scene||!MSS_VALID(scene)||!a->owns_scene(a->ctx,scene)||
       (which!=MARVEL_ORIGINAL_SCENE_BACKGROUND_AMBIENT&&which!=MARVEL_ORIGINAL_SCENE_FOREGROUND_AMBIENT))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef playfield={0},overlay={0};
    return MSA_CALL(get_playfield,scene,&playfield)&&MSS_VALID(playfield)&&MSA_CALL(get_overlay_field,playfield,which,&overlay)&&
        MSS_VALID(overlay)&&MSA_CALL(write_overlay_ambient_color,overlay,color)?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSA_CALL
typedef struct MarvelOriginalSceneResetSettingsRef {
    MarvelOriginalRepresentativeRef scene,actual_reset_occurrence;
} MarvelOriginalSceneResetSettingsRef;
typedef struct MarvelOriginalSceneResetSettingsOps {
    void *ctx;
    bool (*owns_settings_reset)(void *,const MarvelOriginalSceneResetSettingsRef *);
    bool (*write_speed_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*write_freeze_frame_duration)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*write_freeze_tile_animations)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_freeze_tile_speed_modifiers)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_main_shader)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_renderer_singleton)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_simple_shader)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_main_shader)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    /* Actual original IShader.CreateData virtual logical operation;
     * real provider only, no render/resource construction in fixture. */
    bool (*shader_create_data)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_main_shader_data)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_color_transparent)(void *,MarvelOriginalCameraColor *);
    bool (*get_audio_manager)(void *,MarvelOriginalRepresentativeRef *);
    /* Actual virtual AudioManagerBase.set_MusicDimVolume, logical
     * scalar setting only, no audio playback. */
    bool (*set_music_dim_volume)(void *,MarvelOriginalRepresentativeRef,float);
} MarvelOriginalSceneResetSettingsOps;
static inline bool msrs_owned(const MarvelOriginalSceneResetSettingsRef *r,const MarvelOriginalSceneResetSettingsOps *o)
{return r&&o&&o->owns_settings_reset&&MSS_VALID(r->scene)&&MSS_VALID(r->actual_reset_occurrence)&&o->owns_settings_reset(o->ctx,r);}
#define MSRS_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msrs_owned(r,o))
/* Original #13172 IL01d1–0258 (before R193 source reset events). */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_reset_settings(
    const MarvelOriginalSceneResetSettingsRef *r,const MarvelOriginalSceneResetSettingsOps *o,
    const MarvelOriginalSceneShakeOps *shake,const MarvelOriginalSceneAmbientOps *ambient)
{
    if(!msrs_owned(r,o)||!shake||shake->ctx!=o->ctx||!ambient||ambient->ctx!=o->ctx||
       !shake->owns_scene||!shake->owns_scene(shake->ctx,r->scene)||!ambient->owns_scene||!ambient->owns_scene(ambient->ctx,r->scene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef context={0},shader={0},renderer={0},data={0},audio={0};bool editor;MarvelOriginalCameraColor color;
    if(!MSRS_CALL(write_speed_ratio,r->scene,1.0f)||!MSRS_CALL(write_freeze_frame_duration,r->scene,0.0f)||
       marvel_original_scene_set_disable_camera_shake(r->scene,shake,false)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msrs_owned(r,o)||
       !MSRS_CALL(write_freeze_tile_animations,r->scene,false)||!MSRS_CALL(write_freeze_tile_speed_modifiers,r->scene,false)||
       !MSRS_CALL(get_context_manager,&context)||!MSS_VALID(context)||!MSRS_CALL(get_editor_mode,context,&editor))
        goto incomplete;
    if(!editor){
        if(!MSRS_CALL(get_main_shader,r->scene,&shader)||!marvel_original_representative_nullable(shader))goto incomplete;
        if(!shader.object&&(!MSRS_CALL(get_renderer_singleton,&renderer)||!MSS_VALID(renderer)||!MSRS_CALL(get_simple_shader,renderer,&shader)||
           !marvel_original_representative_nullable(shader)))goto incomplete;
        if(!MSRS_CALL(write_main_shader,r->scene,shader)||!MSRS_CALL(get_main_shader,r->scene,&shader)||!MSS_VALID(shader)||
           !MSRS_CALL(shader_create_data,shader,&data)||!marvel_original_representative_nullable(data)||
           !MSRS_CALL(write_main_shader_data,r->scene,data))goto incomplete;
    }
    if(!MSRS_CALL(get_color_transparent,&color)||marvel_original_scene_set_ambient_color(r->scene,ambient,MARVEL_ORIGINAL_SCENE_BACKGROUND_AMBIENT,color)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msrs_owned(r,o)||
       !MSRS_CALL(get_color_transparent,&color)||marvel_original_scene_set_ambient_color(r->scene,ambient,MARVEL_ORIGINAL_SCENE_FOREGROUND_AMBIENT,color)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msrs_owned(r,o)||
       !MSRS_CALL(get_audio_manager,&audio)||!MSS_VALID(audio)||!MSRS_CALL(set_music_dim_volume,audio,1.0f))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSRS_CALL
#undef MSS_VALID
#endif

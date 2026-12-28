#ifndef MARVEL_ORIGINAL_SCENE_CONSTRUCTOR_PREFIX_H
#define MARVEL_ORIGINAL_SCENE_CONSTRUCTOR_PREFIX_H
#include "marvel_original_scene_ready.h"
#include "marvel_original_scene_get_player.h"
#include "marvel_original_scene_screen_visibility.h"
#include "marvel_original_camera_reset_lifecycle.h"
typedef struct MarvelOriginalSceneHudTypeOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*virtual_hud_uninit)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    /* Actual System.String.op_Inequality(typeName, literal empty). */
    bool (*string_not_equal_empty)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*helpers_get_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*activator_create_instance)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*cast_game_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_serializing)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*virtual_hud_init)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneHudTypeOps;
#define MSCT_VALID(x) marvel_original_representative_valid(x)
#define MSHT_CALL(op,...) (h->op&&h->op(h->ctx,__VA_ARGS__)&&h->owns_scene(h->ctx,scene))
/* Original #13104 actual HUD replacement. No invented default HUD
 * or fallback type, original editor and serializing gates. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_set_hud_type(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneHudTypeOps *h,MarvelOriginalRepresentativeRef name)
{
    if(!h||!h->owns_scene||!MSCT_VALID(scene)||!h->owns_scene(h->ctx,scene)||!marvel_original_representative_nullable(name))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef hud={0},null={0},type={0},made={0},cast={0},manager={0};bool nonempty,editor,serializing;
    if(!MSHT_CALL(get_hud,scene,&hud)||!marvel_original_representative_nullable(hud))goto incomplete;
    if(hud.object&&(!MSHT_CALL(get_hud,scene,&hud)||!MSCT_VALID(hud)||!MSHT_CALL(virtual_hud_uninit,hud)||!MSHT_CALL(write_hud,scene,null)))goto incomplete;
    if(!MSHT_CALL(string_not_equal_empty,name,&nonempty))goto incomplete;
    if(!nonempty)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    if(!MSHT_CALL(helpers_get_type,name,&type)||!MSCT_VALID(type)||!MSHT_CALL(activator_create_instance,type,&made)||
       !marvel_original_representative_nullable(made)||!MSHT_CALL(cast_game_hud,made,&cast)||!marvel_original_representative_nullable(cast)||
       made.object!=cast.object||made.lifetime!=cast.lifetime||!MSHT_CALL(write_hud,scene,cast)||
       !MSHT_CALL(get_context_manager,&manager)||!MSCT_VALID(manager)||!MSHT_CALL(get_editor_mode,manager,&editor))goto incomplete;
    if(editor){
        if(!MSHT_CALL(get_context_manager,&manager)||!MSCT_VALID(manager)||!MSHT_CALL(get_serializing,manager,&serializing))goto incomplete;
        if(!serializing&&(!MSHT_CALL(get_hud,scene,&hud)||!MSCT_VALID(hud)||!MSHT_CALL(virtual_hud_init,hud)))goto incomplete;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSHT_CALL
typedef enum MarvelOriginalSceneCtorObjectField {
    MSCTOR_MUTEX_1EFF, MSCTOR_SPAWN_LOCK_LIST_1F04, MSCTOR_OBJECT_DATA_LIST_1F10,
    MSCTOR_PLAYER_MAP_1F11, MSCTOR_TYPE_CACHE_MAP_1F12, MSCTOR_FAILSAFE_QUEUE_1F13,
    MSCTOR_GO_FOLDER_1F19, MSCTOR_REGISTRY_1F34, MSCTOR_UNTAGGED_1F35,
    MSCTOR_GAME_CAMERAS_1F33, MSCTOR_GROUPS_1F1A, MSCTOR_GROUPS_BY_TYPES_1F36,
    MSCTOR_COLLISION_MANAGER_1F2B
} MarvelOriginalSceneCtorObjectField;
typedef enum MarvelOriginalSceneCtorStringField {MSCTOR_PLAYFIELD_PATH_1EFB,MSCTOR_BASE_SCENE_NAME_1F08,MSCTOR_NAME_1F45} MarvelOriginalSceneCtorStringField;
typedef enum MarvelOriginalSceneCtorBoolField {
    MSCTOR_SPAWNER_ENABLED_1F0F,MSCTOR_EDITOR_LOCK_BASE_1F20,MSCTOR_EDITOR_FAKE_PERSPECTIVE_1F21,
    MSCTOR_EDITOR_LOCK_CAMERA_1F22,MSCTOR_CAN_CLEANUP_PLAYERS_1F26
} MarvelOriginalSceneCtorBoolField;
typedef struct MarvelOriginalSceneConstructorRef {
    MarvelOriginalRepresentativeRef scene,actual_constructor_occurrence;
} MarvelOriginalSceneConstructorRef;
typedef struct MarvelOriginalSceneConstructorOps {
    void *ctx;
    bool (*owns_constructor)(void *,const MarvelOriginalSceneConstructorRef *);
    bool (*write_empty_string_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneCtorStringField);
    bool (*write_bool_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneCtorBoolField,bool);
    /* Actual typed original constructors chosen by exact field/source
     * TypeSpec; original provider, not a generic replacement object. */
    bool (*new_source_object)(void *,MarvelOriginalSceneCtorObjectField,MarvelOriginalRepresentativeRef *);
    bool (*write_source_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneCtorObjectField,MarvelOriginalRepresentativeRef);
    bool (*context_base_ctor)(void *,MarvelOriginalRepresentativeRef);
    bool (*vector2_ctor)(void *,float,float,MarvelOriginalScreenVec2 *);
    bool (*set_offset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2);
    bool (*color_ctor)(void *,int32_t,int32_t,int32_t,int32_t,MarvelOriginalCameraColor *);
    bool (*set_background_color)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalCameraColor);
    bool (*set_camera_type)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*set_started)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_engine_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_default_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*set_playfield_null)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_speed_ratio)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*set_forced_tint_null)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_static_open_scenes)(void *,MarvelOriginalRepresentativeRef *);
    bool (*monitor_enter)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*monitor_exit)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_loading_base_scenes)(void *,bool *);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_serializing)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*open_scenes_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*write_active_scene_volatile)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneConstructorOps;
typedef enum MarvelOriginalSceneCtorPrefixResult {
    MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_UNAVAILABLE,
    MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE,
    MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_AWAITING_EMPTY_PIXEL
} MarvelOriginalSceneCtorPrefixResult;
static inline bool msctor_owned(const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneConstructorOps*o)
{return r&&o&&o->owns_constructor&&MSCT_VALID(r->scene)&&MSCT_VALID(r->actual_constructor_occurrence)&&o->owns_constructor(o->ctx,r);}
#define MSCTOR_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msctor_owned(r,o))
static inline bool msctor_object(const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneConstructorOps*o,MarvelOriginalSceneCtorObjectField k)
{
    MarvelOriginalRepresentativeRef value={0};
    return MSCTOR_CALL(new_source_object,k,&value)&&MSCT_VALID(value)&&MSCTOR_CALL(write_source_object,r->scene,k,value);
}
/* Original #13022 IL0000–0192 logical instance constructor prefix.
 * Stops before original static transparent-pixel resource branch.
 * Scoped completion is NOT actual constructor source return. */
static inline MarvelOriginalSceneCtorPrefixResult marvel_original_scene_constructor_prefix(
    const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneConstructorOps*o,const MarvelOriginalSceneHudTypeOps*h,
    MarvelOriginalSceneReadyOwner*ready,const MarvelOriginalSceneReadyRef*ready_ref,const MarvelOriginalSceneReadyOps*ready_ops)
{
    if(!msctor_owned(r,o)||!h||h->ctx!=o->ctx||!h->owns_scene||!ready||!ready_ref||
       ready_ref->scene!=r->scene.object||ready_ref->lifetime!=r->scene.lifetime||!ready_ops||ready_ops->ctx!=o->ctx)
        return MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_UNAVAILABLE;
    MarvelOriginalRepresentativeRef settings={0},name={0},lock={0},list={0},manager={0},null={0};MarvelOriginalScreenVec2 zero;MarvelOriginalCameraColor color;
    if(!MSCTOR_CALL(write_empty_string_field,r->scene,MSCTOR_PLAYFIELD_PATH_1EFB)||!msctor_object(r,o,MSCTOR_MUTEX_1EFF)||
       !msctor_object(r,o,MSCTOR_SPAWN_LOCK_LIST_1F04)||!MSCTOR_CALL(write_empty_string_field,r->scene,MSCTOR_BASE_SCENE_NAME_1F08)||
       !MSCTOR_CALL(write_bool_field,r->scene,MSCTOR_SPAWNER_ENABLED_1F0F,true)||
       !msctor_object(r,o,MSCTOR_OBJECT_DATA_LIST_1F10)||!msctor_object(r,o,MSCTOR_PLAYER_MAP_1F11)||
       !msctor_object(r,o,MSCTOR_TYPE_CACHE_MAP_1F12)||!msctor_object(r,o,MSCTOR_FAILSAFE_QUEUE_1F13)||
       !msctor_object(r,o,MSCTOR_GO_FOLDER_1F19))goto incomplete;
    for(int k=MSCTOR_EDITOR_LOCK_BASE_1F20;k<=MSCTOR_CAN_CLEANUP_PLAYERS_1F26;++k)
        if(!MSCTOR_CALL(write_bool_field,r->scene,(MarvelOriginalSceneCtorBoolField)k,true))goto incomplete;
    if(!msctor_object(r,o,MSCTOR_REGISTRY_1F34)||!msctor_object(r,o,MSCTOR_UNTAGGED_1F35)||
       !MSCTOR_CALL(write_empty_string_field,r->scene,MSCTOR_NAME_1F45)||!MSCTOR_CALL(context_base_ctor,r->scene)||
       !MSCTOR_CALL(vector2_ctor,0.0f,0.0f,&zero)||!MSCTOR_CALL(set_offset,r->scene,zero)||
       !MSCTOR_CALL(color_ctor,6,44,58,255,&color)||!MSCTOR_CALL(set_background_color,r->scene,color)||
       !MSCTOR_CALL(set_camera_type,r->scene,0)||!MSCTOR_CALL(set_started,r->scene,false)||
       !msctor_object(r,o,MSCTOR_GAME_CAMERAS_1F33)||
       !h->write_hud||!h->owns_scene(h->ctx,r->scene)||!h->write_hud(h->ctx,r->scene,null)||!h->owns_scene(h->ctx,r->scene)||!msctor_owned(r,o)||
       !MSCTOR_CALL(get_engine_settings,&settings)||!MSCT_VALID(settings)||!MSCTOR_CALL(get_default_hud,settings,&name)||
       !marvel_original_representative_nullable(name)||marvel_original_scene_set_hud_type(r->scene,h,name)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !msctor_owned(r,o)||!MSCTOR_CALL(set_playfield_null,r->scene)||!MSCTOR_CALL(write_speed_ratio,r->scene,1.0f)||
       !msctor_object(r,o,MSCTOR_GROUPS_1F1A)||!msctor_object(r,o,MSCTOR_GROUPS_BY_TYPES_1F36)||!msctor_object(r,o,MSCTOR_COLLISION_MANAGER_1F2B)||
       marvel_original_scene_ready_construct(ready,ready_ref,ready_ops)!=MARVEL_ORIGINAL_SCENE_READY_RETURNED||!msctor_owned(r,o)||
       !MSCTOR_CALL(set_forced_tint_null,r->scene)||!MSCTOR_CALL(get_static_open_scenes,&lock)||!MSCT_VALID(lock)||
       !o->monitor_enter||!o->monitor_exit)goto incomplete;
    bool acquired=false,loading,serializing;
    bool complete=o->monitor_enter(o->ctx,lock,&acquired)&&acquired&&msctor_owned(r,o);
    if(complete){
        complete=MSCTOR_CALL(get_loading_base_scenes,&loading);
        if(complete&&!loading){
            complete=MSCTOR_CALL(get_context_manager,&manager)&&MSCT_VALID(manager)&&MSCTOR_CALL(get_serializing,manager,&serializing);
            if(complete&&!serializing)
                complete=MSCTOR_CALL(get_static_open_scenes,&list)&&MSCT_VALID(list)&&MSCTOR_CALL(open_scenes_add,list,r->scene)&&MSCTOR_CALL(write_active_scene_volatile,r->scene);
        }
    }
    if(acquired){bool exited=o->monitor_exit(o->ctx,lock);complete=complete&&exited&&msctor_owned(r,o);}
    if(!complete)goto incomplete;
    return MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_AWAITING_EMPTY_PIXEL;
incomplete:return MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_INCOMPLETE;
}
#undef MSCTOR_CALL
#undef MSCT_VALID
#endif

#ifndef MARVEL_ORIGINAL_SCENE_INIT_BEFORE_RESET_H
#define MARVEL_ORIGINAL_SCENE_INIT_BEFORE_RESET_H
/* Requires exact optional R197 neutral object-rebind extraction. */
#include "marvel_original_scene_reset_prefix.h"
#include "marvel_original_scene_init_prefix.h"
#include "marvel_original_scene_screen_visibility.h"
typedef struct MarvelOriginalCollisionInitOps {
    void *ctx;
    bool (*owns_manager)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_collision_type_cache_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_dictionary)(void *,MarvelOriginalRepresentativeRef);
    /* Real Type.GetTypeFromHandle of original CollisionFlag token
     * 0x02000a3e, Enum.GetValues and Enumerable.Cast; no hardcode. */
    bool (*get_collision_flag_type)(void *,MarvelOriginalRepresentativeRef *);
    bool (*enum_get_values)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*cast_collision_flags)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current_flag)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*new_rigid_body_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*dictionary_add)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef);
} MarvelOriginalCollisionInitOps;
#define MCI_VALID(r) marvel_original_representative_valid(r)
#define MCI_CALL(op,...) (c->op&&c->op(c->ctx,__VA_ARGS__)&&c->owns_manager(c->ctx,manager))
/* Original #13533, rebuild actual flag keys and fresh ListOfUnique
 * values; no actual physics bodies, collisions or native activity. */
static inline MarvelOriginalRepresentativeResult marvel_original_collision_manager_init(
    MarvelOriginalRepresentativeRef manager,const MarvelOriginalCollisionInitOps *c)
{
    if(!c||!c->owns_manager||!MCI_VALID(manager)||!c->owns_manager(c->ctx,manager))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0},type={0},values={0},cast={0},en={0},list={0};
    if(!MCI_CALL(get_collision_type_cache_field,manager,&map)||!MCI_VALID(map)||!MCI_CALL(clear_dictionary,map)||
       !MCI_CALL(get_collision_flag_type,&type)||!MCI_VALID(type)||!MCI_CALL(enum_get_values,type,&values)||!MCI_VALID(values)||
       !MCI_CALL(cast_collision_flags,values,&cast)||!MCI_VALID(cast)||!MCI_CALL(get_enumerator,cast,&en)||!MCI_VALID(en))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool done=false,more;int32_t flag;
    for(;;){
        if(!MCI_CALL(move_next,en,&more))break;
        if(!more){done=true;break;}
        if(!MCI_CALL(get_current_flag,en,&flag)||!MCI_CALL(get_collision_type_cache_field,manager,&map)||!MCI_VALID(map)||
           !MCI_CALL(new_rigid_body_list,&list)||!MCI_VALID(list)||!MCI_CALL(dictionary_add,map,flag,list))break;
    }
    bool disposed=MCI_CALL(dispose,en);return done&&disposed?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MCI_CALL
typedef struct MarvelOriginalSceneInitViewReceipt {
    MarvelOriginalRepresentativeRef scene,actual_init_occurrence,actual_view_resource_occurrence,actual_hud_views,actual_wipe_views;
    uint32_t original_method,begin_il,end_il;
    bool source_completed;
} MarvelOriginalSceneInitViewReceipt;
typedef struct MarvelOriginalSceneInitBeforeResetOps {
    void *ctx;
    bool (*owns_init_occurrence)(void *,const MarvelOriginalSceneInitPrefixRef *);
    /* Actual earlier original resource operations and actual retained
     * arrays, source loop/count/constructors and prior source prefix
     * completed. A structural receipt alone is never enough. */
    bool (*owns_actual_view_completion)(void *,const MarvelOriginalSceneInitPrefixRef *,const MarvelOriginalSceneInitViewReceipt *);
    bool (*read_initialized_field)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_collision_manager)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*bind_collision_init)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalCollisionInitOps **);
    bool (*get_game_object_pool_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*load_playfield)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_registry)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*bind_registry_clear)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalRegistryClearOps **);
    bool (*get_object_list_mutex)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*monitor_enter)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*monitor_exit)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_game_object_data_list)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*objects_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*objects_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*objects_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*objects_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*bind_actor_scene_setter)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalGameObjectSceneOps **);
    bool (*playfield_init)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_object_data_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_go_layer)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_engine_settings)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_default_camera_template)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Original String.Concat("Actor2d\\", actual template). */
    bool (*concat_actor2d_path)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*vector2_zero)(void *,MarvelOriginalScreenVec2 *);
    bool (*create_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,MarvelOriginalScreenVec2,MarvelOriginalRepresentativeRef *);
    bool (*get_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_paris_object_initialized)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*virtual_hud_init)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_minimap_override)(void *,MarvelOriginalRepresentativeRef *);
    bool (*clear_minimap_override)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_renderer)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_graphics_device)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Actual delegate target Scene and original GraphicsDeviceReset
     * #13193; genuine event owner, no live event registered here. */
    bool (*new_device_reset_delegate)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*add_device_reset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneInitBeforeResetOps;
typedef enum MarvelOriginalSceneInitBeforeResetResult {
    MARVEL_ORIGINAL_SCENE_INIT_BEFORE_RESET_UNAVAILABLE,
    MARVEL_ORIGINAL_SCENE_INIT_BEFORE_RESET_INCOMPLETE,
    MARVEL_ORIGINAL_SCENE_INIT_ALREADY_INITIALIZED_SOURCE_THROW,
    MARVEL_ORIGINAL_SCENE_INIT_AWAITING_SOURCE_RESET
} MarvelOriginalSceneInitBeforeResetResult;
static inline bool msibr_owned(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitBeforeResetOps *o)
{return r&&o&&o->owns_init_occurrence&&MCI_VALID(r->scene)&&MCI_VALID(r->actual_init_occurrence)&&o->owns_init_occurrence(o->ctx,r);}
static inline bool msibr_same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
static inline bool marvel_original_scene_init_view_receipt_qualifies(const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitBeforeResetOps *o,const MarvelOriginalSceneInitViewReceipt *v)
{
    return r&&o&&o->owns_actual_view_completion&&v&&msibr_same(r->scene,v->scene)&&msibr_same(r->actual_init_occurrence,v->actual_init_occurrence)&&
        MCI_VALID(v->actual_view_resource_occurrence)&&!msibr_same(v->actual_view_resource_occurrence,r->actual_init_occurrence)&&
        MCI_VALID(v->actual_hud_views)&&MCI_VALID(v->actual_wipe_views)&&!msibr_same(v->actual_hud_views,v->actual_wipe_views)&&
        v->original_method==13169u&&v->begin_il==0x0055u&&v->end_il==0x0128u&&v->source_completed&&msibr_owned(r,o)&&
        o->owns_actual_view_completion(o->ctx,r,v);
}
typedef struct MarvelOriginalSceneInitRebindAuthority {
    const MarvelOriginalSceneInitPrefixRef *r;
    const MarvelOriginalSceneInitBeforeResetOps *o;
} MarvelOriginalSceneInitRebindAuthority;
static inline bool msibr_rebind_owned(const void *v)
{
    const MarvelOriginalSceneInitRebindAuthority *a=v;
    return a&&msibr_owned(a->r,a->o);
}
#define MSIBR_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msibr_owned(r,o))
/* #13169 IL0128–0264, only after real graphics-source receipt. Never
 * invokes actual virtual Scene.Reset and never sets _initialized. */
static inline MarvelOriginalSceneInitBeforeResetResult marvel_original_scene_init_before_reset(
    const MarvelOriginalSceneInitPrefixRef *r,const MarvelOriginalSceneInitBeforeResetOps *o,const MarvelOriginalSceneInitViewReceipt *view)
{
    if(!marvel_original_scene_init_view_receipt_qualifies(r,o,view))return MARVEL_ORIGINAL_SCENE_INIT_BEFORE_RESET_UNAVAILABLE;
    bool initialized,editor;MarvelOriginalRepresentativeRef collision={0},pool={0},playfield={0},registry={0},context={0},list={0},layer={0},settings={0},
        name={0},path={0},ignored={0},hud={0},minimap={0},renderer={0},device={0},delegate={0};
    if(!MSIBR_CALL(read_initialized_field,r->scene,&initialized))goto incomplete;
    if(initialized)return MARVEL_ORIGINAL_SCENE_INIT_ALREADY_INITIALIZED_SOURCE_THROW;
    /* Original nonvirtual Context.Init #19966 and actual
     * GameObjectPoolManager.Init #12980 are literal ret. */
    const MarvelOriginalCollisionInitOps *c=NULL;
    if(!MSIBR_CALL(get_collision_manager,r->scene,&collision)||!MCI_VALID(collision)||!MSIBR_CALL(bind_collision_init,collision,&c)||!c||
       marvel_original_collision_manager_init(collision,c)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msibr_owned(r,o)||
       !MSIBR_CALL(get_game_object_pool_manager,&pool)||!MCI_VALID(pool)||
       !MSIBR_CALL(get_playfield,r->scene,&playfield)||!marvel_original_representative_nullable(playfield)||
       (!playfield.object&&!MSIBR_CALL(load_playfield,r->scene))||
       !MSIBR_CALL(get_registry,r->scene,&registry)||!MCI_VALID(registry))goto incomplete;
    const MarvelOriginalRegistryClearOps *rc=NULL;
    if(!MSIBR_CALL(bind_registry_clear,registry,&rc)||!rc||marvel_original_registry_clear_all(registry,rc)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msibr_owned(r,o))goto incomplete;
    MarvelOriginalSceneInitRebindAuthority authority={r,o};
    MarvelOriginalSceneObjectRebindOps rebind={o->ctx,&authority,msibr_rebind_owned,o->get_object_list_mutex,o->monitor_enter,o->monitor_exit,
       o->get_game_object_data_list,o->objects_enumerator,o->objects_next,o->objects_current,o->objects_dispose,o->get_game_object,o->bind_actor_scene_setter};
    if(!marvel_original_scene_rebind_objects(r->scene,&rebind)||
       !MSIBR_CALL(get_playfield,r->scene,&playfield)||!MCI_VALID(playfield)||!MSIBR_CALL(playfield_init,playfield)||
       !MSIBR_CALL(get_context_manager,&context)||!MCI_VALID(context)||!MSIBR_CALL(get_editor_mode,context,&editor))goto incomplete;
    if(editor){
        int32_t count;MarvelOriginalScreenVec2 zero;
        if(!MSIBR_CALL(get_game_object_data_list,r->scene,&list)||!MCI_VALID(list)||!MSIBR_CALL(get_object_data_count,list,&count)||count<0)goto incomplete;
        if(!count&&(!MSIBR_CALL(get_playfield,r->scene,&playfield)||!MCI_VALID(playfield)||!MSIBR_CALL(get_go_layer,playfield,&layer)||!MCI_VALID(layer)||
           !MSIBR_CALL(get_engine_settings,&settings)||!MCI_VALID(settings)||!MSIBR_CALL(get_default_camera_template,settings,&name)||
           !marvel_original_representative_nullable(name)||!MSIBR_CALL(concat_actor2d_path,name,&path)||!MCI_VALID(path)||
           !MSIBR_CALL(vector2_zero,&zero)||!MSIBR_CALL(create_object,layer,path,zero,&ignored)||!marvel_original_representative_nullable(ignored)))goto incomplete;
    }
    if(!MSIBR_CALL(get_hud,r->scene,&hud)||!marvel_original_representative_nullable(hud))goto incomplete;
    if(hud.object){
        if(!MSIBR_CALL(get_hud,r->scene,&hud)||!MCI_VALID(hud)||!MSIBR_CALL(get_paris_object_initialized,hud,&initialized))goto incomplete;
        if(!initialized&&(!MSIBR_CALL(get_hud,r->scene,&hud)||!MCI_VALID(hud)||!MSIBR_CALL(virtual_hud_init,hud)))goto incomplete;
    }
    if(!MSIBR_CALL(get_minimap_override,&minimap)||!MCI_VALID(minimap)||!MSIBR_CALL(clear_minimap_override,minimap)||
       !MSIBR_CALL(get_renderer,&renderer)||!MCI_VALID(renderer)||!MSIBR_CALL(get_graphics_device,renderer,&device)||!MCI_VALID(device)||
       !MSIBR_CALL(new_device_reset_delegate,r->scene,&delegate)||!MCI_VALID(delegate)||!MSIBR_CALL(add_device_reset,device,delegate))goto incomplete;
    return MARVEL_ORIGINAL_SCENE_INIT_AWAITING_SOURCE_RESET;
incomplete:return MARVEL_ORIGINAL_SCENE_INIT_BEFORE_RESET_INCOMPLETE;
}
#undef MSIBR_CALL
#undef MCI_VALID
#endif

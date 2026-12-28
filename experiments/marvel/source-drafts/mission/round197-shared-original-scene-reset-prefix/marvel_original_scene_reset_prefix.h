#ifndef MARVEL_ORIGINAL_SCENE_RESET_PREFIX_H
#define MARVEL_ORIGINAL_SCENE_RESET_PREFIX_H
#include "marvel_original_scene_cache_reset.h"
#include "marvel_original_scene_spawn_lock.h"
#include "marvel_original_scene_repopulate_groups.h"
/* #13092/#13093/#13089 shared logical pause source. Actual HUD.Paused
 * setter #13270 has original Menu ActionSet reset, qualified callback
 * only, not actual input. */
typedef struct MarvelOriginalScenePauseOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_network_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_is_connected)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_has_remote_players)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_hud_paused)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*set_hud_paused)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*read_pause_disabled_field)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*write_pause_disabled_field)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalScenePauseOps;
#define MSP_VALID(r) marvel_original_representative_valid(r)
#define MSP_CALL(op,...) (p->op&&p->op(p->ctx,__VA_ARGS__)&&p->owns_scene(p->ctx,scene))
static inline bool msp_owned(MarvelOriginalRepresentativeRef scene,const MarvelOriginalScenePauseOps *p)
{return p&&p->owns_scene&&MSP_VALID(scene)&&p->owns_scene(p->ctx,scene);}
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_paused(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalScenePauseOps *p,bool *out)
{
    if(!out||!msp_owned(scene,p))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef network={0},hud={0};bool connected,remote,paused;
    if(!MSP_CALL(get_network_manager,&network)||!MSP_VALID(network)||!MSP_CALL(get_is_connected,network,&connected))goto incomplete;
    if(connected){
        if(!MSP_CALL(get_network_manager,&network)||!MSP_VALID(network)||!MSP_CALL(get_has_remote_players,network,&remote))goto incomplete;
        if(remote){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    }
    if(!MSP_CALL(get_hud,scene,&hud)||!marvel_original_representative_nullable(hud))goto incomplete;
    if(!hud.object){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!MSP_CALL(get_hud,scene,&hud)||!MSP_VALID(hud)||!MSP_CALL(get_hud_paused,hud,&paused))goto incomplete;
    *out=paused;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
static inline MarvelOriginalRepresentativeResult marvel_original_scene_set_paused(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalScenePauseOps *p,bool value)
{
    if(!msp_owned(scene,p))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool disabled;MarvelOriginalRepresentativeRef hud={0};
    if(value){
        if(!MSP_CALL(read_pause_disabled_field,scene,&disabled))goto incomplete;
        if(disabled)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    if(!MSP_CALL(get_hud,scene,&hud)||!marvel_original_representative_nullable(hud))goto incomplete;
    if(hud.object&&(!MSP_CALL(get_hud,scene,&hud)||!MSP_VALID(hud)||!MSP_CALL(set_hud_paused,hud,value)))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
static inline MarvelOriginalRepresentativeResult marvel_original_scene_set_pause_disabled(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalScenePauseOps *p,bool value)
{
    if(!msp_owned(scene,p))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool disabled,paused;
    if(!MSP_CALL(write_pause_disabled_field,scene,value)||!MSP_CALL(read_pause_disabled_field,scene,&disabled))goto incomplete;
    if(disabled){
        if(marvel_original_scene_get_paused(scene,p,&paused)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)goto incomplete;
        if(paused&&marvel_original_scene_set_paused(scene,p,false)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)goto incomplete;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSP_CALL
typedef struct MarvelOriginalGameObjectSceneOps {
    void *ctx;
    bool (*owns_actor)(void *,MarvelOriginalRepresentativeRef);
    bool (*read_scene_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*unregister)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_scene_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid *);
    bool (*register_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid);
} MarvelOriginalGameObjectSceneOps;
#define MGOS_CALL(op,...) (a->op&&a->op(a->ctx,__VA_ARGS__)&&a->owns_actor(a->ctx,actor))
/* Original #9360 GameObject2d.set_Scene. Even same Scene unregisters
 * before store and registers afterwards; no same-reference skip. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_set_scene(
    MarvelOriginalRepresentativeRef actor,const MarvelOriginalGameObjectSceneOps *a,MarvelOriginalRepresentativeRef scene)
{
    if(!a||!a->owns_actor||!MSP_VALID(actor)||!a->owns_actor(a->ctx,actor)||!marvel_original_representative_nullable(scene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef current={0};MarvelOriginalGroupGuid id;
    if(!MGOS_CALL(read_scene_field,actor,&current)||!marvel_original_representative_nullable(current)||
       (current.object&&!MGOS_CALL(unregister,actor,false))||!MGOS_CALL(write_scene_field,actor,scene)||
       !MGOS_CALL(read_scene_field,actor,&current)||!marvel_original_representative_nullable(current)||
       (current.object&&(!MGOS_CALL(get_id,actor,&id)||!MGOS_CALL(register_id,actor,id))))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MGOS_CALL
typedef struct MarvelOriginalRegistryClearOps {
    void *ctx;
    bool (*owns_registry)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_objects_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_dictionary)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalRegistryClearOps;
/* Original #17879 ClearAll only actual objects backing dictionary. */
static inline MarvelOriginalRepresentativeResult marvel_original_registry_clear_all(
    MarvelOriginalRepresentativeRef registry,const MarvelOriginalRegistryClearOps *o)
{
    if(!o||!o->owns_registry||!MSP_VALID(registry)||!o->owns_registry(o->ctx,registry))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0};
    return o->get_objects_field&&o->get_objects_field(o->ctx,registry,&map)&&MSP_VALID(map)&&o->owns_registry(o->ctx,registry)&&
        o->clear_dictionary&&o->clear_dictionary(o->ctx,map)&&o->owns_registry(o->ctx,registry)?
        MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
typedef struct MarvelOriginalSceneResetPrefixRef {
    MarvelOriginalRepresentativeRef scene,actual_reset_occurrence;
} MarvelOriginalSceneResetPrefixRef;
typedef struct MarvelOriginalSceneResetPrefixOps {
    void *ctx;
    bool (*owns_reset_prefix)(void *,const MarvelOriginalSceneResetPrefixRef *);
    bool (*write_request_spawner_check)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_animation_messages_disabled)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_started)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_player_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_players)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*players_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*players_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*players_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*players_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*virtual_reset_in_between_levels)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_spawner_enabled_on_start)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_objects_disabling_spawns_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_spawn_requests)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_game_info_singleton)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_is_level_start_cutscene_disabled)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*write_attempted_to_spawn_players_once)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*get_players_map_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_players_map)(void *,MarvelOriginalRepresentativeRef);
    /* Exact original volatile static Active write; source owner only,
     * never an active root/scene operation in this draft. */
    bool (*write_active_scene_volatile)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_sustain_looped_sounds)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_joining_network_game)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*write_alpha_mask_texture_null)(void *,MarvelOriginalRepresentativeRef);
    bool (*write_alpha_mask_invert)(void *,MarvelOriginalRepresentativeRef,bool);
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
} MarvelOriginalSceneResetPrefixOps;
static inline bool msrp_owned(const MarvelOriginalSceneResetPrefixRef *r,const MarvelOriginalSceneResetPrefixOps *o)
{return r&&o&&o->owns_reset_prefix&&MSP_VALID(r->scene)&&MSP_VALID(r->actual_reset_occurrence)&&o->owns_reset_prefix(o->ctx,r);}
#define MSRP_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msrp_owned(r,o))
static inline bool msrp_players(const MarvelOriginalSceneResetPrefixRef *r,const MarvelOriginalSceneResetPrefixOps *o)
{
    MarvelOriginalRepresentativeRef manager={0},list={0},en={0},player={0};
    if(!MSRP_CALL(get_player_manager,&manager)||!MSP_VALID(manager)||!MSRP_CALL(get_players,manager,&list)||!MSP_VALID(list)||
       !MSRP_CALL(players_enumerator,list,&en)||!MSP_VALID(en))return false;
    bool done=false,more;
    for(;;){
        if(!MSRP_CALL(players_next,en,&more))break;
        if(!more){done=true;break;}
        if(!MSRP_CALL(players_current,en,&player)||!MSP_VALID(player)||!MSRP_CALL(virtual_reset_in_between_levels,player))break;
    }
    bool disposed=MSRP_CALL(players_dispose,en);return done&&disposed;
}
static inline bool msrp_objects(const MarvelOriginalSceneResetPrefixRef *r,const MarvelOriginalSceneResetPrefixOps *o)
{
    MarvelOriginalRepresentativeRef mutex={0},list={0},en={0},data={0},actor={0};
    if(!MSRP_CALL(get_object_list_mutex,r->scene,&mutex)||!MSP_VALID(mutex)||!o->monitor_enter||!o->monitor_exit)return false;
    bool acquired=false,done=false,complete=o->monitor_enter(o->ctx,mutex,&acquired)&&acquired&&msrp_owned(r,o),more;
    if(complete&&MSRP_CALL(get_game_object_data_list,r->scene,&list)&&MSP_VALID(list)&&
       MSRP_CALL(objects_enumerator,list,&en)&&MSP_VALID(en)){
        for(;;){
            if(!MSRP_CALL(objects_next,en,&more))break;
            if(!more){done=true;break;}
            if(!MSRP_CALL(objects_current,en,&data)||!MSP_VALID(data)||!MSRP_CALL(get_game_object,data,&actor)||!marvel_original_representative_nullable(actor))break;
            if(actor.object){
                const MarvelOriginalGameObjectSceneOps *a=NULL;
                if(!MSRP_CALL(get_game_object,data,&actor)||!MSP_VALID(actor)||!MSRP_CALL(bind_actor_scene_setter,actor,&a)||!a||
                   marvel_original_game_object_set_scene(actor,a,r->scene)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msrp_owned(r,o))break;
            }
        }
        bool disposed=MSRP_CALL(objects_dispose,en);done=done&&disposed;
    }
    if(acquired){bool exited=o->monitor_exit(o->ctx,mutex);done=done&&exited&&msrp_owned(r,o);}
    return done;
}
/* Original #13172 IL0000–0132. Actual Context.Reset #19971 nonvirtual
 * literal ret, no separate external side effect. Source-only. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_reset_prefix(
    const MarvelOriginalSceneResetPrefixRef *r,const MarvelOriginalSceneResetPrefixOps *o,
    const MarvelOriginalSceneCacheRef *cache,const MarvelOriginalSceneCacheOps *cache_ops,
    const MarvelOriginalSpawnLockRef *spawn,const MarvelOriginalSpawnLockOps *spawn_ops,const MarvelOriginalScenePauseOps *pause)
{
    if(!msrp_owned(r,o)||!cache||!cache_ops||cache_ops->ctx!=o->ctx||cache->scene.object!=r->scene.object||cache->scene.lifetime!=r->scene.lifetime||
       !spawn||!spawn_ops||spawn_ops->ctx!=o->ctx||spawn->scene!=r->scene.object||spawn->scene_lifetime!=r->scene.lifetime||
       !pause||pause->ctx!=o->ctx||!msp_owned(r->scene,pause))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef requests={0},game={0},map={0},registry={0};bool enabled,disabled;
    if(!MSRP_CALL(write_request_spawner_check,r->scene,false)||!MSRP_CALL(write_animation_messages_disabled,r->scene,false)||!MSRP_CALL(write_started,r->scene,false)||
       marvel_original_scene_reset_cache(cache,cache_ops)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msrp_owned(r,o)||!msrp_players(r,o)||
       !MSRP_CALL(get_spawner_enabled_on_start,r->scene,&enabled)||
       marvel_original_scene_set_spawner_enabled(spawn,spawn_ops,enabled)!=MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED||!msrp_owned(r,o)||
       !MSRP_CALL(get_objects_disabling_spawns_field,r->scene,&requests)||!MSP_VALID(requests)||requests.object!=spawn->requests||
       requests.lifetime!=spawn->requests_lifetime||!MSRP_CALL(clear_spawn_requests,requests)||
       !MSRP_CALL(get_game_info_singleton,&game)||!MSP_VALID(game)||!MSRP_CALL(get_is_level_start_cutscene_disabled,game,&disabled))
        goto incomplete;
    if(disabled&&(marvel_original_scene_set_spawner_enabled(spawn,spawn_ops,true)!=MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED||!msrp_owned(r,o)))goto incomplete;
    /* #19971 Context.Reset is literal ret on this same actual object. */
    if(!MSRP_CALL(write_attempted_to_spawn_players_once,r->scene,false)||!MSRP_CALL(get_players_map_field,r->scene,&map)||!MSP_VALID(map)||
       !MSRP_CALL(clear_players_map,map)||marvel_original_scene_set_paused(r->scene,pause,false)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !msrp_owned(r,o)||marvel_original_scene_set_pause_disabled(r->scene,pause,false)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msrp_owned(r,o)||
       !MSRP_CALL(write_active_scene_volatile,r->scene)||!MSRP_CALL(write_sustain_looped_sounds,r->scene,false)||
       !MSRP_CALL(write_joining_network_game,r->scene,false)||!MSRP_CALL(write_alpha_mask_texture_null,r->scene)||!MSRP_CALL(write_alpha_mask_invert,r->scene,false)||
       !MSRP_CALL(get_registry,r->scene,&registry)||!MSP_VALID(registry))
        goto incomplete;
    const MarvelOriginalRegistryClearOps *ro=NULL;
    if(!MSRP_CALL(bind_registry_clear,registry,&ro)||!ro||marvel_original_registry_clear_all(registry,ro)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !msrp_owned(r,o)||!msrp_objects(r,o))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSRP_CALL
#undef MSP_VALID
#endif

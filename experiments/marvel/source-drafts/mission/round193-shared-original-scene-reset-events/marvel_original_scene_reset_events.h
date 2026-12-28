#ifndef MARVEL_ORIGINAL_SCENE_RESET_EVENTS_H
#define MARVEL_ORIGINAL_SCENE_RESET_EVENTS_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalGameSceneInfoResetOps {
    void *ctx;
    bool (*owns_scene_info)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_player_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_players)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_player_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_started_game)(void *,MarvelOriginalRepresentativeRef,bool *);
    /* Actual qualified virtual methods, not a new selected seat/body. */
    bool (*start_game)(void *,MarvelOriginalRepresentativeRef);
    bool (*start_level)(void *,MarvelOriginalRepresentativeRef);
    bool (*store_spawned_player)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalGameSceneInfoResetOps;
#define MGSI_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene_info(o->ctx,info))
#define MGS_VALID(r) marvel_original_representative_valid(r)
/* Actual base SceneInfo.Reset #12852 is literal ret. Caller must
 * qualify source receiver even though base has no field/property call. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_info_reset_base(
    MarvelOriginalRepresentativeRef info,bool (*owns)(void *,MarvelOriginalRepresentativeRef),void *ctx)
{
    return owns&&MGS_VALID(info)&&owns(ctx,info)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
}
static inline bool mgsi_players(MarvelOriginalRepresentativeRef info,const MarvelOriginalGameSceneInfoResetOps *o,MarvelOriginalRepresentativeRef *out)
{
    MarvelOriginalRepresentativeRef manager={0};
    return MGSI_CALL(get_player_manager,&manager)&&MGS_VALID(manager)&&
        MGSI_CALL(get_players,manager,out)&&MGS_VALID(*out);
}
/* Original Game.exe #131. Despite name, this calls actual original
 * first roster PlayerInfo.StartGame/StartLevel, not a body spawn. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_scene_info_try_spawn_player(
    MarvelOriginalRepresentativeRef info,const MarvelOriginalGameSceneInfoResetOps *o,bool *out)
{
    if(!o||!o->owns_scene_info||!MGS_VALID(info)||!out||!o->owns_scene_info(o->ctx,info))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef players={0},player={0};int32_t count;
    if(!mgsi_players(info,o,&players)||!MGSI_CALL(get_count,players,&count)||count<0)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(count==0){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    bool started;
    if(!mgsi_players(info,o,&players)||!MGSI_CALL(get_player_item,players,0,&player)||!MGS_VALID(player)||
       !MGSI_CALL(get_started_game,player,&started)||
       !(started?MGSI_CALL(start_level,player):MGSI_CALL(start_game,player)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=true;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* Original #130 virtual GameSceneInfo.Reset, nonvirtual empty base
 * first, then exact original result into actual _spawnedPlayer. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_scene_info_reset(
    MarvelOriginalRepresentativeRef info,const MarvelOriginalGameSceneInfoResetOps *o)
{
    if(!o||marvel_original_scene_info_reset_base(info,o->owns_scene_info,o->ctx)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool spawned;
    return marvel_original_game_scene_info_try_spawn_player(info,o,&spawned)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
        MGSI_CALL(store_spawned_player,info,spawned)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MGSI_CALL
typedef struct MarvelOriginalGameInfoSceneResetOps {
    void *ctx;
    bool (*owns_game_info)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_context_manager)(void *,MarvelOriginalRepresentativeRef *);
    bool (*get_editor_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_active_scene)(void *,MarvelOriginalRepresentativeRef *);
    /* Actual original static field read via SettingsSaveGame getter
     * #483, not an invented default or user settings modification. */
    bool (*get_static_shaking_enabled)(void *,bool *);
    bool (*set_disable_camera_shake)(void *,MarvelOriginalRepresentativeRef,bool);
} MarvelOriginalGameInfoSceneResetOps;
#define MGIR_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_game_info(o->ctx,game))
/* Original #177 actual EditorMode gate, actual Active Scene distinct
 * from caller scene, inverse genuine static settings field. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_info_scene_reset(
    MarvelOriginalRepresentativeRef game,const MarvelOriginalGameInfoSceneResetOps *o)
{
    if(!o||!o->owns_game_info||!MGS_VALID(game)||!o->owns_game_info(o->ctx,game))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef manager={0},active={0};bool editor,shaking;
    if(!MGIR_CALL(get_context_manager,&manager)||!MGS_VALID(manager)||!MGIR_CALL(get_editor_mode,manager,&editor))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!editor){
        if(!MGIR_CALL(get_active_scene,&active)||!MGS_VALID(active)||!MGIR_CALL(get_static_shaking_enabled,&shaking)||
           !MGIR_CALL(set_disable_camera_shake,active,!shaking))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MGIR_CALL
typedef struct MarvelOriginalSceneResetEventRef {
    MarvelOriginalRepresentativeRef scene,actual_reset_occurrence;
} MarvelOriginalSceneResetEventRef;
typedef enum MarvelOriginalSceneInfoResetBody {
    MARVEL_ORIGINAL_SCENE_INFO_RESET_BASE_12852,
    MARVEL_ORIGINAL_SCENE_INFO_RESET_GAME_130
} MarvelOriginalSceneInfoResetBody;
typedef struct MarvelOriginalSceneInfoResetBinding {
    MarvelOriginalRepresentativeRef info;
    MarvelOriginalSceneInfoResetBody body;
    bool (*base_owns)(void *,MarvelOriginalRepresentativeRef);
    void *base_ctx;
    const MarvelOriginalGameSceneInfoResetOps *game;
} MarvelOriginalSceneInfoResetBinding;
typedef struct MarvelOriginalSceneResetEventOps {
    void *ctx;
    bool (*owns_event)(void *,const MarvelOriginalSceneResetEventRef *);
    bool (*get_scene_info)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*bind_info_reset)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalSceneInfoResetBinding *);
    bool (*owns_info_binding)(void *,const MarvelOriginalSceneResetEventRef *,const MarvelOriginalSceneInfoResetBinding *);
    bool (*get_game_info_singleton)(void *,MarvelOriginalRepresentativeRef *);
    bool (*bind_game_reset)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalGameInfoSceneResetOps **);
    bool (*owns_game_binding)(void *,const MarvelOriginalSceneResetEventRef *,MarvelOriginalRepresentativeRef,const MarvelOriginalGameInfoSceneResetOps *);
} MarvelOriginalSceneResetEventOps;
static inline bool msre_owned(const MarvelOriginalSceneResetEventRef *r,const MarvelOriginalSceneResetEventOps *o)
{return r&&o&&o->owns_event&&MGS_VALID(r->scene)&&MGS_VALID(r->actual_reset_occurrence)&&o->owns_event(o->ctx,r);}
#define MSRE_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msre_owned(r,o))
/* #13172 IL0258–0273 only: actual optional SceneInfo.Reset then
 * actual GameInfo singleton SceneReset. Stops BEFORE SpawnPlayers. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_reset_events(
    const MarvelOriginalSceneResetEventRef *r,const MarvelOriginalSceneResetEventOps *o)
{
    if(!msre_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef info={0},game={0};
    if(!MSRE_CALL(get_scene_info,r->scene,&info)||!marvel_original_representative_nullable(info))goto incomplete;
    if(info.object){
        MarvelOriginalSceneInfoResetBinding b={0};MarvelOriginalRepresentativeResult status;
        if(!MSRE_CALL(bind_info_reset,info,&b)||b.info.object!=info.object||b.info.lifetime!=info.lifetime||
           !o->owns_info_binding||!o->owns_info_binding(o->ctx,r,&b))goto incomplete;
        switch(b.body){
            case MARVEL_ORIGINAL_SCENE_INFO_RESET_BASE_12852:
                if(b.game)goto incomplete;
                status=marvel_original_scene_info_reset_base(info,b.base_owns,b.base_ctx);break;
            case MARVEL_ORIGINAL_SCENE_INFO_RESET_GAME_130:
                if(!b.game||b.base_owns||b.base_ctx)goto incomplete;
                status=marvel_original_game_scene_info_reset(info,b.game);break;
            default:goto incomplete;
        }
        if(status!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!msre_owned(r,o)||!o->owns_info_binding(o->ctx,r,&b))goto incomplete;
    }
    const MarvelOriginalGameInfoSceneResetOps *g=NULL;
    if(!MSRE_CALL(get_game_info_singleton,&game)||!MGS_VALID(game)||!MSRE_CALL(bind_game_reset,game,&g)||!g||
       !o->owns_game_binding||!o->owns_game_binding(o->ctx,r,game,g)||
       marvel_original_game_info_scene_reset(game,g)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !msre_owned(r,o)||!o->owns_game_binding(o->ctx,r,game,g))goto incomplete;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSRE_CALL
#undef MGS_VALID
#endif

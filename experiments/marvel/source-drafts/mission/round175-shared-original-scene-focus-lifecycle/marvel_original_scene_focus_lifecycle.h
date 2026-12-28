#ifndef MARVEL_ORIGINAL_SCENE_FOCUS_LIFECYCLE_H
#define MARVEL_ORIGINAL_SCENE_FOCUS_LIFECYCLE_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalSceneFocusOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*object_regain_focus)(void *,MarvelOriginalRepresentativeRef);
    bool (*object_post_regain_focus)(void *,MarvelOriginalRepresentativeRef);
    bool (*object_lose_focus)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_hud)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_playfield)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*playfield_post_tick)(void *,MarvelOriginalRepresentativeRef,float);
    bool (*get_scene_info)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*scene_info_regain_focus)(void *,MarvelOriginalRepresentativeRef);
    bool (*scene_info_lose_focus)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneFocusOps;
#define MSF_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene(o->ctx,scene))
static inline bool marvel_original_scene_focus_owned(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneFocusOps *o)
{return o&&o->owns_scene&&marvel_original_representative_valid(scene)&&o->owns_scene(o->ctx,scene);}
typedef enum MarvelOriginalSceneFocusPass {
    MARVEL_ORIGINAL_FOCUS_REGAIN,
    MARVEL_ORIGINAL_FOCUS_POST_REGAIN,
    MARVEL_ORIGINAL_FOCUS_LOSE
} MarvelOriginalSceneFocusPass;
/* Same source reverse-list loop for three original method occurrences:
 * initial Count once, fresh actual Item/Data.GameObject each index. */
static inline bool marvel_original_scene_focus_pass(MarvelOriginalRepresentativeRef scene,
    const MarvelOriginalSceneFocusOps *o,MarvelOriginalSceneFocusPass pass)
{
    MarvelOriginalRepresentativeRef list={0};int32_t count;
    if(!MSF_CALL(get_objects,scene,&list)||!marvel_original_representative_valid(list)||
       !MSF_CALL(get_count,list,&count)||count<0)return false;
    for(int32_t i=count-1;i>=0;--i){
        MarvelOriginalRepresentativeRef data={0},actor={0};
        if(!MSF_CALL(get_objects,scene,&list)||!marvel_original_representative_valid(list)||
           !MSF_CALL(get_item,list,i,&data)||!marvel_original_representative_valid(data)||
           !MSF_CALL(get_game_object,data,&actor)||!marvel_original_representative_valid(actor))return false;
        bool completed;
        switch(pass){
        case MARVEL_ORIGINAL_FOCUS_REGAIN:completed=MSF_CALL(object_regain_focus,actor);break;
        case MARVEL_ORIGINAL_FOCUS_POST_REGAIN:completed=MSF_CALL(object_post_regain_focus,actor);break;
        case MARVEL_ORIGINAL_FOCUS_LOSE:completed=MSF_CALL(object_lose_focus,actor);break;
        default:return false;
        }
        if(!completed)return false;
    }
    return true;
}
/* #13213/#13214 original direct base Context focus methods #19977/
 * #19978 each literal ret. No inferred base writes or provider effect.
 * Original HUD, Playfield and SceneInfo remain genuine source callbacks. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_focus(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneFocusOps *o,bool regain)
{
    if(!marvel_original_scene_focus_owned(scene,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(regain){
        if(!marvel_original_scene_focus_pass(scene,o,MARVEL_ORIGINAL_FOCUS_REGAIN)||
           !marvel_original_scene_focus_pass(scene,o,MARVEL_ORIGINAL_FOCUS_POST_REGAIN))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }else if(!marvel_original_scene_focus_pass(scene,o,MARVEL_ORIGINAL_FOCUS_LOSE))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MarvelOriginalRepresentativeRef hud={0},playfield={0},info={0};
    if(!MSF_CALL(get_hud,scene,&hud)||!marvel_original_representative_nullable(hud))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(hud.object){
        /* Fresh HUD getter before virtual focus call. */
        if(!MSF_CALL(get_hud,scene,&hud)||!marvel_original_representative_valid(hud)||
           !(regain?MSF_CALL(object_regain_focus,hud):MSF_CALL(object_lose_focus,hud)))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(regain){
        if(!MSF_CALL(get_playfield,scene,&playfield)||!marvel_original_representative_valid(playfield)||
           !MSF_CALL(playfield_post_tick,playfield,0.0f))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(!MSF_CALL(get_scene_info,scene,&info)||!marvel_original_representative_nullable(info))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(info.object&&!(regain?MSF_CALL(scene_info_regain_focus,info):MSF_CALL(scene_info_lose_focus,info)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MSF_CALL
static inline MarvelOriginalRepresentativeResult marvel_original_scene_regain_focus(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneFocusOps *o)
{return marvel_original_scene_focus(scene,o,true);}
static inline MarvelOriginalRepresentativeResult marvel_original_scene_lose_focus(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneFocusOps *o)
{return marvel_original_scene_focus(scene,o,false);}
#endif

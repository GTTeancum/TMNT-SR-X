#include "marvel_original_status_utility.h"
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
MarvelStatusListResult marvel_original_status_link_offset(const MarvelStatusUtilityOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelStatusUtilityMethod m,MarvelStatusStartVector3 *out) {
    MarvelStatusStartVector3 v; const MarvelStatusUtilityHeroInfo *hero; const MarvelStatusEndCharacterInfo *info;
    if (!o || !a || !out || !o->qualify || !o->qualify(c,a,m)) return NS;
    switch(m) {
    case MARVEL_STATUS_UTILITY_CHARACTER_OFFSET: v=(MarvelStatusStartVector3){0.0f,0.0f,0.0f}; break;
    case MARVEL_STATUS_UTILITY_ENEMY_OFFSET:
        if (!o->enemy_default_offset || !o->enemy_default_offset(c,a,&v)) return INC;
        break;
    case MARVEL_STATUS_UTILITY_PLAYER_OFFSET:
        if (!o->current_hero_info || !o->current_hero_info(c,a,&hero) || !hero) return INC;
        if (!o->hero_character_info || !o->hero_character_info(c,hero,&info) || !info) return INC;
        if (!o->character_info_default_offset || !o->character_info_default_offset(c,info,&v)) return INC;
        break;
    default: return NS;
    }
    *out=v; return DONE;
}
MarvelStatusListResult marvel_original_status_is_cosmic_hold(const MarvelStatusUtilityOps *o,const MarvelStatusListOps *list_ops,void *c,MarvelOriginalStatusOwner *a,MarvelStatusUtilityMethod m,bool *out) {
    bool v; MarvelOriginalStatusList *l;
    if (!o || !a || !out || !o->qualify || !o->qualify(c,a,m)) return NS;
    switch(m) {
    case MARVEL_STATUS_UTILITY_BREAKABLE_COSMIC:
    case MARVEL_STATUS_UTILITY_MASTERMOLD_HAND_COSMIC:
        v=false; break;
    case MARVEL_STATUS_UTILITY_CHARACTER_COSMIC:
        if (!o->status_list_field || !o->status_list_field(c,a,&l) || !l) return INC;
        if (marvel_original_status_list_has(list_ops,c,l,4,&v)!=DONE) return INC;
        break;
    default: return NS;
    }
    *out=v; return DONE;
}

static bool movement_character(const MarvelStatusUtilityOps *u,const MarvelStatusListOps *l,const MarvelStatusMovementOps *o,void *c,MarvelOriginalStatusOwner *a,float *out) {
    MarvelOriginalStatusList *list; MarvelStatusMovementSettings *settings; bool slowed; float v=1.0f,f;
    if (!u->status_list_field || !u->status_list_field(c,a,&list) || !list) return false;
    if (marvel_original_status_list_has(l,c,list,0,&slowed)!=DONE) return false;
    if (slowed) {
        if (!o->settings_singleton || !o->settings_singleton(c,&settings) || !settings) return false;
        if (!o->slowed_movement_factor || !o->slowed_movement_factor(c,settings,&f)) return false;
        v*=f;
    }
    *out=v; return true;
}
static bool movement_enemy(const MarvelStatusUtilityOps *u,const MarvelStatusListOps *l,const MarvelStatusMovementOps *o,void *c,MarvelOriginalStatusOwner *a,float *out) {
    MarvelStatusMovementConfig *config; bool active; float v,f;
    if (!movement_character(u,l,o,c,a,&v)) return false;
    if (!o->enemy_fsm_is_in_state || !o->enemy_fsm_is_in_state(c,a,20,&active)) return false;
    if (active) {
        if (!o->strafe_attack_move_speed || !o->strafe_attack_move_speed(c,a,&f)) return false;
        v*=f;
    }
    if (!o->custom_config_singleton || !o->custom_config_singleton(c,&config) || !config) return false;
    if (!o->config_is_active || !o->config_is_active(c,config,6,&active)) return false;
    if (active) {
        if (!o->faster_enemies_factor || !o->faster_enemies_factor(c,a,&f)) return false;
        v*=f;
    }
    *out=v; return true;
}
static bool movement_boss(const MarvelStatusUtilityOps *u,const MarvelStatusListOps *l,const MarvelStatusMovementOps *o,void *c,MarvelOriginalStatusOwner *a,float *out) {
    bool enraged; float v,f=1.0f;
    if (!movement_enemy(u,l,o,c,a,&v)) return false;
    if (!o->boss_is_enraged || !o->boss_is_enraged(c,a,&enraged)) return false;
    if (enraged && (!o->enraged_factor || !o->enraged_factor(c,a,&f))) return false;
    *out=v*f; return true;
}
static bool movement_hela(const MarvelStatusUtilityOps *u,const MarvelStatusListOps *l,const MarvelStatusMovementOps *o,void *c,MarvelOriginalStatusOwner *a,float *out) {
    MarvelStatusEndAnimator *anim; const MarvelStatusStartAnimationID *jump; int32_t current_id,jump_id; float v,f=1.0f;
    if (!movement_boss(u,l,o,c,a,&v)) return false;
    if (!o->character_animator || !o->character_animator(c,a,&anim) || !anim) return false;
    if (!o->current_animation_id || !o->current_animation_id(c,anim,&current_id)) return false;
    if (!o->jump_up_animation || !o->jump_up_animation(c,a,&jump) || !jump) return false;
    if (!o->animation_get_id || !o->animation_get_id(c,jump,&jump_id)) return false;
    if (current_id==jump_id && (!o->fly_away_factor || !o->fly_away_factor(c,a,&f))) return false;
    *out=v*f; return true;
}
static bool movement_drone(const MarvelStatusUtilityOps *u,const MarvelStatusListOps *l,const MarvelStatusMovementOps *o,void *c,MarvelOriginalStatusOwner *a,float *out) {
    bool alert; float v,f;
    if (!o->drone_is_alert || !o->drone_is_alert(c,a,&alert)) return false;
    if (!movement_enemy(u,l,o,c,a,&v)) return false;
    if (alert) {
        if (!o->alert_move_speed_factor || !o->alert_move_speed_factor(c,a,&f)) return false;
        v*=f;
    }
    *out=v; return true;
}
MarvelStatusListResult marvel_original_status_movement_factor(const MarvelStatusUtilityOps *u,const MarvelStatusListOps *l,const MarvelStatusMovementOps *o,void *c,MarvelOriginalStatusOwner *a,MarvelStatusMovementMethod m,float *out) {
    float v; bool ok;
    if (!u || !o || !a || !out || !o->qualify || !o->qualify(c,a,m)) return NS;
    switch(m) {
    case MARVEL_STATUS_MOVEMENT_CHARACTER: ok=movement_character(u,l,o,c,a,&v); break;
    case MARVEL_STATUS_MOVEMENT_ENEMY: ok=movement_enemy(u,l,o,c,a,&v); break;
    case MARVEL_STATUS_MOVEMENT_BOSS: ok=movement_boss(u,l,o,c,a,&v); break;
    case MARVEL_STATUS_MOVEMENT_HELA: ok=movement_hela(u,l,o,c,a,&v); break;
    case MARVEL_STATUS_MOVEMENT_DRONE: ok=movement_drone(u,l,o,c,a,&v); break;
    default: return NS;
    }
    if (!ok) return INC;
    *out=v; return DONE;
}

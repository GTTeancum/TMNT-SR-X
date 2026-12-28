#ifndef MARVEL_ORIGINAL_STATUS_UTILITY_H
#define MARVEL_ORIGINAL_STATUS_UTILITY_H
#include "marvel_original_character_status_start.h"
typedef struct MarvelStatusUtilityHeroInfo MarvelStatusUtilityHeroInfo;
typedef enum MarvelStatusUtilityMethod {
    MARVEL_STATUS_UTILITY_CHARACTER_OFFSET=5309,
    MARVEL_STATUS_UTILITY_ENEMY_OFFSET=7215,
    MARVEL_STATUS_UTILITY_PLAYER_OFFSET=9452,
    MARVEL_STATUS_UTILITY_CHARACTER_COSMIC=5304,
    MARVEL_STATUS_UTILITY_BREAKABLE_COSMIC=4919,
    MARVEL_STATUS_UTILITY_MASTERMOLD_HAND_COSMIC=6510
} MarvelStatusUtilityMethod;
typedef struct MarvelStatusUtilityOps {
    bool (*qualify)(void *,MarvelOriginalStatusOwner *,MarvelStatusUtilityMethod);
    bool (*enemy_default_offset)(void *,MarvelOriginalStatusOwner *,MarvelStatusStartVector3 *);
    bool (*current_hero_info)(void *,MarvelOriginalStatusOwner *,const MarvelStatusUtilityHeroInfo **);
    bool (*hero_character_info)(void *,const MarvelStatusUtilityHeroInfo *,const MarvelStatusEndCharacterInfo **);
    bool (*character_info_default_offset)(void *,const MarvelStatusEndCharacterInfo *,MarvelStatusStartVector3 *);
    bool (*status_list_field)(void *,MarvelOriginalStatusOwner *,MarvelOriginalStatusList **);
} MarvelStatusUtilityOps;
MarvelStatusListResult marvel_original_status_link_offset(const MarvelStatusUtilityOps *,void *,MarvelOriginalStatusOwner *,MarvelStatusUtilityMethod,MarvelStatusStartVector3 *);
MarvelStatusListResult marvel_original_status_is_cosmic_hold(const MarvelStatusUtilityOps *,const MarvelStatusListOps *,void *,MarvelOriginalStatusOwner *,MarvelStatusUtilityMethod,bool *);
typedef struct MarvelStatusMovementSettings MarvelStatusMovementSettings;
typedef struct MarvelStatusMovementConfig MarvelStatusMovementConfig;
typedef enum MarvelStatusMovementMethod {
    MARVEL_STATUS_MOVEMENT_CHARACTER=5310, MARVEL_STATUS_MOVEMENT_ENEMY=7199,
    MARVEL_STATUS_MOVEMENT_BOSS=7599, MARVEL_STATUS_MOVEMENT_HELA=5844,
    MARVEL_STATUS_MOVEMENT_DRONE=7794
} MarvelStatusMovementMethod;
typedef struct MarvelStatusMovementOps {
    bool (*qualify)(void *,MarvelOriginalStatusOwner *,MarvelStatusMovementMethod);
    bool (*settings_singleton)(void *,MarvelStatusMovementSettings **);
    bool (*slowed_movement_factor)(void *,MarvelStatusMovementSettings *,float *);
    bool (*enemy_fsm_is_in_state)(void *,MarvelOriginalStatusOwner *,int32_t,bool *);
    bool (*strafe_attack_move_speed)(void *,MarvelOriginalStatusOwner *,float *);
    bool (*custom_config_singleton)(void *,MarvelStatusMovementConfig **);
    bool (*config_is_active)(void *,MarvelStatusMovementConfig *,int32_t,bool *);
    bool (*faster_enemies_factor)(void *,MarvelOriginalStatusOwner *,float *);
    bool (*boss_is_enraged)(void *,MarvelOriginalStatusOwner *,bool *);
    bool (*enraged_factor)(void *,MarvelOriginalStatusOwner *,float *);
    bool (*character_animator)(void *,MarvelOriginalStatusOwner *,MarvelStatusEndAnimator **);
    bool (*current_animation_id)(void *,MarvelStatusEndAnimator *,int32_t *);
    bool (*jump_up_animation)(void *,MarvelOriginalStatusOwner *,const MarvelStatusStartAnimationID **);
    bool (*animation_get_id)(void *,const MarvelStatusStartAnimationID *,int32_t *);
    bool (*fly_away_factor)(void *,MarvelOriginalStatusOwner *,float *);
    bool (*drone_is_alert)(void *,MarvelOriginalStatusOwner *,bool *);
    bool (*alert_move_speed_factor)(void *,MarvelOriginalStatusOwner *,float *);
} MarvelStatusMovementOps;
MarvelStatusListResult marvel_original_status_movement_factor(const MarvelStatusUtilityOps *,const MarvelStatusListOps *,const MarvelStatusMovementOps *,void *,MarvelOriginalStatusOwner *,MarvelStatusMovementMethod,float *);
#endif

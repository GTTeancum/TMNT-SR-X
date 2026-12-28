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
#endif

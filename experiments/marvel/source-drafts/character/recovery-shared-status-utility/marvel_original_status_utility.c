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

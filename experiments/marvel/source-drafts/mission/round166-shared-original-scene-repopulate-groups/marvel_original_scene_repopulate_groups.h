#ifndef MARVEL_ORIGINAL_SCENE_REPOPULATE_GROUPS_H
#define MARVEL_ORIGINAL_SCENE_REPOPULATE_GROUPS_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalGroupGuid {
    uint32_t a;uint16_t b,c;uint8_t d[8];
} MarvelOriginalGroupGuid; /* actual Guid value, not a generated ID */
typedef struct MarvelOriginalGroupRepopulateOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_untagged)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_untagged)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_objects)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*objects_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*objects_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*objects_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*objects_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_groups)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*groups_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*groups_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*groups_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*groups_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_members)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid *);
    bool (*contains_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid,bool *);
    bool (*add_untagged)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_groups_by_types)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*clear_groups_by_types)(void *,MarvelOriginalRepresentativeRef);
    bool (*groups_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*groups_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*get_group_type)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*types_try_get)(void *,MarvelOriginalRepresentativeRef,int32_t,bool *,MarvelOriginalRepresentativeRef *);
    bool (*new_group_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*types_add)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef);
    bool (*group_list_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalGroupRepopulateOps;
#define MRG_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&o->owns_scene(o->ctx,scene))
/* Exact source #13187 inner group membership enumeration. Queries the
 * real group member dictionary by the actual object's current ID on each
 * reached group: no identity dedup, no type/difficulty/Active gate. */
static inline bool marvel_original_group_is_untagged(
    MarvelOriginalRepresentativeRef scene,MarvelOriginalRepresentativeRef actor,
    const MarvelOriginalGroupRepopulateOps *o,bool *out)
{
    MarvelOriginalRepresentativeRef groups={0},e={0};
    if(!MRG_CALL(get_groups,scene,&groups)||!marvel_original_representative_valid(groups)||
       !MRG_CALL(groups_enumerator,groups,&e)||!marvel_original_representative_valid(e))return false;
    bool complete=false,untagged=true;
    for(;;){
        bool more,contains;MarvelOriginalRepresentativeRef g={0},members={0};MarvelOriginalGroupGuid id;
        if(!MRG_CALL(groups_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MRG_CALL(groups_current,e,&g)||!marvel_original_representative_valid(g)||
           !MRG_CALL(get_members,g,&members)||!marvel_original_representative_valid(members)||
           !MRG_CALL(get_id,actor,&id)||!MRG_CALL(contains_id,members,id,&contains))break;
        if(contains){untagged=false;complete=true;break;}
    }
    if(!o->owns_scene(o->ctx,scene)||!MRG_CALL(groups_dispose,e)||!complete)return false;
    *out=untagged;return true;
}
/* Original Scene2d.RepopulateGroupInfo #13187.
 * First rebuild actual untagged set of GameObjectData entries, then
 * rebuild actual GroupsByTypes map by actual group order. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_repopulate_groups(
    MarvelOriginalRepresentativeRef scene,const MarvelOriginalGroupRepopulateOps *o)
{
    if(!o||!o->owns_scene||!marvel_original_representative_valid(scene)||!o->owns_scene(o->ctx,scene))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef dest={0},objects={0},e={0};
    if(!MRG_CALL(get_untagged,scene,&dest)||!marvel_original_representative_valid(dest)||
       !MRG_CALL(clear_untagged,dest)||
       !MRG_CALL(get_objects,scene,&objects)||!marvel_original_representative_valid(objects)||
       !MRG_CALL(objects_enumerator,objects,&e)||!marvel_original_representative_valid(e))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool complete=false;
    for(;;){
        bool more,untagged,ignored;MarvelOriginalRepresentativeRef data={0},actor={0};
        if(!MRG_CALL(objects_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MRG_CALL(objects_current,e,&data)||!marvel_original_representative_valid(data)||
           !MRG_CALL(get_game_object,data,&actor)||!marvel_original_representative_nullable(actor))break;
        if(!actor.object)continue;
        if(!marvel_original_group_is_untagged(scene,actor,o,&untagged))break;
        if(untagged){
            if(!MRG_CALL(get_untagged,scene,&dest)||!marvel_original_representative_valid(dest)||
               !MRG_CALL(add_untagged,dest,data,&ignored))break;
        }
    }
    if(!o->owns_scene(o->ctx,scene)||!MRG_CALL(objects_dispose,e)||!complete)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MarvelOriginalRepresentativeRef types={0};
    if(!MRG_CALL(get_groups_by_types,scene,&types)||!marvel_original_representative_valid(types)||
       !MRG_CALL(clear_groups_by_types,types))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int32_t i=0;;++i){
        int32_t count,type;bool found;
        MarvelOriginalRepresentativeRef groups={0},g={0},list={0};
        if(!MRG_CALL(get_groups,scene,&groups)||!marvel_original_representative_valid(groups)||
           !MRG_CALL(groups_count,groups,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count)break;
        if(!MRG_CALL(get_groups,scene,&groups)||!marvel_original_representative_valid(groups)||
           !MRG_CALL(groups_item,groups,i,&g)||!marvel_original_representative_valid(g)||
           !MRG_CALL(get_groups_by_types,scene,&types)||!marvel_original_representative_valid(types)||
           !MRG_CALL(get_group_type,g,&type)||!MRG_CALL(types_try_get,types,type,&found,&list))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(!found){
            if(!MRG_CALL(new_group_list,&list)||!marvel_original_representative_valid(list)||
               !MRG_CALL(get_groups_by_types,scene,&types)||!marvel_original_representative_valid(types)||
               !MRG_CALL(get_group_type,g,&type)||!MRG_CALL(types_add,types,type,list))
                return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        }
        if(!marvel_original_representative_valid(list)||!MRG_CALL(group_list_add,list,g))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MRG_CALL
#endif

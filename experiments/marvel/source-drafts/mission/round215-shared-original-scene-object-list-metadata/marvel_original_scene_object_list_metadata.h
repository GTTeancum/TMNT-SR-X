#ifndef MARVEL_ORIGINAL_SCENE_OBJECT_LIST_METADATA_H
#define MARVEL_ORIGINAL_SCENE_OBJECT_LIST_METADATA_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalSceneObjectListMetadataOps {
    void *ctx;
    bool (*owns_scene)(void *,MarvelOriginalRepresentativeRef);
    bool (*saving_field)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*read_go_list_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_go_list_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*new_game_object_data_list)(void *,MarvelOriginalRepresentativeRef *);
    bool (*list_get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*enumerator_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*enumerator_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*enumerator_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*data_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*serializing_scope)(void *,int32_t *);
    bool (*actual_get_properties)(void *,MarvelOriginalRepresentativeRef,int32_t,bool,MarvelOriginalRepresentativeRef *);
    bool (*is_base_scene_object)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*properties_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*list_add)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalSceneObjectListMetadataOps;
static inline bool msolm_owned(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneObjectListMetadataOps*o)
{return o&&o->owns_scene&&marvel_original_representative_valid(scene)&&o->owns_scene(o->ctx,scene);}
#define MSOLM(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&msolm_owned(scene,o))
/* #13109 actual saving-dependent source getter. No IO or serialization
 * performed here. Ordinary branch returns actual nullable backing,
 * saving branch returns separately constructed source list. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_get_game_object_list(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneObjectListMetadataOps*o,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!msolm_owned(scene,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool saving;MarvelOriginalRepresentativeRef source={0},dest={0},e={0};
    if(!MSOLM(saving_field,scene,&saving))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!saving){
        if(!MSOLM(read_go_list_field,scene,&source)||!marvel_original_representative_nullable(source))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        *out=source;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    }
    if(!MSOLM(new_game_object_data_list,&dest)||!marvel_original_representative_valid(dest)||
       !MSOLM(read_go_list_field,scene,&source)||!marvel_original_representative_valid(source)||
       !MSOLM(list_get_enumerator,source,&e)||!marvel_original_representative_valid(e))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool complete=false;
    for(;;){
        bool more,base;int32_t scope;
        MarvelOriginalRepresentativeRef data={0},actor={0},properties={0};
        if(!MSOLM(enumerator_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MSOLM(enumerator_current,e,&data)||!marvel_original_representative_valid(data)||
           !MSOLM(data_game_object,data,&actor)||!marvel_original_representative_nullable(actor)||
           !MSOLM(serializing_scope,&scope)||!actor.object||
           !MSOLM(actual_get_properties,actor,scope,true,&properties)||!marvel_original_representative_nullable(properties)||
           !MSOLM(data_game_object,data,&actor)||!marvel_original_representative_valid(actor)||
           !MSOLM(is_base_scene_object,actor,&base))break;
        if(base){
            int32_t count;
            if(!properties.object||!MSOLM(properties_count,properties,&count)||count<0)break;
            if(count<=1)continue;
        }
        if(!MSOLM(list_add,dest,data))break;
    }
    if(!msolm_owned(scene,o)||!MSOLM(enumerator_dispose,e)||!complete)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=dest;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #13110 direct raw backing replacement, no additional event or copy. */
static inline MarvelOriginalRepresentativeResult marvel_original_scene_set_game_object_list(MarvelOriginalRepresentativeRef scene,const MarvelOriginalSceneObjectListMetadataOps*o,MarvelOriginalRepresentativeRef value)
{
    if(!msolm_owned(scene,o)||!marvel_original_representative_nullable(value))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return MSOLM(write_go_list_field,scene,value)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MSOLM
#endif

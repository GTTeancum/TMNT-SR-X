#ifndef MARVEL_ORIGINAL_GAME_STAGE_DATA_LIFECYCLE_H
#define MARVEL_ORIGINAL_GAME_STAGE_DATA_LIFECYCLE_H
#include "marvel_original_stage_data_lifecycle.h"
typedef struct MarvelOriginalGameStageDataLifecycleOps {
    const MarvelOriginalStageDataLifecycleOps *base;
    bool (*owns_game_stage_data)(void *,MarvelOriginalRepresentativeRef);
    bool (*get_challenges)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_count)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*get_item)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef *);
    bool (*challenge_init)(void *,MarvelOriginalRepresentativeRef,int32_t);
    bool (*get_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*move_next)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*get_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*challenge_reset)(void *,MarvelOriginalRepresentativeRef);
} MarvelOriginalGameStageDataLifecycleOps;
static inline bool marvel_original_game_stage_owned(MarvelOriginalRepresentativeRef owner,const MarvelOriginalGameStageDataLifecycleOps *o)
{return o&&o->base&&marvel_original_stage_data_owned(owner,o->base)&&o->owns_game_stage_data&&o->owns_game_stage_data(o->base->ctx,owner);}
#define MGSD_CALL(op,...) (o->op&&o->op(o->base->ctx,__VA_ARGS__)&&marvel_original_game_stage_owned(owner,o))
static inline MarvelOriginalRepresentativeResult marvel_original_game_stage_data_init(MarvelOriginalRepresentativeRef owner,const MarvelOriginalGameStageDataLifecycleOps *o)
{
    if(!marvel_original_game_stage_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(marvel_original_stage_data_init(owner,o->base)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!marvel_original_game_stage_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(int32_t i=0;;++i){
        MarvelOriginalRepresentativeRef list={0},challenge={0};int32_t count;
        if(!MGSD_CALL(get_challenges,owner,&list)||!marvel_original_representative_valid(list)||!MGSD_CALL(get_count,list,&count)||count<0)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count)break;
        if(!MGSD_CALL(get_challenges,owner,&list)||!marvel_original_representative_valid(list)||!MGSD_CALL(get_item,list,i,&challenge)||!marvel_original_representative_valid(challenge)||!MGSD_CALL(challenge_init,challenge,i))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_game_stage_data_reset_challenges(MarvelOriginalRepresentativeRef owner,const MarvelOriginalGameStageDataLifecycleOps *o)
{
    if(!marvel_original_game_stage_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef list={0},e={0};bool complete=false;
    if(!MGSD_CALL(get_challenges,owner,&list)||!marvel_original_representative_valid(list)||!o->dispose||!MGSD_CALL(get_enumerator,list,&e)||!marvel_original_representative_valid(e))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    for(;;){bool more;MarvelOriginalRepresentativeRef challenge={0};
        if(!MGSD_CALL(move_next,e,&more))break;
        if(!more){complete=true;break;}
        if(!MGSD_CALL(get_current,e,&challenge)||!marvel_original_representative_valid(challenge)||!MGSD_CALL(challenge_reset,challenge))break;
    }
    if(!marvel_original_game_stage_owned(owner,o)||!MGSD_CALL(dispose,e)||!complete)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_game_stage_data_setup(MarvelOriginalRepresentativeRef owner,const MarvelOriginalGameStageDataLifecycleOps *o)
{
    if(!marvel_original_game_stage_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(marvel_original_stage_data_setup(owner,o->base)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!marvel_original_game_stage_owned(owner,o)||marvel_original_game_stage_data_reset_challenges(owner,o)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!marvel_original_game_stage_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MGSD_CALL
#endif

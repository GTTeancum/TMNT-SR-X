#ifndef MARVEL_ORIGINAL_GAME_STAGE_DATA_CONSTRUCTOR_H
#define MARVEL_ORIGINAL_GAME_STAGE_DATA_CONSTRUCTOR_H
#include "marvel_original_stage_constructors.h"
#include "marvel_original_game_stage_data_lifecycle.h"
typedef struct MarvelOriginalGameStageDataCtorOps {
 const MarvelOriginalStageDataCtorOps *base;
 const MarvelOriginalGameStageDataLifecycleOps *derived;
 MarvelOriginalNewStageCtorObject new_challenge_info_list,new_cosmic_cube_id;
 bool (*write_challenges)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
 bool (*write_cosmic_cube_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalGameStageDataCtorOps;
static inline bool marvel_original_game_stage_ctor_owned(MarvelOriginalRepresentativeRef owner,const MarvelOriginalGameStageDataCtorOps *o)
{return o&&o->base&&o->derived&&o->derived->base==&o->base->lifecycle&&marvel_original_game_stage_owned(owner,o->derived);}
#define MGSCT_CALL(op,...) (o->op&&o->op(o->base->lifecycle.ctx,__VA_ARGS__)&&marvel_original_game_stage_ctor_owned(owner,o))
static inline MarvelOriginalRepresentativeResult marvel_original_game_stage_data_ctor(MarvelOriginalRepresentativeRef owner,const MarvelOriginalGameStageDataCtorOps *o)
{
 if(!marvel_original_game_stage_ctor_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
 MarvelOriginalRepresentativeRef x={0};
 if(!MGSCT_CALL(new_challenge_info_list,&x)||!marvel_original_representative_valid(x)||!MGSCT_CALL(write_challenges,owner,x))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
 x=(MarvelOriginalRepresentativeRef){0};
 if(!MGSCT_CALL(new_cosmic_cube_id,&x)||!marvel_original_representative_valid(x)||!MGSCT_CALL(write_cosmic_cube_id,owner,x))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
 if(marvel_original_stage_data_ctor(owner,o->base)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||!marvel_original_game_stage_ctor_owned(owner,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
 return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_game_stage_data_set_challenges(MarvelOriginalRepresentativeRef owner,const MarvelOriginalGameStageDataCtorOps *o,MarvelOriginalRepresentativeRef value)
{if(!marvel_original_game_stage_ctor_owned(owner,o)||!marvel_original_representative_nullable(value))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;return MGSCT_CALL(write_challenges,owner,value)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
static inline MarvelOriginalRepresentativeResult marvel_original_game_stage_data_set_cosmic_cube_id(MarvelOriginalRepresentativeRef owner,const MarvelOriginalGameStageDataCtorOps *o,MarvelOriginalRepresentativeRef value)
{if(!marvel_original_game_stage_ctor_owned(owner,o)||!marvel_original_representative_nullable(value))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;return MGSCT_CALL(write_cosmic_cube_id,owner,value)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;}
#undef MGSCT_CALL
#endif

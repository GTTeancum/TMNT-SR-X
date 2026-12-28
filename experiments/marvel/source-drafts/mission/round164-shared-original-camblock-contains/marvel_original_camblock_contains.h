#ifndef MARVEL_ORIGINAL_CAMBLOCK_CONTAINS_H
#define MARVEL_ORIGINAL_CAMBLOCK_CONTAINS_H
#include "marvel_original_camblock_end.h"
typedef struct MarvelOriginalCamBlockContainsOps {
    MarvelOriginalCamBlockEndOps waves;
    bool (*get_object_id)(void *,const MarvelOriginalGameObject2d *,MarvelOriginalWaveMemberGuid *);
    bool (*contains_key)(void *,const MarvelOriginalGroupMembers *,MarvelOriginalWaveMemberGuid,bool *);
} MarvelOriginalCamBlockContainsOps;
/* #733; source nulls are genuine skips, operational failure leaves result unchanged. */
bool marvel_original_camblock_contains_object(const MarvelOriginalCamBlockContainsOps *,void *,const MarvelOriginalCamBlock *,const MarvelOriginalGameObject2d *,bool *);
#endif

#ifndef MARVEL_ORIGINAL_CAMBLOCK_WAVE_OBJECT_H
#define MARVEL_ORIGINAL_CAMBLOCK_WAVE_OBJECT_H
#include <stdbool.h>
typedef struct MarvelOriginalGameObject2d MarvelOriginalGameObject2d;
typedef struct MarvelOriginalCameraBlockWaveObject MarvelOriginalCameraBlockWaveObject;
/* True callback status is operational success; NULL typed result is source isinst false. */
typedef struct MarvelOriginalCamBlockWaveObjectOps {
 bool (*as_wave_object)(void *,const MarvelOriginalGameObject2d *,const MarvelOriginalCameraBlockWaveObject **);
 bool (*get_active)(void *,const MarvelOriginalGameObject2d *,bool *);
 bool (*get_can_block_when_inactive)(void *,const MarvelOriginalCameraBlockWaveObject *,bool *);
 bool (*get_is_blocking_wave_completion)(void *,const MarvelOriginalCameraBlockWaveObject *,bool *);
} MarvelOriginalCamBlockWaveObjectOps;
/* Actual source object/interface identities and virtual receiver owners must be provided by caller. */
bool marvel_original_camblock_should_count_wave_object(const MarvelOriginalCamBlockWaveObjectOps*,void*,const MarvelOriginalGameObject2d*,bool*);
#endif

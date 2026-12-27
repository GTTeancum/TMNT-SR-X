#ifndef MARVEL_PRODUCT_PROLOGUE_CAMERA_CINEMATIC_H
#define MARVEL_PRODUCT_PROLOGUE_CAMERA_CINEMATIC_H
#include "marvel_product_prologue_camera.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef enum { MPCAM_GET_POSITION_X=1,MPCAM_GET_POSITION_Y,MPCAM_GET_SIZE,MPCAM_GET_ZOOM } MarvelPrologueCameraGetter;
/* #4120 actual path restoration leaf; no message/init/scene selection.
   Its caller owns the reached original Msg16 TakeoverCamera branch. */
typedef struct MarvelPrologueCameraReleaseOps {
 void*ctx;
 bool(*owns_release)(void*,const MarvelProloguePhysicalCamera*);
 bool(*owns_getter)(void*,const MarvelProloguePhysicalCamera*,unsigned center,MarvelPrologueCameraGetter);
} MarvelPrologueCameraReleaseOps;
bool marvel_prologue_cinematic_camera_owns(const MarvelProloguePhysicalCamera*);
bool marvel_prologue_cinematic_camera_release(MarvelProloguePhysicalCamera*,const MarvelPrologueCameraReleaseOps*);
#endif
#endif

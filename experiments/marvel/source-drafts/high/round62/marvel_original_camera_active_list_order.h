#ifndef MARVEL_ORIGINAL_CAMERA_ACTIVE_LIST_ORDER_H
#define MARVEL_ORIGINAL_CAMERA_ACTIVE_LIST_ORDER_H
#include <stdbool.h>
/* Selected Stage01 actual Active.Scene and CollisionManager are both
 * present. Source #9421 invalidates before _active; #12917 branches on
 * actual value. #13211 checks its actual list again then sets _adjustCameras.
 * #13212 ignores Remove result and always sets _adjustCameras. */
typedef struct MarvelOriginalCameraActiveListOrderOps {
 void*ctx;
 bool(*invalidate)(void*);
 bool(*store_active)(void*,bool);
 bool(*contains)(void*,bool*);
 bool(*add)(void*);
 bool(*clear_targets)(void*);
 bool(*remove)(void*);
} MarvelOriginalCameraActiveListOrderOps;
static inline bool marvel_original_camera_active_list_order(const MarvelOriginalCameraActiveListOrderOps*o,bool active)
{
 if(!o||!o->ctx||!o->invalidate||!o->store_active||!o->contains||!o->add||!o->clear_targets||!o->remove)return false;
 if(!o->invalidate(o->ctx)||!o->store_active(o->ctx,active))return false;
 if(active){bool contains=false;if(!o->contains(o->ctx,&contains))return false;return contains||o->add(o->ctx);}
 return o->clear_targets(o->ctx)&&o->remove(o->ctx);
}
#endif

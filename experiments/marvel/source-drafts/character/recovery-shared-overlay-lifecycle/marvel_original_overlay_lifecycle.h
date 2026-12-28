#ifndef MARVEL_ORIGINAL_OVERLAY_LIFECYCLE_H
#define MARVEL_ORIGINAL_OVERLAY_LIFECYCLE_H
#include "marvel_original_character_component_lifecycle.h"
#include "marvel_original_animation_metadata_init.h"
#include "marvel_original_animator_direction.h"
typedef enum MarvelOverlayLifecycleMethod { MARVEL_OVERLAY_INIT=1246,MARVEL_OVERLAY_UNINIT=1247,MARVEL_OVERLAY_RESET=1248,MARVEL_OVERLAY_STOP=1268 } MarvelOverlayLifecycleMethod;
typedef struct MarvelOverlayLifecycleOps {
    const MarvelOriginalAnimatorInitOps *animator;
    bool (*owns_body)(void *,const MarvelOriginalComponentCall *,MarvelOverlayLifecycleMethod);
    bool (*animator_field)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef *);
    bool (*animator_visit)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatorCall *);
    bool (*stop_visit)(void *,const MarvelOriginalComponentCall *,MarvelOriginalComponentCall *);
    bool (*set_can_resume)(void *,const MarvelOriginalComponentCall *,bool);
    bool (*set_can_track_owner)(void *,const MarvelOriginalComponentCall *,bool);
    bool (*set_priority_offset)(void *,const MarvelOriginalComponentCall *,float);
} MarvelOverlayLifecycleOps;
MarvelComponentStatus marvel_original_overlay_lifecycle(const MarvelOverlayLifecycleOps *,void *,const MarvelOriginalComponentCall *,MarvelOverlayLifecycleMethod,bool);
#endif

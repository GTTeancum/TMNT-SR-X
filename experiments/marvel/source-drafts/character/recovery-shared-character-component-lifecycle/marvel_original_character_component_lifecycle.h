#ifndef MARVEL_ORIGINAL_CHARACTER_COMPONENT_LIFECYCLE_H
#define MARVEL_ORIGINAL_CHARACTER_COMPONENT_LIFECYCLE_H
#include "marvel_original_animator_play_request.h"
typedef struct MarvelOriginalComponentCall { MarvelOriginalAnimatorRef component; uint64_t source_visit; } MarvelOriginalComponentCall;
typedef enum MarvelComponentMethod {
    MARVEL_CHARACTER_ADD_COMPONENT=5366,MARVEL_CHARACTER_REMOVE_COMPONENT=5367,
    MARVEL_COMPONENT_GET_OWNER=1182,MARVEL_COMPONENT_SET_OWNER=1183,
    MARVEL_COMPONENT_ON_ADD=1196,MARVEL_COMPONENT_ON_REMOVE=1197,
    MARVEL_COMPONENT_INIT=1186,MARVEL_COMPONENT_UNINIT=1187,MARVEL_COMPONENT_RESET=1188
} MarvelComponentMethod;
typedef enum MarvelComponentStatus { MARVEL_COMPONENT_NOT_STARTED,MARVEL_COMPONENT_INCOMPLETE,MARVEL_COMPONENT_COMPLETE } MarvelComponentStatus;
typedef struct MarvelComponentLifecycleOps {
    bool (*owns_character_body)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelComponentMethod,MarvelOriginalAnimatorRef);
    bool (*owns_component_body)(void *,const MarvelOriginalComponentCall *,MarvelComponentMethod);
    bool (*components_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*list_add)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef);
    bool (*list_remove)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool *);
    bool (*component_setter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalComponentCall *);
    bool (*resolve_event_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelComponentMethod,MarvelComponentMethod *,MarvelOriginalComponentCall *);
    bool (*owner_field)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef *);
    bool (*set_owner_field)(void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef);
} MarvelComponentLifecycleOps;
MarvelComponentStatus marvel_original_character_component_lifecycle(const MarvelComponentLifecycleOps *,void *,const MarvelOriginalAnimatedObjectCall *,MarvelComponentMethod,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_component_get_owner(const MarvelComponentLifecycleOps *,void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef *);
MarvelComponentStatus marvel_original_component_set_owner(const MarvelComponentLifecycleOps *,void *,const MarvelOriginalComponentCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_component_event(const MarvelComponentLifecycleOps *,void *,const MarvelOriginalComponentCall *,MarvelComponentMethod);
MarvelComponentStatus marvel_original_component_base_lifecycle(const MarvelComponentLifecycleOps *,void *,const MarvelOriginalComponentCall *,MarvelComponentMethod);
#endif

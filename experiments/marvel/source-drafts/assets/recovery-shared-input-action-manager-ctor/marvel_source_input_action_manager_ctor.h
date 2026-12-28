#ifndef MARVEL_SOURCE_INPUT_ACTION_MANAGER_CTOR_H
#define MARVEL_SOURCE_INPUT_ACTION_MANAGER_CTOR_H
#include "marvel_source_direction_init.h"

/* Actual original reserved InputActionManager, retained ActionSets list and
 * ContextManager logical serializing state. Providers must supply genuine
 * actual source identities; no fake list, root startup, or device access. */
typedef struct MarvelSourceInputActionManagerCtorOps {
    const MarvelSourceControllerActionSetOps *owner;
    bool (*construct_action_sets)(void *,const MarvelSourceInputActionSetList **);
    bool (*write_action_sets)(void *,const MarvelSourceInputActionManager *,const MarvelSourceInputActionSetList *);
    bool (*object_ctor)(void *,const MarvelSourceInputActionManager *);
    bool (*write_singleton_field)(void *,const MarvelSourceInputActionManager *);
    bool (*read_singleton_field)(void *,const MarvelSourceInputActionManager **);
    bool (*get_context_manager)(void *,const MarvelSourceDirectionContextManager **);
    bool (*get_context_serializing)(void *,const MarvelSourceDirectionContextManager *,bool *);
    bool (*read_serializing_field)(void *,const MarvelSourceInputActionManager *,bool *);
    bool (*write_serializing_field)(void *,const MarvelSourceInputActionManager *,bool);
} MarvelSourceInputActionManagerCtorOps;

/* Original logical bodies #11854..#11857 only. No singleton creation on
 * getter; source null/false distinct from failure, prior writes retained. */
bool marvel_source_input_action_manager_ctor(const MarvelSourceInputActionManagerCtorOps *,const MarvelSourceInputActionManager *);
bool marvel_source_input_action_manager_get_singleton(const MarvelSourceInputActionManagerCtorOps *,const MarvelSourceInputActionManager **);
bool marvel_source_input_action_manager_get_serializing(const MarvelSourceInputActionManagerCtorOps *,const MarvelSourceInputActionManager *,bool *);
bool marvel_source_input_action_manager_set_serializing(const MarvelSourceInputActionManagerCtorOps *,const MarvelSourceInputActionManager *,bool);
#endif

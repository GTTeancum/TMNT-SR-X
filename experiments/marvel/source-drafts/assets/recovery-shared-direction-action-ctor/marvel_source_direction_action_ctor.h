#ifndef MARVEL_SOURCE_DIRECTION_ACTION_CTOR_H
#define MARVEL_SOURCE_DIRECTION_ACTION_CTOR_H
#include "marvel_source_direction_init.h"
#include "marvel_source_input_action_base_constructors.h"

/* Actual logical direction constructor on reserved original action. Noarg
 * scalar ID child constructor #11585 remains genuinely qualified external
 * owner; no platform-handle tail skipped or device/input work here. */
typedef struct MarvelSourceDirectionActionCtorOps {
    const MarvelSourceDirectionInitOps *direction;
    const MarvelSourceBaseInputActionCtorOps *base;
    bool (*construct_scalar_id_noarg)(void *,const MarvelSourceDirectionScalarId **);
    bool (*qualify_direction_base)(void *,const MarvelSourceDirectionAction *,const MarvelSourceBaseInputAction **);
    bool (*construct_action_names)(void *,int32_t,const MarvelSourceDirectionActionNameArray **);
    bool (*write_action_names)(void *,const MarvelSourceDirectionAction *,const MarvelSourceDirectionActionNameArray *);
} MarvelSourceDirectionActionCtorOps;

/* #11804 actual logical base ctor and #11703 direct recorded wrapper;
 * #11806 original Actions setter/qualified InitDirectionActions. */
bool marvel_source_direction_action_ctor(const MarvelSourceDirectionActionCtorOps *,const MarvelSourceDirectionAction *);
bool marvel_source_recordable_direction_action_ctor(const MarvelSourceDirectionActionCtorOps *,const MarvelSourceDirectionAction *);
bool marvel_source_direction_action_set_actions(const MarvelSourceDirectionActionCtorOps *,const MarvelSourceDirectionAction *,const MarvelSourceDirectionActionNameArray *);
#endif

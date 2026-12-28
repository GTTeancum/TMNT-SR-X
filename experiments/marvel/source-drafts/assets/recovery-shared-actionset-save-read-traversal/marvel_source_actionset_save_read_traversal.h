#ifndef MARVEL_SOURCE_ACTIONSET_SAVE_READ_TRAVERSAL_H
#define MARVEL_SOURCE_ACTIONSET_SAVE_READ_TRAVERSAL_H
#include "marvel_source_input_action_lookup.h"
typedef struct MarvelSourceInputSaveReader MarvelSourceInputSaveReader;
typedef struct MarvelSourceInputSaveReadTraversalOps {
    const MarvelSourceInputActionLookupOps *lookup;
    /* Actual original typed BinaryReader method contracts only; no stream,
     * file, wire format or persisted state owned here. */
    bool (*read_int32)(void *,const MarvelSourceInputSaveReader *,int32_t *);
    bool (*read_string)(void *,const MarvelSourceInputSaveReader *,const MarvelSourceInputSetName **);
    /* Qualified actual noarg temporary constructors, not registration and
     * not assigning the incoming name to those fresh objects. */
    bool (*construct_set)(void *,const MarvelSourceInputActionSet **);
    bool (*construct_action)(void *,const MarvelSourceScalarAction **);
    bool (*construct_direction)(void *,const MarvelSourceDirectionAction **);
    /* Actual virtual BaseInputAction.ReadSave on same source child; version
     * and reader are forwarded unchanged. No physical read implementation. */
    bool (*virtual_action_read)(void *,const MarvelSourceScalarAction *,const MarvelSourceInputSaveReader *,int32_t);
    bool (*virtual_direction_read)(void *,const MarvelSourceDirectionAction *,const MarvelSourceInputSaveReader *,int32_t);
} MarvelSourceInputSaveReadTraversalOps;
bool marvel_source_input_action_set_read_save(const MarvelSourceInputSaveReadTraversalOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSaveReader *,int32_t);
bool marvel_source_input_action_manager_read_save(const MarvelSourceInputSaveReadTraversalOps *,const MarvelSourceInputActionManager *,const MarvelSourceInputSaveReader *,int32_t);
#endif

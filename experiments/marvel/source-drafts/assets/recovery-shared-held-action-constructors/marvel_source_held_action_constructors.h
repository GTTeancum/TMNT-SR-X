#ifndef MARVEL_SOURCE_HELD_ACTION_CONSTRUCTORS_H
#define MARVEL_SOURCE_HELD_ACTION_CONSTRUCTORS_H
#include "marvel_source_base_input_action_metadata.h"
#include "marvel_source_input_action_edges.h"
typedef enum MarvelSourceHeldDelayProperty {
    MARVEL_SOURCE_HELD_INITIAL_DELAY, /* "InitialDelay" */
    MARVEL_SOURCE_HELD_REPEAT_DELAY /* "RepeatDelay" */
} MarvelSourceHeldDelayProperty;
typedef struct MarvelSourceHeldActionCtorOps {
    const MarvelSourceInputActionCtorOps *base;
    const MarvelSourceBaseInputActionMetadataOps *metadata;
    bool (*write_initial_delay)(void *,const MarvelSourceScalarAction *,float);
    bool (*write_repeat_delay)(void *,const MarvelSourceScalarAction *,float);
    bool (*read_initial_delay)(void *,const MarvelSourceScalarAction *,float *);
    bool (*read_repeat_delay)(void *,const MarvelSourceScalarAction *,float *);
    bool (*get_delay_literal)(void *,MarvelSourceHeldDelayProperty,const MarvelSourceInputSetName **);
    bool (*reserve_held_data)(void *,const MarvelSourceRecordedHeldInputData **);
    bool (*object_ctor_held_data)(void *,const MarvelSourceRecordedHeldInputData *);
    bool (*write_held_data)(void *,const MarvelSourceScalarAction *,const MarvelSourceRecordedHeldInputData *);
} MarvelSourceHeldActionCtorOps;
bool marvel_source_held_action_ctor(const MarvelSourceHeldActionCtorOps *,const MarvelSourceScalarAction *);
bool marvel_source_recorded_held_data_ctor(const MarvelSourceHeldActionCtorOps *,const MarvelSourceRecordedHeldInputData *);
bool marvel_source_recordable_held_action_ctor(const MarvelSourceHeldActionCtorOps *,const MarvelSourceScalarAction *);
bool marvel_source_held_get_initial_delay(const MarvelSourceHeldActionCtorOps *,const MarvelSourceScalarAction *,float *);
bool marvel_source_held_get_repeat_delay(const MarvelSourceHeldActionCtorOps *,const MarvelSourceScalarAction *,float *);
bool marvel_source_held_set_initial_delay(const MarvelSourceHeldActionCtorOps *,const MarvelSourceScalarAction *,float);
bool marvel_source_held_set_repeat_delay(const MarvelSourceHeldActionCtorOps *,const MarvelSourceScalarAction *,float);
#endif

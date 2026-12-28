#ifndef MARVEL_SOURCE_INPUT_RECORDING_LIFECYCLE_H
#define MARVEL_SOURCE_INPUT_RECORDING_LIFECYCLE_H
#include "marvel_source_input_action_value.h"

/* Actual original retained data objects; opaque const handles identify
 * backing storage, setters write that exact object's original field.
 * No data object creation, recorded flags, real input, playback activation,
 * synthetic events or replacement device created by this module. */
typedef struct MarvelSourceInputRecordingLifecycleOps {
    const MarvelSourceInputActionHeldOps *held;
    const MarvelSourceInputActionValueOps *value;
    bool (*get_recorded_type)(void *,const MarvelSourceRecordedInputData *,int32_t *);
    bool (*set_recorded_triggered)(void *,const MarvelSourceRecordedInputData *,bool);
    bool (*set_recorded_just_triggered)(void *,const MarvelSourceRecordedInputData *,bool);
    bool (*set_recorded_value)(void *,const MarvelSourceRecordedInputData *,float);
    bool (*set_recorded_value_just_pressed)(void *,const MarvelSourceRecordedInputData *,float);
    bool (*set_held_recorded_just_triggered)(void *,const MarvelSourceRecordedHeldInputData *,bool);
} MarvelSourceInputRecordingLifecycleOps;

/* Direct original method bodies only. Actual externally owned callbacks
 * must qualify original object/data identities and exact source queries.
 * A failing callback stops later work; completed writes are not reverted. */
bool marvel_source_recordable_action_record(const MarvelSourceInputRecordingLifecycleOps *,const MarvelSourceScalarAction *,int32_t,const MarvelSourceRecordedInputData *);
bool marvel_source_recordable_action_playback(const MarvelSourceInputRecordingLifecycleOps *,const MarvelSourceScalarAction *,const MarvelSourceRecordedInputData *);
bool marvel_source_recordable_held_record(const MarvelSourceInputRecordingLifecycleOps *,const MarvelSourceScalarAction *,int32_t);
bool marvel_source_recordable_held_playback(const MarvelSourceInputRecordingLifecycleOps *,const MarvelSourceScalarAction *,const MarvelSourceRecordedHeldInputData *);
#endif

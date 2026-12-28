#ifndef MARVEL_SOURCE_RECORDED_DIRECTION_DATA_CTORS_H
#define MARVEL_SOURCE_RECORDED_DIRECTION_DATA_CTORS_H
#include "marvel_source_direction_init.h"
#include "marvel_source_input_action_edges.h"

/* Actual source reserved RecordedDirectionData object and same existing
 * axis/ID/ordinary recorded action data identities. No new fake state,
 * platform action or actual recording/playback is performed here. */
typedef struct MarvelSourceRecordedDirectionDataCtorOps {
    const MarvelSourceDirectionActionSetBindingOps *binding;
    const MarvelSourceInputActionEdgeOps *edges;
    bool (*object_ctor)(void *,const MarvelSourceRecordedDirectionData *);
    /* Actual isinst RecordableInputAction: result same source reference
     * or genuine null. Distinct RecordableHeldInputAction is not substituted. */
    bool (*isinst_recordable_action)(void *,const MarvelSourceScalarAction *,const MarvelSourceScalarAction **);
    bool (*set_axis_data)(void *,const MarvelSourceRecordedDirectionData *,MarvelSourceDirectionAxis,const MarvelSourceRecordedInputData *);
    bool (*get_axis_data)(void *,const MarvelSourceRecordedDirectionData *,MarvelSourceDirectionAxis,const MarvelSourceRecordedInputData **);
    bool (*set_recorded_type)(void *,const MarvelSourceRecordedInputData *,int32_t);
    /* Exact external newobj #11650 on genuine reserved source object. */
    bool (*construct_action_data)(void *,int32_t,const MarvelSourceRecordedInputData **);
} MarvelSourceRecordedDirectionDataCtorOps;

/* #11700 retained direction constructor, #11699 distinct noarg ctor.
 * Actual earlier writes remain on failure; no fallback data allocation. */
bool marvel_source_recorded_direction_data_ctor_from_action(const MarvelSourceRecordedDirectionDataCtorOps *,const MarvelSourceRecordedDirectionData *,const MarvelSourceDirectionAction *);
bool marvel_source_recorded_direction_data_ctor(const MarvelSourceRecordedDirectionDataCtorOps *,const MarvelSourceRecordedDirectionData *);
#endif

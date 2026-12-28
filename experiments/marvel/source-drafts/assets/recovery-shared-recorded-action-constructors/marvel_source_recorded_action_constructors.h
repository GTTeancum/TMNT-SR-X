#ifndef MARVEL_SOURCE_RECORDED_ACTION_CONSTRUCTORS_H
#define MARVEL_SOURCE_RECORDED_ACTION_CONSTRUCTORS_H
#include "marvel_source_input_action_edges.h"

/* Actual reserved ordinary recorded-data/action source identities. The
 * backing Type store is identical to original #11649 setter body; this
 * owner can serve existing direction child Type and data constructor
 * callbacks. No actual recording flag/input/platform or fake allocation. */
typedef struct MarvelSourceRecordedActionCtorOps {
    const MarvelSourceInputActionEdgeOps *edge;
    bool (*write_type_field)(void *,const MarvelSourceRecordedInputData *,int32_t);
    bool (*object_ctor_data)(void *,const MarvelSourceRecordedInputData *);
    bool (*reserve_recorded_data)(void *,const MarvelSourceRecordedInputData **);
    bool (*write_recorded_data_field)(void *,const MarvelSourceScalarAction *,const MarvelSourceRecordedInputData *);
    /* Qualified exact original InputAction #11760 on same reserved action;
     * no fake empty collection or bypassed constructor. */
    bool (*base_input_action_ctor)(void *,const MarvelSourceScalarAction *);
} MarvelSourceRecordedActionCtorOps;

/* Exact #11649/#11650/#11658 bodies, failed later source operations do not
 * reverse earlier actual writes. No derived platform input activation. */
bool marvel_source_recorded_action_data_set_type(const MarvelSourceRecordedActionCtorOps *,const MarvelSourceRecordedInputData *,int32_t);
bool marvel_source_recorded_action_data_ctor(const MarvelSourceRecordedActionCtorOps *,const MarvelSourceRecordedInputData *,int32_t);
bool marvel_source_recordable_action_ctor(const MarvelSourceRecordedActionCtorOps *,const MarvelSourceScalarAction *);
#endif

#ifndef MARVEL_SOURCE_INPUT_ACTION_VALUE_H
#define MARVEL_SOURCE_INPUT_ACTION_VALUE_H
#include "marvel_source_input_action_edges.h"

typedef enum MarvelSourceActionValueBody {
    MARVEL_SOURCE_ACTION_VALUE_BASE=1,       /* #11791 */
    MARVEL_SOURCE_ACTION_VALUE_RECORDABLE=2  /* #11665 */
} MarvelSourceActionValueBody;

/* Same actual input owner, collection, source virtual-edge and retained
 * recorded identities as prior action-edge helper. Additional actual value
 * method qualification and distinct original recorded field reads only. */
typedef struct MarvelSourceInputActionValueOps {
    const MarvelSourceInputActionEdgeOps *edge;
    bool (*resolve_action_value_body)(void *,const MarvelSourceScalarAction *,MarvelSourceActionValueBody *);
    bool (*get_recorded_value)(void *,const MarvelSourceRecordedInputData *,float *);
    bool (*get_recorded_value_just_pressed)(void *,const MarvelSourceRecordedInputData *,float *);
} MarvelSourceInputActionValueOps;

/* Exact original ParisMath.Clamp(Single,Single,Single) #12378, including
 * reversed bound collapse and original unordered comparisons. */
float marvel_source_paris_clamp_single(float,float,float);

/* Actual source method/receiver qualification required. True status writes
 * exact source value (including zero/nonfinite); false leaves output alone.
 * No device access, scan, input simulation or action ownership is created. */
bool marvel_source_action_base_get_value(const MarvelSourceInputActionValueOps *,const MarvelSourceScalarAction *,int32_t,bool,bool,float *);
bool marvel_source_action_recordable_get_value(const MarvelSourceInputActionValueOps *,const MarvelSourceScalarAction *,int32_t,bool,bool,float *);
bool marvel_source_action_virtual_get_value(const MarvelSourceInputActionValueOps *,const MarvelSourceScalarAction *,int32_t,bool,bool,float *);
#endif

#ifndef MARVEL_SOURCE_INPUT_ACTION_RETAINED_METADATA_H
#define MARVEL_SOURCE_INPUT_ACTION_RETAINED_METADATA_H
#include "marvel_source_input_action_base_constructors.h"
#include "marvel_source_input_action_edges.h"
typedef struct MarvelSourceInputActionRetainedMetadataOps {
    const MarvelSourceInputActionCtorOps *ctor;
    const MarvelSourceInputActionEdgeOps *edge;
    bool (*write_prioritized_action)(void *,const MarvelSourceScalarAction *,const MarvelSourceScalarAction *);
} MarvelSourceInputActionRetainedMetadataOps;
bool marvel_source_input_action_get_default_inputs(const MarvelSourceInputActionRetainedMetadataOps *,const MarvelSourceScalarAction *,const MarvelSourceActionDefaultInputCollection **);
bool marvel_source_input_action_set_default_inputs(const MarvelSourceInputActionRetainedMetadataOps *,const MarvelSourceScalarAction *,const MarvelSourceActionDefaultInputCollection *);
bool marvel_source_input_action_get_editor_inputs(const MarvelSourceInputActionRetainedMetadataOps *,const MarvelSourceScalarAction *,const MarvelSourceActionObservableInputCollection **);
bool marvel_source_input_action_get_json_inputs(const MarvelSourceInputActionRetainedMetadataOps *,const MarvelSourceScalarAction *,const MarvelSourceDirectionInputs **);
bool marvel_source_input_action_get_was_just_reset(const MarvelSourceInputActionRetainedMetadataOps *,const MarvelSourceScalarAction *,bool *);
bool marvel_source_input_action_set_was_just_reset(const MarvelSourceInputActionRetainedMetadataOps *,const MarvelSourceScalarAction *,bool);
bool marvel_source_input_action_get_prioritized_action(const MarvelSourceInputActionRetainedMetadataOps *,const MarvelSourceScalarAction *,const MarvelSourceScalarAction **);
bool marvel_source_input_action_set_prioritized_action(const MarvelSourceInputActionRetainedMetadataOps *,const MarvelSourceScalarAction *,const MarvelSourceScalarAction *);
#endif

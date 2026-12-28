#ifndef MARVEL_SOURCE_ACTION_CUSTOMIZATION_MUTATORS_H
#define MARVEL_SOURCE_ACTION_CUSTOMIZATION_MUTATORS_H
#include "marvel_source_action_input_bindings.h"
typedef struct MarvelSourceInputCustomizationEnumerator MarvelSourceInputCustomizationEnumerator;
typedef struct MarvelSourceActionCustomizationMutatorOps {
    const MarvelSourceActionDefaultControllerOps *defaults;
    bool (*add)(void *,const MarvelSourceDirectionInputs *,const MarvelSourceDirectionInputData *);
    bool (*begin)(void *,const MarvelSourceInputEnumerable *,MarvelSourceInputCustomizationEnumerator **);
    bool (*move)(void *,MarvelSourceInputCustomizationEnumerator *,bool *);
    bool (*current)(void *,MarvelSourceInputCustomizationEnumerator *,const MarvelSourceDirectionInputData **);
    bool (*dispose)(void *,MarvelSourceInputCustomizationEnumerator *);
} MarvelSourceActionCustomizationMutatorOps;
bool marvel_source_action_add_customization(const MarvelSourceActionCustomizationMutatorOps *,const MarvelSourceScalarAction *,int32_t,const MarvelSourceDirectionInputData *);
bool marvel_source_action_add_customizations(const MarvelSourceActionCustomizationMutatorOps *,const MarvelSourceScalarAction *,int32_t,const MarvelSourceInputEnumerable *);
bool marvel_source_action_replace_customization(const MarvelSourceActionCustomizationMutatorOps *,const MarvelSourceScalarAction *,const MarvelSourceDirectionInputData *);
bool marvel_source_action_replace_customizations(const MarvelSourceActionCustomizationMutatorOps *,const MarvelSourceScalarAction *,const MarvelSourceInputEnumerable *);
#endif

#ifndef MARVEL_SOURCE_INPUT_ACTION_MANAGER_LOAD_H
#define MARVEL_SOURCE_INPUT_ACTION_MANAGER_LOAD_H
#include "marvel_source_input_action_manager_ctor.h"
#include "marvel_source_input_manager_registration.h"

typedef struct MarvelSourceInputActionPathEnumerable MarvelSourceInputActionPathEnumerable;
typedef struct MarvelSourceInputActionPathEnumerator MarvelSourceInputActionPathEnumerator;

/* Actual original IEnumerable<String> input paths and same typed context/
 * manager/list owners. No actual files, format parsing or asset loading
 * supplied here. Actual source resource callback is mandatory at source
 * boundary; no guessed resource or fallback registration. */
typedef struct MarvelSourceInputActionManagerLoadOps {
    const MarvelSourceInputActionManagerCtorOps *manager;
    const MarvelSourceInputManagerRegistrationOps *registry;
    bool (*begin_paths)(void *,const MarvelSourceInputActionPathEnumerable *,MarvelSourceInputActionPathEnumerator **);
    bool (*move_next_path)(void *,MarvelSourceInputActionPathEnumerator *,bool *);
    bool (*current_path)(void *,MarvelSourceInputActionPathEnumerator *,const MarvelSourceInputSetName **);
    bool (*dispose_paths)(void *,MarvelSourceInputActionPathEnumerator *);
    /* Original String.LastIndexOf(".") and String.Substring(0,index),
     * exact source String behavior, no host path normalization. */
    bool (*last_index_of_dot)(void *,const MarvelSourceInputSetName *,int32_t *);
    bool (*substring)(void *,const MarvelSourceInputSetName *,int32_t,int32_t,const MarvelSourceInputSetName **);
    /* Actual ContextManager.LoadContent<InputActionSet> #20057 qualified
     * provider; source true+null is distinct from failed read. No asset
     * operation performed in this independent source module or test. */
    bool (*load_input_action_set)(void *,const MarvelSourceDirectionContextManager *,const MarvelSourceInputSetName *,const MarvelSourceInputActionSet **);
} MarvelSourceInputActionManagerLoadOps;

bool marvel_source_input_action_remove_extension(const MarvelSourceInputActionManagerLoadOps *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName **);
bool marvel_source_input_action_manager_load_sets(const MarvelSourceInputActionManagerLoadOps *,const MarvelSourceInputActionManager *,const MarvelSourceInputActionPathEnumerable *);
#endif

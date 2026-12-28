#ifndef MARVEL_SOURCE_CONTROLLER_PROMPT_BUTTONS_H
#define MARVEL_SOURCE_CONTROLLER_PROMPT_BUTTONS_H
#include "marvel_source_input_button_mapping.h"
#include "marvel_source_input_id_binding.h"

typedef struct MarvelSourcePromptButtonList MarvelSourcePromptButtonList;
typedef struct MarvelSourceInputEnumerableEnumerator MarvelSourceInputEnumerableEnumerator;

/* Real source enumerable/interface, list and manager references. Distinct
 * original #11588 platform binding remains external qualified provider;
 * no Steam/device query, input dispatch, or prompt rendering here. */
typedef struct MarvelSourceControllerPromptButtonsOps {
    const MarvelSourceInputManagerActionInputsOps *inputs;
    const MarvelSourceInputIdBindingOps *id_binding;
    const MarvelSourceInputButtonMappingOps *mapping;
    bool (*clear_buttons)(void *,MarvelSourcePromptButtonList *);
    bool (*add_button)(void *,MarvelSourcePromptButtonList *,int32_t);
    bool (*begin)(void *,const MarvelSourceInputEnumerable *,MarvelSourceInputEnumerableEnumerator **);
    bool (*move_next)(void *,MarvelSourceInputEnumerableEnumerator *,bool *);
    bool (*get_current)(void *,MarvelSourceInputEnumerableEnumerator *,const MarvelSourceDirectionInputData **);
    bool (*dispose)(void *,MarvelSourceInputEnumerableEnumerator *);
    /* Only actual InputActionID.GetButtonForInput #11588 may supply this
     * branch; unavailable means operational failure, not stock fallback. */
    bool (*get_platform_binding_buttons)(void *,const MarvelSourceScalarId *,int32_t,uint64_t,int32_t *,MarvelSourcePromptButtonList *,bool *);
} MarvelSourceControllerPromptButtonsOps;

/* Output type is original byref; prior type/list writes persist on later
 * failure. Source result true/false written only on successful completion. */
bool marvel_source_controller_default_buttons_for_inputs(const MarvelSourceControllerPromptButtonsOps *,int32_t,const MarvelSourceInputEnumerable *,int32_t *,MarvelSourcePromptButtonList *,bool *);
bool marvel_source_controller_default_buttons_for_action(const MarvelSourceControllerPromptButtonsOps *,const MarvelSourceScalarController *,const MarvelSourceScalarId *,int32_t *,MarvelSourcePromptButtonList *,bool *);
#endif

#include "marvel_source_input_manager_init_composition.h"
static bool valid(const MarvelSourceInputManagerInitCompositionOps *o)
{
    const MarvelSourceDirectionActionIdCompositionOps *d=o?o->direction:0;
    const MarvelSourceDirectionActionSetBindingOps *b=d&&d->action&&d->action->direction?d->action->direction->binding:0;
    /* Same actual retained manager/list owner as child ID lookup. No
     * separate registry or copied source action traversal. */
    return o&&o->init&&o->init->lookup&&b&&b->scalar_binding&&
        b->scalar_binding->lookup==o->init->lookup;
}
typedef struct InitContext {const MarvelSourceInputManagerInitCompositionOps *ops;} InitContext;
static bool init_child(void *ctx,const MarvelSourceDirectionAction *a)
{
    const MarvelSourceInputManagerInitCompositionOps *o=((const InitContext*)ctx)->ops;
    return valid(o)&&marvel_source_direction_action_virtual_init_composed(o->direction,a);
}
bool marvel_source_input_action_set_init_composed(const MarvelSourceInputManagerInitCompositionOps *o,const MarvelSourceInputActionSet *set)
{
    InitContext c={o};
    return valid(o)&&marvel_source_input_action_set_init_with_child(o->init,set,&c,init_child);
}
bool marvel_source_input_action_manager_init_composed(const MarvelSourceInputManagerInitCompositionOps *o,const MarvelSourceInputActionManager *m)
{
    InitContext c={o};
    return valid(o)&&marvel_source_input_action_manager_init_with_child(o->init,m,&c,init_child);
}

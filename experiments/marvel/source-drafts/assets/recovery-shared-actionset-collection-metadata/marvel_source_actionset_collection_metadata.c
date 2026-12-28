#include "marvel_source_actionset_collection_metadata.h"
static const MarvelSourceInputActionLookupOps *lookup(const MarvelSourceActionSetCollectionMetadataOps *o)
{return o&&o->set&&o->set->membership?o->set->membership->lookup:0;}
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceActionSetCollectionMetadataOps *o)
{
    const MarvelSourceInputActionLookupOps *l=lookup(o);
    return l&&l->actionset&&l->actionset->lifecycle?l->actionset->lifecycle->scalar:0;
}
/* Original four metadata getters (#11885, #11887, #11890, #11892).
 * Current actual wrapper read once, actual Collection or List returned
 * unchanged. Null wrapper fails callvirt; null returned view is valid. */
#define VIEW(fn,wrapper,T,getwrapper,getview) \
bool fn(const MarvelSourceActionSetCollectionMetadataOps *o,const MarvelSourceInputActionSet *a,T **out) \
{const MarvelSourceInputScalarOps *s=scalar(o);const wrapper *w=0;T *v=0; \
 if(!s||!a||!out||!getwrapper||!getwrapper(s->ctx,a,&w)||!w|| \
    !getview||!getview(s->ctx,w,&v))return false;\
 *out=v;return true;}
VIEW(marvel_source_action_set_get_editor_actions,MarvelSourceInputActionCollection,const MarvelSourceActionSetScalarObservable,lookup(o)->actionset->get_actions,o->set->get_actions_observable)
VIEW(marvel_source_action_set_get_json_actions,MarvelSourceInputActionCollection,const MarvelSourceActionSetScalarList,lookup(o)->actionset->get_actions,o->get_actions_list)
VIEW(marvel_source_action_set_get_editor_directions,MarvelSourceInputDirectionCollection,const MarvelSourceActionSetDirectionObservable,lookup(o)->get_directions,o->set->get_directions_observable)
VIEW(marvel_source_action_set_get_json_directions,MarvelSourceInputDirectionCollection,const MarvelSourceActionSetDirectionList,lookup(o)->get_directions,o->get_directions_list)
/* #11915 actual retained delegate once, null bypass. Actual new args and
 * invoke same captured handler with set receiver. */
bool marvel_source_action_set_notify_property(const MarvelSourceActionSetCollectionMetadataOps *o,const MarvelSourceInputActionSet *a,const MarvelSourceInputSetName *p)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceActionSetChangedHandler *h=0;
    const MarvelSourceInputActionChangedArgs *args=0;
    if(!s||!a||!o->read_changed_handler||!o->read_changed_handler(s->ctx,a,&h))return false;
    return !h||(o->construct_changed_args&&o->construct_changed_args(s->ctx,p,&args)&&args&&
        o->invoke_changed_handler&&o->invoke_changed_handler(s->ctx,h,a,args));
}
/* #11914 ignore sender, read actual incoming PropertyChangedEventArgs
 * PropertyName before notification even if actual set has no subscriber. */
bool marvel_source_action_set_forward_property_changed(const MarvelSourceActionSetCollectionMetadataOps *o,const MarvelSourceInputActionSet *a,const MarvelSourceInputActionChangedArgs *args)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceInputSetName *p=0;
    return s&&a&&args&&o->get_property_name&&o->get_property_name(s->ctx,args,&p)&&
        marvel_source_action_set_notify_property(o,a,p);
}

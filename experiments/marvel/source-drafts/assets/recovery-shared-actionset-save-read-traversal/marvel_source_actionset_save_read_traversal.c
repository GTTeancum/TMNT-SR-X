#include "marvel_source_actionset_save_read_traversal.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceInputSaveReadTraversalOps *o)
{return o&&o->lookup&&o->lookup->actionset&&o->lookup->actionset->lifecycle?o->lookup->actionset->lifecycle->scalar:0;}
/* #11911 exact count/name/lookup/temporary constructor/read. Direction
 * count follows completed scalar loop. Negative signed counts skip loop as
 * original IL blt; no inferred validation or registration. */
bool marvel_source_input_action_set_read_save(const MarvelSourceInputSaveReadTraversalOps *o,const MarvelSourceInputActionSet *set,const MarvelSourceInputSaveReader *r,int32_t version)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    int32_t n;
    if(!s||!set||!r||!o->read_int32||!o->read_int32(s->ctx,r,&n))return false;
    for(int32_t i=0;i<n;++i){
        const MarvelSourceInputSetName *name=0;
        const MarvelSourceScalarAction *a=0;
        if(!o->read_string||!o->read_string(s->ctx,r,&name)||
           !marvel_source_input_set_get_action_by_name(o->lookup,set,name,&a))return false;
        if(!a&&(!o->construct_action||!o->construct_action(s->ctx,&a)||!a))return false;
        if(!o->virtual_action_read||!o->virtual_action_read(s->ctx,a,r,version))return false;
    }
    if(!o->read_int32(s->ctx,r,&n))return false;
    for(int32_t i=0;i<n;++i){
        const MarvelSourceInputSetName *name=0;
        const MarvelSourceDirectionAction *d=0;
        if(!o->read_string||!o->read_string(s->ctx,r,&name)||
           !marvel_source_input_set_get_direction_by_name(o->lookup,set,name,&d))return false;
        if(!d&&(!o->construct_direction||!o->construct_direction(s->ctx,&d)||!d))return false;
        if(!o->virtual_direction_read||!o->virtual_direction_read(s->ctx,d,r,version))return false;
    }
    return true;
}
/* #11871 genuine retained GetActionSet by name. Missing creates noarg
 * temporary only, not named constructor or registry Add. Original direct
 * InputActionSet.ReadSave (nonvirtual method) is composed above. */
bool marvel_source_input_action_manager_read_save(const MarvelSourceInputSaveReadTraversalOps *o,const MarvelSourceInputActionManager *m,const MarvelSourceInputSaveReader *r,int32_t version)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    int32_t n;
    if(!s||!m||!r||!o->read_int32||!o->read_int32(s->ctx,r,&n))return false;
    for(int32_t i=0;i<n;++i){
        const MarvelSourceInputSetName *name=0;
        const MarvelSourceInputActionSet *set=0;
        if(!o->read_string||!o->read_string(s->ctx,r,&name)||
           !marvel_source_input_manager_get_set_by_name(o->lookup,m,name,&set))return false;
        if(!set&&(!o->construct_set||!o->construct_set(s->ctx,&set)||!set))return false;
        if(!marvel_source_input_action_set_read_save(o,set,r,version))return false;
    }
    return true;
}

#include "marvel_source_json_observable_collection.h"
static bool valid(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c)
{return o&&o->type&&c;}
/* #17397/#17399 actual nullable retained fields, no copies. */
bool marvel_source_json_observable_get_list(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c,const MarvelSourceObservableList **out)
{
    const MarvelSourceObservableList *l=0;
    if(!valid(o,c)||!out||!o->read_list||!o->read_list(o->ctx,c,&l))return false;
    *out=l;return true;
}
bool marvel_source_json_observable_get_collection(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c,const MarvelSourceObservableView **out)
{
    const MarvelSourceObservableView *v=0;
    if(!valid(o,c)||!out||!o->read_collection||!o->read_collection(o->ctx,c,&v))return false;
    *out=v;return true;
}
/* #17396 exact List<T>, ObservableCollection<T>, shouldSync=true
 * field writes before Object; reread collection and construct original
 * delegate before callvirt subscribe. Null collection still evaluates
 * delegate ctor before failing callvirt. */
bool marvel_source_json_observable_collection_ctor(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c)
{
    const MarvelSourceObservableList *l=0;
    const MarvelSourceObservableView *v=0;
    const MarvelSourceObservableChangedDelegate *h=0;
    if(!valid(o,c)||!o->new_list||!o->new_list(o->ctx,o->type,&l)||!l||
       !o->write_list||!o->write_list(o->ctx,c,l)||
       !o->new_collection||!o->new_collection(o->ctx,o->type,&v)||!v||
       !o->write_collection||!o->write_collection(o->ctx,c,v)||
       !o->write_should_sync||!o->write_should_sync(o->ctx,c,true)||
       !o->object_ctor||!o->object_ctor(o->ctx,c))return false;
    return marvel_source_json_observable_get_collection(o,c,&v)&&
        o->construct_changed_delegate&&o->construct_changed_delegate(o->ctx,c,&h)&&h&&v&&
        o->subscribe_changed&&o->subscribe_changed(o->ctx,v,h);
}
/* #17401 despite source name, copies List -> Collection. Guard false
 * skips; otherwise false before clear, actual List<T>.Enumerator, reread
 * collection for each Add. Restore true only after successful disposal;
 * original failure leaves _shouldSync false. */
bool marvel_source_json_observable_sync_collection_to_list(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c)
{
    const MarvelSourceObservableList *l=0;
    const MarvelSourceObservableView *v=0;
    MarvelSourceObservableListEnumerator *en=0;
    bool sync,ok=false,more;
    if(!valid(o,c)||!o->read_should_sync||!o->read_should_sync(o->ctx,c,&sync))return false;
    if(!sync)return true;
    if(!o->write_should_sync||!o->write_should_sync(o->ctx,c,false)||
       !marvel_source_json_observable_get_collection(o,c,&v)||!v||!o->collection_clear||!o->collection_clear(o->ctx,v)||
       !marvel_source_json_observable_get_list(o,c,&l)||!l||!o->begin_list_value||
       !o->begin_list_value(o->ctx,l,&en)||!en)return false;
    for(;;){
        const MarvelSourceObservableValue *item=0;
        if(!o->move_list||!o->move_list(o->ctx,en,&more))break;
        if(!more){ok=true;break;}
        v=0;
        if(!o->current_list||!o->current_list(o->ctx,en,&item)||
           !marvel_source_json_observable_get_collection(o,c,&v)||!v||
           !o->collection_add||!o->collection_add(o->ctx,v,item))break;
    }
    if(!o->dispose_list||!o->dispose_list(o->ctx,en)||!ok)return false;
    return o->write_should_sync(o->ctx,c,true);
}
/* #17402 reverse Collection -> List, actual separate interface
 * enumeration/retained list rereads. #17417 calls this directly. */
bool marvel_source_json_observable_sync_list_to_collection(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c)
{
    const MarvelSourceObservableList *l=0;
    const MarvelSourceObservableView *v=0;
    MarvelSourceObservableViewEnumerator *en=0;
    bool sync,ok=false,more;
    if(!valid(o,c)||!o->read_should_sync||!o->read_should_sync(o->ctx,c,&sync))return false;
    if(!sync)return true;
    if(!o->write_should_sync||!o->write_should_sync(o->ctx,c,false)||
       !marvel_source_json_observable_get_list(o,c,&l)||!l||!o->list_clear||!o->list_clear(o->ctx,l)||
       !marvel_source_json_observable_get_collection(o,c,&v)||!v||!o->begin_collection||
       !o->begin_collection(o->ctx,v,&en)||!en)return false;
    for(;;){
        const MarvelSourceObservableValue *item=0;
        if(!o->move_collection||!o->move_collection(o->ctx,en,&more))break;
        if(!more){ok=true;break;}
        l=0;
        if(!o->current_collection||!o->current_collection(o->ctx,en,&item)||
           !marvel_source_json_observable_get_list(o,c,&l)||!l||
           !o->list_add||!o->list_add(o->ctx,l,item))break;
    }
    if(!o->dispose_collection||!o->dispose_collection(o->ctx,en)||!ok)return false;
    return o->write_should_sync(o->ctx,c,true);
}
bool marvel_source_json_observable_on_collection_changed(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c)
{return marvel_source_json_observable_sync_list_to_collection(o,c);}
/* #17410/#17411 actual List first then Collection; no added sync guard.
 * Genuine collection callbacks may dispatch their original notification;
 * this module does not fabricate that event. */
bool marvel_source_json_observable_add(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c,const MarvelSourceObservableValue *x)
{
    const MarvelSourceObservableList *l=0;
    const MarvelSourceObservableView *v=0;
    return marvel_source_json_observable_get_list(o,c,&l)&&l&&o->list_add&&o->list_add(o->ctx,l,x)&&
        marvel_source_json_observable_get_collection(o,c,&v)&&v&&o->collection_add&&o->collection_add(o->ctx,v,x);
}
bool marvel_source_json_observable_clear(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c)
{
    const MarvelSourceObservableList *l=0;
    const MarvelSourceObservableView *v=0;
    return marvel_source_json_observable_get_list(o,c,&l)&&l&&o->list_clear&&o->list_clear(o->ctx,l)&&
        marvel_source_json_observable_get_collection(o,c,&v)&&v&&o->collection_clear&&o->collection_clear(o->ctx,v);
}
/* #17414 list Remove false skips; successful true returns exact
 * collection Remove result, not unconditionally true. */
bool marvel_source_json_observable_remove(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c,const MarvelSourceObservableValue *x,bool *out)
{
    const MarvelSourceObservableList *l=0;
    const MarvelSourceObservableView *v=0;
    bool removed;
    if(!out||!marvel_source_json_observable_get_list(o,c,&l)||!l||!o->list_remove||!o->list_remove(o->ctx,l,x,&removed))return false;
    if(removed&&(!marvel_source_json_observable_get_collection(o,c,&v)||!v||!o->collection_remove||
        !o->collection_remove(o->ctx,v,x,&removed)))return false;
    *out=removed;return true;
}
/* #17403/04/05/07/12 original list-only query methods. No guessed
 * bounds, normalization, or element equality implementation. */
#define QUERY0(fn,T,provider) \
bool fn(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c,T *out) \
{const MarvelSourceObservableList *l=0;T x; \
 if(!out||!marvel_source_json_observable_get_list(o,c,&l)||!l||!o->provider||!o->provider(o->ctx,l,&x))return false; \
 *out=x;return true;}
QUERY0(marvel_source_json_observable_count,int32_t,list_count)
QUERY0(marvel_source_json_observable_is_read_only,bool,list_is_read_only)
#define QUERY1(fn,A,T,provider) \
bool fn(const MarvelSourceJsonObservableCollectionOps *o,const MarvelSourceObservableCollection *c,A a,T *out) \
{const MarvelSourceObservableList *l=0;T x; \
 if(!out||!marvel_source_json_observable_get_list(o,c,&l)||!l||!o->provider||!o->provider(o->ctx,l,a,&x))return false; \
 *out=x;return true;}
QUERY1(marvel_source_json_observable_get_item,int32_t,const MarvelSourceObservableValue *,list_get_item)
QUERY1(marvel_source_json_observable_index_of,const MarvelSourceObservableValue *,int32_t,list_index_of)
QUERY1(marvel_source_json_observable_contains,const MarvelSourceObservableValue *,bool,list_contains)

/* #17415 and #17416 identical original List interface GetEnumerator. */
QUERY0(marvel_source_json_observable_get_enumerator,const MarvelSourceObservableListInterfaceEnumerator *,get_list_interface_enumerator)

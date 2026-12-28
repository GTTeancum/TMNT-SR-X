#ifndef MARVEL_ORIGINAL_POOL_MANAGER_METADATA_H
#define MARVEL_ORIGINAL_POOL_MANAGER_METADATA_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalPoolManagerMetadataOps {
    void *ctx;
    bool (*owns_manager)(void *,MarvelOriginalRepresentativeRef);
    bool (*context_manager)(void *,MarvelOriginalRepresentativeRef*);
    bool (*editor_mode)(void *,MarvelOriginalRepresentativeRef,bool*);
    bool (*lock_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*monitor_enter)(void *,MarvelOriginalRepresentativeRef);
    bool (*monitor_exit)(void *,MarvelOriginalRepresentativeRef);
    bool (*pools_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*contains_key)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool*);
    bool (*try_get_value)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool*,MarvelOriginalRepresentativeRef*);
    bool (*actual_first_or_default)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*list_enumerator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*enumerator_next)(void *,MarvelOriginalRepresentativeRef,bool*);
    bool (*enumerator_current)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*enumerator_dispose)(void *,MarvelOriginalRepresentativeRef);
    bool (*data_game_object)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*actual_disposed)(void *,MarvelOriginalRepresentativeRef,bool*);
} MarvelOriginalPoolManagerMetadataOps;
static inline bool mopmm_owned(MarvelOriginalRepresentativeRef manager,const MarvelOriginalPoolManagerMetadataOps*o)
{return o&&o->owns_manager&&marvel_original_representative_valid(manager)&&o->owns_manager(o->ctx,manager);}
#define MOPMM(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mopmm_owned(manager,o))
/* #12982/#12983: both independently read actual ContextManager.EditorMode,
 * non-editor reads actual _lock field then original Monitor operation.
 * No actual monitor or editor/runtime activation in fixture. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_lock_operation(MarvelOriginalRepresentativeRef manager,const MarvelOriginalPoolManagerMetadataOps*o,bool acquire)
{
    if(!mopmm_owned(manager,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef context={0},lock={0};bool editor;
    if(!MOPMM(context_manager,&context)||!marvel_original_representative_valid(context)||!MOPMM(editor_mode,context,&editor))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(editor)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    return MOPMM(lock_field,manager,&lock)&&marvel_original_representative_valid(lock)&&
       (acquire?MOPMM(monitor_enter,lock):MOPMM(monitor_exit,lock))?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #12995 HasPool actual dictionary.ContainsKey. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_has_pool(MarvelOriginalRepresentativeRef manager,const MarvelOriginalPoolManagerMetadataOps*o,MarvelOriginalRepresentativeRef name,bool*out)
{
    if(!out||!mopmm_owned(manager,o)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0};bool b;
    if(!MOPMM(pools_field,manager,&map)||!marvel_original_representative_valid(map)||!MOPMM(contains_key,map,name,&b))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=b;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #13008 original PeakObjectInPool, actual TryGetValue then original
 * Enumerable.FirstOrDefault<GameObjectData> MethodSpec0x3c2.
 * Returns actual Data, not Actor and not first disposed. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_peak_object(MarvelOriginalRepresentativeRef manager,const MarvelOriginalPoolManagerMetadataOps*o,MarvelOriginalRepresentativeRef name,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!mopmm_owned(manager,o)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef map={0},list={0},data={0};bool found;
    if(!MOPMM(pools_field,manager,&map)||!marvel_original_representative_valid(map)||!MOPMM(try_get_value,map,name,&found,&list))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(found&&(!marvel_original_representative_valid(list)||!MOPMM(actual_first_or_default,list,&data)||!marvel_original_representative_nullable(data)))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=data;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #12997 IsPoolObject literal false; no source actor/dictionary read. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_is_pool_object(MarvelOriginalRepresentativeRef manager,const MarvelOriginalPoolManagerMetadataOps*o,MarvelOriginalRepresentativeRef actor,bool*out)
{
    if(!out||!mopmm_owned(manager,o)||!marvel_original_representative_nullable(actor))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    *out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
/* #12996 read-only ObjectAvailable. Original AcquireLock, actual pool
 * lookup, actual list iteration and genuine actor Disposed predicate.
 * Enumerator finally; original outer ReleaseLock is only on normal
 * continuation (not a finally). No actor spawned, marked or removed. */
static inline MarvelOriginalRepresentativeResult marvel_original_pool_manager_object_available(MarvelOriginalRepresentativeRef manager,const MarvelOriginalPoolManagerMetadataOps*o,MarvelOriginalRepresentativeRef name,bool*out)
{
    if(!out||!mopmm_owned(manager,o)||!marvel_original_representative_nullable(name))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(marvel_original_pool_manager_lock_operation(manager,o,true)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    MarvelOriginalRepresentativeRef map={0},list={0},en={0};bool found,available=false;
    if(!MOPMM(pools_field,manager,&map)||!marvel_original_representative_valid(map)||!MOPMM(try_get_value,map,name,&found,&list))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(found){
        if(!marvel_original_representative_valid(list)||!MOPMM(list_enumerator,list,&en)||!marvel_original_representative_valid(en))
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        bool complete=false;
        for(;;){
            bool more,disposed;MarvelOriginalRepresentativeRef data={0},actor={0};
            if(!MOPMM(enumerator_next,en,&more))break;
            if(!more){complete=true;break;}
            if(!MOPMM(enumerator_current,en,&data)||!marvel_original_representative_valid(data)||
               !MOPMM(data_game_object,data,&actor)||!marvel_original_representative_valid(actor)||!MOPMM(actual_disposed,actor,&disposed))break;
            if(disposed){available=true;complete=true;break;}
        }
        if(!mopmm_owned(manager,o)||!MOPMM(enumerator_dispose,en)||!complete)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
    if(marvel_original_pool_manager_lock_operation(manager,o,false)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=available;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
#undef MOPMM
#endif

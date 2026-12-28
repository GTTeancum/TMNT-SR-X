#ifndef MARVEL_ORIGINAL_GAME_OBJECT_DISPOSED_H
#define MARVEL_ORIGINAL_GAME_OBJECT_DISPOSED_H
#include "marvel_original_game_object_construction.h"
#include "marvel_original_scene_reset_prefix.h"
typedef struct MarvelOriginalMessageUnlinkAllOps {
    void *ctx;
    bool (*owns_message_system)(void *,MarvelOriginalRepresentativeRef);
    bool (*links_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef*);
    bool (*list_count)(void *,MarvelOriginalRepresentativeRef,int32_t*);
    /* Actual original direct #13796 source unlink callback; no fake
     * link mutation or dispatch implementation. */
    bool (*actual_unlink)(void *,MarvelOriginalRepresentativeRef,int32_t,MarvelOriginalRepresentativeRef);
} MarvelOriginalMessageUnlinkAllOps;
static inline bool momu_owned(MarvelOriginalRepresentativeRef system,const MarvelOriginalMessageUnlinkAllOps*o)
{return o&&o->owns_message_system&&marvel_original_representative_valid(system)&&o->owns_message_system(o->ctx,system);}
#define MOMU(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&momu_owned(system,o))
/* #13797 MessageSystem.UnlinkAll actual direct source loop; each
 * condition reads fresh links field and Count. No actual unlink here
 * except genuine source callback contract. */
static inline MarvelOriginalRepresentativeResult marvel_original_message_unlink_all(MarvelOriginalRepresentativeRef system,const MarvelOriginalMessageUnlinkAllOps*o,MarvelOriginalRepresentativeRef object)
{
    if(!momu_owned(system,o)||!marvel_original_representative_nullable(object))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    for(int32_t i=0;;++i){
        MarvelOriginalRepresentativeRef links={0};int32_t count;
        if(!MOMU(links_field,system,&links)||!marvel_original_representative_valid(links)||!MOMU(list_count,links,&count)||count<0)
            return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
        if(i>=count)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
        if(!MOMU(actual_unlink,system,i,object))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    }
}
#undef MOMU
typedef struct MarvelOriginalParisObjectMessageOps {
    void *ctx;
    bool (*owns_object)(void *,MarvelOriginalRepresentativeRef);
    bool (*actual_message_system)(void *,MarvelOriginalRepresentativeRef*);
    bool (*bind_unlink_all)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalMessageUnlinkAllOps**);
} MarvelOriginalParisObjectMessageOps;
static inline bool mopom_owned(MarvelOriginalRepresentativeRef actor,const MarvelOriginalParisObjectMessageOps*o)
{return o&&o->owns_object&&marvel_original_representative_valid(actor)&&o->owns_object(o->ctx,actor);}
/* Original #9718 shared ParisObject.UnlinkAllMessages calls actual
 * Singleton then actual virtual #13797 for this retained receiver. */
static inline MarvelOriginalRepresentativeResult marvel_original_paris_object_unlink_messages(
    MarvelOriginalRepresentativeRef actor,const MarvelOriginalParisObjectMessageOps*o)
{
    if(!mopom_owned(actor,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef system={0};const MarvelOriginalMessageUnlinkAllOps*m=NULL;
    return o->actual_message_system&&o->actual_message_system(o->ctx,&system)&&mopom_owned(actor,o)&&
       marvel_original_representative_valid(system)&&o->bind_unlink_all&&o->bind_unlink_all(o->ctx,system,&m)&&
       mopom_owned(actor,o)&&m&&m->ctx==o->ctx&&
       marvel_original_message_unlink_all(system,m,actor)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&mopom_owned(actor,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
typedef struct MarvelOriginalGameObjectDisposedRef {
    MarvelOriginalRepresentativeRef object,actual_setter_occurrence;
} MarvelOriginalGameObjectDisposedRef;
typedef struct MarvelOriginalGameObjectDisposedOps {
    void *ctx;
    bool (*owns_setter)(void *,const MarvelOriginalGameObjectDisposedRef*);
    bool (*write_disposed)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*read_disposed)(void *,MarvelOriginalRepresentativeRef,bool*);
    const MarvelOriginalParisObjectMessageOps*messages;
    bool (*bind_scene_setter)(void *,MarvelOriginalRepresentativeRef,const MarvelOriginalGameObjectSceneOps**);
    bool (*write_creator)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*actual_datetime_now)(void *,MarvelOriginalRepresentativeRef*);
    bool (*write_disposed_time)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalGameObjectDisposedOps;
static inline bool mogod_owned(const MarvelOriginalGameObjectDisposedRef*r,const MarvelOriginalGameObjectDisposedOps*o)
{return r&&o&&o->owns_setter&&marvel_original_representative_valid(r->object)&&marvel_original_representative_valid(r->actual_setter_occurrence)&&o->owns_setter(o->ctx,r);}
#define MOGOD(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mogod_owned(r,o))
/* #9358 source setter, not a live actor disposal. Raw field write then
 * fresh field read; if true original direct #9718, direct R197 #9360
 * Scene(null), #9388 Creator(null), DateTime.Now then #9356 time field. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_set_disposed(
    const MarvelOriginalGameObjectDisposedRef*r,const MarvelOriginalGameObjectDisposedOps*o,bool requested)
{
    if(!mogod_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool current;
    if(!MOGOD(write_disposed,r->object,requested)||!MOGOD(read_disposed,r->object,&current))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(!current)return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
    const MarvelOriginalGameObjectSceneOps*a=NULL;MarvelOriginalRepresentativeRef time={0},null={0};
    return o->messages&&o->messages->ctx==o->ctx&&marvel_original_paris_object_unlink_messages(r->object,o->messages)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&mogod_owned(r,o)&&
       MOGOD(bind_scene_setter,r->object,&a)&&a&&a->ctx==o->ctx&&
       marvel_original_game_object_set_scene(r->object,a,null)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&mogod_owned(r,o)&&
       MOGOD(write_creator,r->object,null)&&MOGOD(actual_datetime_now,&time)&&marvel_original_representative_valid(time)&&
       MOGOD(write_disposed_time,r->object,time)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOGOD
typedef struct MarvelOriginalGameObjectCtorDisposedOps {
    void *ctx;
    bool (*owns_actual_ctor_setter)(void *,const MarvelOriginalGameObjectCtorBoundary*,const MarvelOriginalGameObjectDisposedRef*);
    const MarvelOriginalGameObjectDisposedOps*setter;
} MarvelOriginalGameObjectCtorDisposedOps;
/* Qualify actual nested #9358 target after R224 structural handoff.
 * Callback completion is not observed source constructor return. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_ctor_disposed_sequence(
    const MarvelOriginalGameObjectCtorBoundary*b,const MarvelOriginalGameObjectDisposedRef*r,const MarvelOriginalGameObjectCtorDisposedOps*o)
{
    if(!b||!r||!o||!o->owns_actual_ctor_setter||!o->setter||o->setter->ctx!=o->ctx||
       b->method!=9330u||b->call_il!=0xf3u||b->callee!=9358u||!b->disposed||
       !marvel_original_representative_valid(b->actual.occurrence)||b->actual.object.object!=r->object.object||
       b->actual.object.lifetime!=r->object.lifetime||!mogod_owned(r,o->setter)||
       !o->owns_actual_ctor_setter(o->ctx,b,r))
        return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return marvel_original_game_object_set_disposed(r,o->setter,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
       mogod_owned(r,o->setter)&&o->owns_actual_ctor_setter(o->ctx,b,r)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#endif

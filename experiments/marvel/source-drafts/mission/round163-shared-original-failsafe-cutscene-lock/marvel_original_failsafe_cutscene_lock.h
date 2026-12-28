#ifndef MARVEL_ORIGINAL_FAILSAFE_CUTSCENE_LOCK_H
#define MARVEL_ORIGINAL_FAILSAFE_CUTSCENE_LOCK_H
#include <stdbool.h>
#include <stdint.h>

typedef struct MarvelOriginalFailsafeObject {const void *object;uint64_t lifetime;} MarvelOriginalFailsafeObject;
typedef struct MarvelOriginalFailsafeRef {
    MarvelOriginalFailsafeObject scene,requests,disabling;
    const void *delay_backing,*check_backing;
} MarvelOriginalFailsafeRef;
typedef enum MarvelOriginalFailsafeResult {
    MARVEL_ORIGINAL_FAILSAFE_UNAVAILABLE,MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE,MARVEL_ORIGINAL_FAILSAFE_RETURNED
} MarvelOriginalFailsafeResult;
typedef struct MarvelOriginalFailsafeOps {
    void *ctx;
    bool (*owns)(void *,const MarvelOriginalFailsafeRef *);
    bool (*user_is_local)(void *,MarvelOriginalFailsafeObject,bool *);
    bool (*queue_contains)(void *,MarvelOriginalFailsafeObject,MarvelOriginalFailsafeObject,bool *);
    bool (*queue_enqueue)(void *,MarvelOriginalFailsafeObject,MarvelOriginalFailsafeObject);
    bool (*queue_count)(void *,MarvelOriginalFailsafeObject,int32_t *);
    bool (*queue_dequeue)(void *,MarvelOriginalFailsafeObject,MarvelOriginalFailsafeObject *);
    bool (*queue_clear)(void *,MarvelOriginalFailsafeObject);
    bool (*get_network)(void *,MarvelOriginalFailsafeObject *);
    bool (*network_is_host)(void *,MarvelOriginalFailsafeObject,bool *);
    bool (*get_packet_manager)(void *,MarvelOriginalFailsafeObject,MarvelOriginalFailsafeObject *);
    bool (*get_host)(void *,MarvelOriginalFailsafeObject,MarvelOriginalFailsafeObject *);
    bool (*write_packet)(void *,MarvelOriginalFailsafeObject,int,MarvelOriginalFailsafeObject,bool,MarvelOriginalFailsafeObject);
    bool (*get_delay)(void *,const MarvelOriginalFailsafeRef *,float *);
    bool (*set_delay)(void *,const MarvelOriginalFailsafeRef *,float);
    bool (*get_check)(void *,const MarvelOriginalFailsafeRef *,bool *);
    bool (*set_check)(void *,const MarvelOriginalFailsafeRef *,bool);
    bool (*get_enumerator)(void *,MarvelOriginalFailsafeObject,MarvelOriginalFailsafeObject *);
    bool (*move_next)(void *,MarvelOriginalFailsafeObject,bool *);
    bool (*get_current)(void *,MarvelOriginalFailsafeObject,MarvelOriginalFailsafeObject *);
    /* Exact original isinst, including genuine null/non-Cutscene result.
     * Provider must qualify returned actual interface/class identity. */
    bool (*as_cutscene_player)(void *,MarvelOriginalFailsafeObject,MarvelOriginalFailsafeObject *);
    bool (*is_playing)(void *,MarvelOriginalFailsafeObject,bool *);
    bool (*dispose)(void *,MarvelOriginalFailsafeObject);
} MarvelOriginalFailsafeOps;
static inline bool marvel_original_failsafe_valid(MarvelOriginalFailsafeObject a)
{return a.object&&a.lifetime;}
static inline bool marvel_original_failsafe_nullable(MarvelOriginalFailsafeObject a)
{return (!!a.object)==(!!a.lifetime);}
static inline bool marvel_original_failsafe_owns(const MarvelOriginalFailsafeRef *r,const MarvelOriginalFailsafeOps *o)
{return r&&o&&o->owns&&marvel_original_failsafe_valid(r->scene)&&marvel_original_failsafe_valid(r->requests)&&
    marvel_original_failsafe_valid(r->disabling)&&r->delay_backing&&r->check_backing&&o->owns(o->ctx,r);}
#define MFS_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&marvel_original_failsafe_owns(r,o))
static inline bool marvel_original_failsafe_host(const MarvelOriginalFailsafeRef *r,
    const MarvelOriginalFailsafeOps *o,bool *out)
{
    MarvelOriginalFailsafeObject network={0};
    return MFS_CALL(get_network,&network)&&marvel_original_failsafe_valid(network)&&MFS_CALL(network_is_host,network,out);
}
static inline bool marvel_original_failsafe_packet_manager(const MarvelOriginalFailsafeRef *r,
    const MarvelOriginalFailsafeOps *o,MarvelOriginalFailsafeObject *out)
{
    MarvelOriginalFailsafeObject network={0};
    return MFS_CALL(get_network,&network)&&marvel_original_failsafe_valid(network)&&
        MFS_CALL(get_packet_manager,network,out)&&marvel_original_failsafe_valid(*out);
}
/* #13206. A local source user skips the queue entirely. */
static inline MarvelOriginalFailsafeResult marvel_original_scene_add_failsafe_request(
    const MarvelOriginalFailsafeRef *r,const MarvelOriginalFailsafeOps *o,MarvelOriginalFailsafeObject user)
{
    if(!marvel_original_failsafe_owns(r,o)||!marvel_original_failsafe_valid(user))return MARVEL_ORIGINAL_FAILSAFE_UNAVAILABLE;
    bool local,contains;
    if(!MFS_CALL(user_is_local,user,&local))return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
    if(local)return MARVEL_ORIGINAL_FAILSAFE_RETURNED;
    if(!MFS_CALL(queue_contains,r->requests,user,&contains))return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
    if(!contains&&!MFS_CALL(queue_enqueue,r->requests,user))return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
    return MARVEL_ORIGINAL_FAILSAFE_RETURNED;
}
/* #13208. Fresh host check and actual source list enumerator. A playing
 * CutscenePlayer prevents the request; non-Cutscene objects do not. */
static inline MarvelOriginalFailsafeResult marvel_original_scene_cutscene_lock_sanity_check(
    const MarvelOriginalFailsafeRef *r,const MarvelOriginalFailsafeOps *o)
{
    if(!marvel_original_failsafe_owns(r,o))return MARVEL_ORIGINAL_FAILSAFE_UNAVAILABLE;
    bool host;
    if(!marvel_original_failsafe_host(r,o,&host))return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
    if(host)return MARVEL_ORIGINAL_FAILSAFE_RETURNED;
    MarvelOriginalFailsafeObject enumerator={0};
    if(!MFS_CALL(get_enumerator,r->disabling,&enumerator)||!marvel_original_failsafe_valid(enumerator))
        return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
    bool complete=false,playing=false;
    for(;;){
        bool more;MarvelOriginalFailsafeObject obj={0},cast={0};
        if(!MFS_CALL(move_next,enumerator,&more))break;
        if(!more){complete=true;break;}
        if(!MFS_CALL(get_current,enumerator,&obj)||!marvel_original_failsafe_nullable(obj)||
           !MFS_CALL(as_cutscene_player,obj,&cast)||!marvel_original_failsafe_nullable(cast))break;
        if(cast.object){
            if(!MFS_CALL(is_playing,cast,&playing))break;
            if(playing){complete=true;break;}
        }
    }
    if(!marvel_original_failsafe_owns(r,o)||!MFS_CALL(dispose,enumerator)||!complete)
        return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
    if(playing)return MARVEL_ORIGINAL_FAILSAFE_RETURNED;
    MarvelOriginalFailsafeObject packet={0},network={0},target={0};
    if(!MFS_CALL(set_delay,r,1.0f)||!marvel_original_failsafe_packet_manager(r,o,&packet)||
       !MFS_CALL(get_network,&network)||!marvel_original_failsafe_valid(network)||
       !MFS_CALL(get_host,network,&target)||!marvel_original_failsafe_nullable(target)||
       !MFS_CALL(write_packet,packet,18,((MarvelOriginalFailsafeObject){0}),false,target))
        return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
    return MARVEL_ORIGINAL_FAILSAFE_RETURNED;
}
/* #13207 actual fixed-frame callback after CleanUpCutsceneLockRequests.
 * The two source branches share queue Clear then raw check=false. */
static inline MarvelOriginalFailsafeResult marvel_original_scene_failsafe_cutscene_lock(
    const MarvelOriginalFailsafeRef *r,const MarvelOriginalFailsafeOps *o,float delta)
{
    if(!marvel_original_failsafe_owns(r,o))return MARVEL_ORIGINAL_FAILSAFE_UNAVAILABLE;
    bool host;
    if(!marvel_original_failsafe_host(r,o,&host))return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
    if(host){
        for(;;){
            int32_t count;MarvelOriginalFailsafeObject user={0},packet={0};
            if(!MFS_CALL(queue_count,r->requests,&count)||count<0)return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
            if(count==0)break;
            if(!MFS_CALL(queue_dequeue,r->requests,&user)||!marvel_original_failsafe_nullable(user)||
               !marvel_original_failsafe_packet_manager(r,o,&packet)||
               !MFS_CALL(write_packet,packet,18,r->disabling,false,user))return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
        }
    }else{
        float delay;
        if(!MFS_CALL(get_delay,r,&delay))return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
        if(delay>0.0f){
            if(!MFS_CALL(get_delay,r,&delay)||!MFS_CALL(set_delay,r,delay-delta))
                return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
        }else{
            bool check;
            if(!MFS_CALL(get_check,r,&check))return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
            if(check&&marvel_original_scene_cutscene_lock_sanity_check(r,o)!=MARVEL_ORIGINAL_FAILSAFE_RETURNED)
                return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
        }
    }
    if(!MFS_CALL(queue_clear,r->requests)||!MFS_CALL(set_check,r,false))return MARVEL_ORIGINAL_FAILSAFE_INCOMPLETE;
    return MARVEL_ORIGINAL_FAILSAFE_RETURNED;
}
#undef MFS_CALL
#endif

#include "marvel_stage01_live_spawner.h"
#include <string.h>
#include <math.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelStage01LiveSpawner,obj)==0,"native scene object");
enum { IDLE,SPAWNING,POST_SPAWNING,DONE };
static bool fail(MarvelStage01LiveSpawner *s)
{ if(s){s->failed=true;if(s->ops&&s->ops->fault)s->ops->fault(s->ops->ctx,s);}return false; }
static bool live(const MarvelStage01LiveSpawner *s)
{
    return s&&!s->failed&&s->admitted&&s->room&&s->room->scene&&s->ops&&
        s->obj.index>=0&&s->obj.index<s->room->scene->objectCount&&
        s->room->scene->objects[s->obj.index]==&s->obj&&s->obj.kind==OBJ_MARVEL_ENEMY_SPAWNER&&
        s->ops->owns_actual(s->ops->ctx,s);
}
bool marvel_stage01_live_spawner_matches(const MarvelStage01LiveSpawner *s,const SceneObject *o)
{ return live(s)&&o==&s->obj&&s->base.bound&&s->base.object==o&&s->base.animator==&s->animator; }
static bool actual_owner_receipt(const MarvelStage01LiveSpawner*s,const MarvelStage01LiveCharacter*enemy,const MarvelStage01ActorReceipt*r)
{
    SceneObject*b=NULL;
    if(!s||!enemy||!r||!r->actor_id||!r->admitted_row||
       !marvel_scene_identity_resolve(&s->room->identities,r->actor_id,&b)||b!=&enemy->native.common.obj||
       r->admitted_row!=enemy->native_row)return false;
    if(s->room->phase==MARVEL_STAGE01_ROOM_CLASS_PROOF)return enemy->join->emitted_index<s->room->plan->join_count&&
       enemy->join==s->room->plan->joins+enemy->join->emitted_index&&enemy->source==s->room->plan->catalog->objects+enemy->join->source_ordinal;
    return marvel_stage01_room_verify_actor_join(s->room,s->room->scene,enemy->join->emitted_index,r->admitted_row,b);
}
static bool owned_enemy(const MarvelStage01LiveSpawner *s)
{
    return s->enemy&&s->enemy_data&&s->enemy_id&&s->enemy_data->actor_id==s->enemy_id&&
        s->enemy->room==s->room&&s->enemy_data==s->room->storage.receipts+s->enemy->join->emitted_index&&
        marvel_stage01_live_character_matches(s->enemy,&s->enemy->native.common.obj)&&
        actual_owner_receipt(s,s->enemy,s->enemy_data);
}
static bool clip_name(const AnimSet *set,MarvelCookedBytes source,int *out)
{
    if(!source.size){*out=-1;return true;}
    if(!set||!set->hdr||!set->anims||!set->strings)return false;
    for(size_t i=0;i<set->hdr->animCount;++i){
        const char *name=animString(set,set->anims[i].name);
        if(name&&strlen(name)==source.size&&!memcmp(name,source.data,source.size)){*out=(int)i;return true;}
    }
    *out=-1;return true; /* source IsValid observes a genuine missing bound ID */
}
static bool play(MarvelStage01LiveSpawner *s,int i)
{
    if(s->clip[i]<0)return true; /* original AnimationID.IsValid=false */
    const char *name=animString(s->animator.set,s->animator.set->anims[s->clip[i]].name);
    return name&&marvel_stage01_native_animated_play(&s->base,name,false,1.0f);
}
bool marvel_stage01_live_spawner_do_spawn(MarvelStage01LiveSpawner *s,const char *anchor)
{
    if(!live(s)||!s->initialized||!owned_enemy(s))return fail(s);
    if(s->spawned)return true;
    if(!s->ops->owner_active(s->ops->ctx,s->enemy,true)||
       ((anchor&&*anchor)&&!s->ops->owner_anchor_teleport(s->ops->ctx,s->enemy,anchor)))return fail(s);
    s->enemy->native.common.obj.keepFromPoolRemoval=false;
    if(s->source.manage_enemy&&!s->ops->owner_resume(s->ops->ctx,s->enemy))return fail(s);
    s->spawned=true;return true;
}
static bool state(MarvelStage01LiveSpawner *s,int v)
{
    s->state=v;
    switch(v){
    case IDLE:
        if(!play(s,0))return fail(s);
        if(s->clip[0]>=0)animatorSetFrame(&s->animator,s->source.idle_start);
        return true;
    case SPAWNING:
        if(!owned_enemy(s)||!s->ops->owner_active(s->ops->ctx,s->enemy,false))return fail(s);
        s->spawned=false;
        if(!play(s,1))return fail(s);
        s->animator.paused=false;
        s->timer=s->source.spawn_duration>0?s->source.spawn_duration:0;
        return true;
    case POST_SPAWNING:
        if(!marvel_stage01_live_spawner_do_spawn(s,NULL)||!play(s,2))return fail(s);
        if(s->clip[3]>=0)animatorSetAnim(&s->overlay_animator,s->clip[3]);
        if(!s->ops->shake(s->ops->ctx,s,s->source.shake[0],s->source.shake[1],s->source.shake_duration))return fail(s);
        s->timer=0;
        if(s->source.freeze>0){
            if(!s->ops->start_freeze(s->ops->ctx,s->enemy,s->source.freeze))return fail(s);
            s->timer=s->source.freeze;s->animator.paused=true;s->overlay_animator.paused=true;
        }
        return true;
    case DONE:return marvel_stage01_native_animated_set_active(&s->base,false)||fail(s);
    default:return fail(s);
    }
}
static void reset(SceneObject *o,Scene *scene)
{
    MarvelStage01LiveSpawner *s=(MarvelStage01LiveSpawner *)o;
    if(!live(s)||s->room->scene!=scene||!s->initialized||
       !marvel_stage01_native_animated_reset(&s->base)){fail(s);return;}
    if(s->source.pause_before_spawn)animatorStop(&s->animator);
    s->timer=0;s->spawned=false;
    animatorReset(&s->overlay_animator);animatorStop(&s->overlay_animator);
    if((s->enemy&&(!owned_enemy(s)||!s->ops->set_overlay_owner_palette(s->ops->ctx,s,s->enemy)))||!state(s,IDLE)){
        fail(s);return;
    }
    s->reset_done=true;
}
static void tick(SceneObject *o,Scene *scene,float dt)
{
    MarvelStage01LiveSpawner *s=(MarvelStage01LiveSpawner *)o;
    if(!live(s)||s->room->scene!=scene||!s->reset_done||!isfinite(dt)||dt<0||
       !marvel_stage01_native_animated_tick(&s->base,dt)){fail(s);return;}
    animatorTick(&s->overlay_animator,dt);
    if(animatorMarvelMessageFault(&s->overlay_animator)){fail(s);return;}
    if(s->state==SPAWNING){
        bool authority=false;
        if(!s->ops->authority(s->ops->ctx,s,&authority)){fail(s);return;}
        if(!authority)return;
        if(s->source.spawn_duration>0){s->timer-=dt;if(s->timer<=0)state(s,POST_SPAWNING);}
        else if(s->animator.finished)state(s,POST_SPAWNING);
    }else if(s->state==POST_SPAWNING){
        if(s->timer>0){
            s->timer-=dt;
            if(s->timer<=0){
                bool authority=false;
                if(!s->ops->authority(s->ops->ctx,s,&authority)||!s->ops->sync(s->ops->ctx,s,authority)){fail(s);return;}
                s->animator.paused=s->overlay_animator.paused=false;
            }
        }else if(s->source.deactivate)state(s,DONE);
    }
}
static void post(SceneObject *o,Scene *scene,float dt)
{
    (void)dt;MarvelStage01LiveSpawner *s=(MarvelStage01LiveSpawner *)o;
    if(!live(s)||s->room->scene!=scene||!s->reset_done||!marvel_stage01_native_animated_post_tick(&s->base))fail(s);
}
static void message(SceneObject *o,Scene *scene,SceneObject *sender,int type,const void *param)
{
    MarvelStage01LiveSpawner *s=(MarvelStage01LiveSpawner *)o;
    if(!live(s)||s->room->scene!=scene||!s->initialized||!s->ops->message(s->ops->ctx,s,sender,type,param))fail(s);
}
static const ObjectVT vt={.reset=reset,.tick=tick,.postTick=post,.message=message};
bool marvel_stage01_live_spawner_construct(MarvelStage01LiveSpawner *s,MarvelStage01RoomOwner *room,
    const MarvelStage01ActorJoin *j,const LvlObject *row,const MarvelStage01LiveSpawnerOps *ops,SceneObject **out)
{
    if(!s||s->admitted||s->failed||!room||!room->scene||room->scene->started||!j||!row||!out||
       j->native_kind!=OBJ_MARVEL_ENEMY_SPAWNER||row->kind!=LVL_OBJ_OTHER||row->data!=-1||
       !ops||!ops->ctx||!ops->prepare_actual||!ops->owns_actual||!ops->add_states||!ops->fsm_init||
       !ops->overlay_init||!ops->set_overlay_owner_palette||!ops->owner_position||!ops->owner_active||
       !ops->owner_anchor_teleport||!ops->owner_stop||!ops->owner_resume||!ops->authority||!ops->shake||
       !ops->start_freeze||!ops->sync||!ops->message||!ops->fault)return false;
    if(!marvel_stage01_enemy_spawner_source(room->plan->catalog,j->source_ordinal,&s->source)||
       memcmp(j->source_guid.identity,s->source.guid.identity,16))return false;
    s->room=room;s->join=j;s->native_row=row;s->ops=ops;
    s->obj=(SceneObject){.vt=&vt,.kind=OBJ_MARVEL_ENEMY_SPAWNER,.name=row->name,.startActive=row->startActive,
        .active=row->startActive,.pos={row->pos[0],row->pos[1],row->pos[2]},.initialPos={row->pos[0],row->pos[1],row->pos[2]}};
    if(!ops->prepare_actual(ops->ctx,s)||!s->animated_ops||!s->overlay_messages||
       memcmp(s->animated.prefix.id.identity,s->source.guid.identity,16)||
       s->animated.animator_key.size!=s->source.animator.size||
       memcmp(s->animated.animator_key.data,s->source.animator.data,s->source.animator.size)||
       s->obj.vt!=&vt||s->obj.initialized||s->obj.kind!=OBJ_MARVEL_ENEMY_SPAWNER)return fail(s);
    Scene *scene=room->scene;
    if(scene->objectCount>=SCENE_MAX_OBJECTS||scene->levelCount>=SCENE_MAX_OBJECTS)return fail(s);
    int n=scene->objectCount,l=scene->levelCount;sceneAdd(scene,&s->obj);
    s->admitted=scene->objectCount==n+1&&scene->levelCount==l+1&&scene->objects[n]==&s->obj&&scene->level[l]==&s->obj;
    if(!s->admitted||!marvel_stage01_native_animated_bind(&s->base,&s->obj,&s->animator,&s->animated,s->animated_ops)||
       !live(s))return fail(s);
    *out=&s->obj;return true;
}
bool marvel_stage01_live_spawner_init(MarvelStage01LiveSpawner *s)
{
    if(!live(s)||s->initialized||s->obj.initialized||!s->ops->add_states(s->ops->ctx,s)||
       !marvel_stage01_native_animated_init(&s->base)||!s->ops->overlay_init(s->ops->ctx,s))return fail(s);
    animatorInit(&s->overlay_animator,s->animated.anim_data);
    /* Source SetAnimationData marks frame change before Animator.Init
     * restores AudioMessageEnabled; no event dispatch on assignment. */
    s->overlay_animator.justChangedFrame=true;
    if(s->animated.anim_data->marvelClipMeta&&!animatorBindMarvelMessages(&s->overlay_animator,s->overlay_messages))return fail(s);
    MarvelCookedBytes names[]={s->source.idle,s->source.spawn,s->source.post_spawn,s->source.overlay};
    for(int i=0;i<4;++i)if(!clip_name(s->animated.anim_data,names[i],s->clip+i))return fail(s);
    if(s->clip[0]>=0&&s->source.idle_start>=s->animated.anim_data->anims[s->clip[0]].frameCount)return fail(s);
    if(!s->ops->fsm_init(s->ops->ctx,s)||!s->obj.initialized)return fail(s);
    s->initialized=true;return live(s);
}
bool marvel_stage01_live_spawner_setup(MarvelStage01LiveSpawner *s,MarvelStage01LiveCharacter *enemy)
{
    if(!live(s)||!enemy||enemy->scene!=s->room->scene||enemy->room!=s->room||!enemy->join||
       !marvel_stage01_live_character_matches(enemy,&enemy->native.common.obj)||
       !marvel_stage01_enemy_spawner_source_owner(s->room->plan->catalog,enemy->join->source_ordinal,&s->source))return fail(s);
    const MarvelStage01ActorReceipt *r=s->room->storage.receipts+enemy->join->emitted_index;
    if(!actual_owner_receipt(s,enemy,r))return fail(s);
    s->enemy=enemy;s->enemy_data=r;s->enemy_id=r->actor_id;
    Vec3 p;
    if(!s->ops->owner_position(s->ops->ctx,enemy,&p))return fail(s);
    p.x+=s->source.offset[0];p.y+=s->source.offset[1];p.z+=s->source.offset[2];
    return marvel_stage01_native_animated_set_position(&s->base,p)||fail(s);
}
bool marvel_stage01_live_spawner_initialize_spawning(MarvelStage01LiveSpawner *s)
{
    if(!live(s)||!s->initialized||!owned_enemy(s))return fail(s);
    return !s->source.manage_enemy||s->ops->owner_stop(s->ops->ctx,s->enemy)||fail(s);
}
bool marvel_stage01_live_spawner_start_spawning(MarvelStage01LiveSpawner *s)
{
    bool authority=false;
    if(!live(s)||!s->reset_done||!s->ops->authority(s->ops->ctx,s,&authority))return fail(s);
    return (!authority&&s->enemy)||state(s,SPAWNING);
}
bool marvel_stage01_live_spawner_blocking(const MarvelStage01LiveSpawner *s,bool *out)
{
    if(!live(s)||!out)return false;
    *out=s->state!=POST_SPAWNING;return true;
}

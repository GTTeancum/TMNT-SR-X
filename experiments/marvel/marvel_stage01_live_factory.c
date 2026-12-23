#include "marvel_stage01_live_factory.h"
#include <string.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelStage01LiveCharacter,native)==0,"actual native base");
_Static_assert(offsetof(Enemy,c)==0&&offsetof(Breakable,c)==0,"real physical Character first");
static Character *character(MarvelStage01LiveCharacter *a)
{ return &a->native.common; }
static bool fail(MarvelStage01LiveCharacter *a)
{
    if(a){a->failed=true;if(a->ops&&a->ops->fault)a->ops->fault(a->ops->ctx,a);}
    return false;
}
static bool live(const MarvelStage01LiveCharacter *a)
{
    return a&&!a->failed&&a->admitted&&a->scene&&a->join&&a->ops&&a->ops->owns_actual&&
        a->native.common.obj.index>=0&&a->native.common.obj.index<a->scene->objectCount&&
        a->scene->objects[a->native.common.obj.index]==&a->native.common.obj&&a->ops->owns_actual(a->ops->ctx,a);
}
bool marvel_stage01_live_character_matches(const MarvelStage01LiveCharacter *a,const SceneObject *o)
{
    return live(a)&&o==&a->native.common.obj&&o->kind==a->join->native_kind&&
        a->base.character==&a->native.common&&a->base.input==&a->input&&a->base.bound;
}
static void reset(SceneObject *o,Scene *s)
{
    MarvelStage01LiveCharacter *a=(MarvelStage01LiveCharacter *)o;
    if(!live(a)||a->scene!=s||!a->initialized||!marvel_stage01_common_actor_reset(&a->base)||
       !a->ops->after_reset(a->ops->ctx,a)){fail(a);return;}
    a->reset_done=true;a->post_reset_done=false;
}
static void post_reset(SceneObject *o,Scene *s)
{
    MarvelStage01LiveCharacter *a=(MarvelStage01LiveCharacter *)o;
    if(!live(a)||a->scene!=s||!a->reset_done||!marvel_stage01_common_actor_post_reset(&a->base)||
       !a->ops->after_post_reset(a->ops->ctx,a)){fail(a);return;}
    a->post_reset_done=true;
}
static void pre(SceneObject *o,Scene *s)
{
    MarvelStage01LiveCharacter *a=(MarvelStage01LiveCharacter *)o;
    if(!live(a)||a->scene!=s||!a->post_reset_done||!marvel_stage01_common_actor_pre_tick(&a->base)||
       !a->ops->pre_tick(a->ops->ctx,a))fail(a);
}
static void tick(SceneObject *o,Scene *s,float dt)
{
    MarvelStage01LiveCharacter *a=(MarvelStage01LiveCharacter *)o;
    if(!live(a)||a->scene!=s||!a->post_reset_done||!marvel_stage01_common_actor_tick(&a->base,dt)||
       !a->ops->tick(a->ops->ctx,a,dt))fail(a);
}
static void post(SceneObject *o,Scene *s,float dt)
{
    MarvelStage01LiveCharacter *a=(MarvelStage01LiveCharacter *)o;
    if(!live(a)||a->scene!=s||!a->post_reset_done||!marvel_stage01_common_actor_post_tick(&a->base,dt)||
       !a->ops->post_tick(a->ops->ctx,a,dt))fail(a);
}
static void message(SceneObject *o,Scene *s,SceneObject *sender,int msg,const void *param)
{
    MarvelStage01LiveCharacter *a=(MarvelStage01LiveCharacter *)o;
    if(!live(a)||a->scene!=s||!a->initialized||!a->ops->message(a->ops->ctx,a,sender,msg,param))fail(a);
}
static const ObjectVT class_vt={.reset=reset,.postReset=post_reset,.preTick=pre,.tick=tick,.postTick=post,.message=message};
bool marvel_stage01_live_character_construct(MarvelStage01LiveCharacter *a,MarvelStage01RoomOwner *room,
    const MarvelStage01ActorJoin *j,const LvlObject *row,const MarvelStage01LiveCharacterOps *ops,SceneObject **out)
{
    if(!a||a->admitted||a->failed||!room||!room->scene||room->scene->started||!j||!row||!out||
       !ops||!ops->ctx||!ops->prepare_actual||!ops->owns_actual||!ops->before_init||!ops->after_init||
       !ops->after_reset||!ops->after_post_reset||!ops->pre_tick||!ops->tick||!ops->post_tick||!ops->message||!ops->fault||
       j->source_ordinal>=room->plan->catalog->object_count||row->kind!=LVL_OBJ_OTHER||row->data!=-1||
       (j->native_kind!=OBJ_ENEMY&&j->native_kind!=OBJ_BREAKABLE))return false;
    const MarvelStage01TypedCatalog *catalog=room->plan->catalog;
    const MarvelStage01TypedActor *source=catalog->objects+j->source_ordinal;
    if(!marvel_stage01_project_catalog_wire_charclass(catalog,j->source_ordinal,&a->wire)||
       memcmp(source->common.id.identity,j->source_guid.identity,16))return false;
    if(j->native_kind==OBJ_ENEMY) {
        MarvelStage01EnemyCarrier proof;
        if(!marvel_stage01_enemy_carrier_source(catalog,j->source_ordinal,&proof))return false;
    }else{
        MarvelStage01GameplayRoleSource proof;
        if(!marvel_stage01_gameplay_role_source(catalog,j->source_ordinal,&proof)||!proof.character.accepted)return false;
    }
    a->room=room;a->scene=room->scene;a->join=j;a->source=source;a->native_row=row;a->ops=ops;a->fields=a->wire.source;
    Character *c=character(a);
    CharClass *cls=j->native_kind==OBJ_ENEMY?&a->native.enemy.cls:&a->native.breakable.cls;
    c->obj=(SceneObject){.vt=&class_vt,.kind=j->native_kind,.name=row->name,.startActive=row->startActive,
        .active=row->startActive,.pos={row->pos[0],row->pos[1],row->pos[2]},.initialPos={row->pos[0],row->pos[1],row->pos[2]}};
    c->scene=a->scene;c->cls=cls;c->className=row->type;
    if(!ops->prepare_actual(ops->ctx,a)||!a->common_ops||!c->cvt||c->obj.initialized||
       a->input.effective_class!=cls||a->input.animated!=&a->animated||a->input.fields!=&a->fields||
       !a->input.class_owner||a->animated.prefix.id.identity[0]!=source->common.id.identity[0]||
       memcmp(a->animated.prefix.id.identity,source->common.id.identity,16)||
       c->obj.vt!=&class_vt||c->obj.kind!=j->native_kind||c->cls!=cls)return fail(a);
    Scene *s=a->scene;
    if(s->objectCount>=SCENE_MAX_OBJECTS||s->levelCount>=SCENE_MAX_OBJECTS)return fail(a);
    int n=s->objectCount,l=s->levelCount;
    sceneAdd(s,&c->obj);
    a->admitted=s->objectCount==n+1&&s->levelCount==l+1&&s->objects[n]==&c->obj&&s->level[l]==&c->obj;
    if(!a->admitted||!marvel_stage01_common_actor_bind(&a->base,c,&a->input,a->common_ops)||!live(a))return fail(a);
    *out=&c->obj;return true;
}
bool marvel_stage01_live_character_init(MarvelStage01LiveCharacter *a)
{
    if(!live(a)||a->initialized||a->native.common.obj.initialized||
       !a->ops->before_init(a->ops->ctx,a)||!marvel_stage01_common_actor_init(&a->base)||
       !a->ops->after_init(a->ops->ctx,a)||!a->native.common.obj.initialized)return fail(a);
    a->initialized=true;return live(a);
}

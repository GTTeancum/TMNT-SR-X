#include "marvel_stage01_class_hero_spawn.h"
#include "marvel_native_player_pool.h"
#include <math.h>
#include <string.h>
static bool scope(const MarvelStage01ClassHeroSpawn*x)
{
    const MarvelSourceHeroRuntime*r=x&&x->pool?x->pool->runtime:NULL;
    const MarvelStage01ProductCommonOwner*p=r?r->product:NULL;
    return r&&x->registry&&r->registry==x->registry&&p&&p->room&&p->room==x->registry->room&&
        p->active==p->room->scene&&p->room->room_generation==x->room_generation&&
        marvel_stage01_product_common_class_scene_live(p)&&!r->roster.players->count&&
        !p->room->scene->started&&!p->room->scene_id;
}
static bool live(const MarvelStage01ClassHeroSpawn*x)
{
    const MarvelStage01DetachedBody*b=x->body;const MarvelStage01RoomOwner*r=x->registry->room;
    uint64_t member;
    return scope(x)&&b&&b->player.c.scene==r->scene&&
        sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,&b->player.c.obj,&member)&&member==x->incarnation;
}
static bool marker_position(MarvelStage01ClassHeroSpawn*x,const MarvelStage01NativeCutsceneNode*m,MarvelSceneIdentity id,Vec3*out)
{
    const MarvelStage01RoomOwner*r=x->registry->room;const MarvelStage01TypedCatalog*c=r->plan->catalog;
    const MarvelStage01SourceRegistryRow*row=NULL;
    if(!scope(x)||!m||!id||m->catalog!=c||m->source_ordinal>=c->object_count||
       !marvel_stage01_native_cutscene_node_member(m,r->scene,&r->identities,id)||
       !marvel_stage01_source_registry_find_body(x->registry,&m->obj,&row)||
       !row||row->member_id!=id||row->source!=c->objects+m->source_ordinal)return false;
    if(!marvel_cooked_string_equals(row->source->common.name,"Player0Spawn")||
       !isfinite(m->obj.pos.x)||!isfinite(m->obj.pos.y)||!isfinite(m->obj.pos.z))return false;
    *out=m->obj.pos;return true;
}
static void progress(MarvelStage01ClassHeroSpawn*x,unsigned stage,uint32_t marker)
{ x->stage=stage;if(x->diagnostic_progress)x->diagnostic_progress[0]=0xb100u+marker; }
static bool fail(MarvelStage01ClassHeroSpawn*x){x->failed=true;return false;}
bool marvel_stage01_class_hero_spawn(MarvelStage01ClassHeroSpawn*x,MarvelSourceHeroPoolOwner*pool,
    MarvelStage01SourceRegistry*registry,uint64_t id,const MarvelStage01NativeCutsceneNode*marker,MarvelSceneIdentity marker_id)
{
    if(!x||x->started||!pool||!registry||!registry->room||!id)return false;
    x->started=true;x->pool=pool;x->registry=registry;x->room_generation=registry->room->room_generation;
    MarvelSourceHeroRuntime*r=pool->runtime;Vec3 pos;
    if(!scope(x)||!r->damage_counter||!r->hooks->detect_local_cutscene_lock||!r->hooks->add_camera_target||
       !r->hooks->scene_visible_rect||!marker_position(x,marker,marker_id,&pos))return fail(x);
    progress(x,1,1);if(!marvel_source_hero_pool_enter(pool))return fail(x);
    bool ok=false;MarvelStage01PlacementPool p={0};Player*player=NULL;MarvelStage01DetachedBody*b=NULL;Scene*s=registry->room->scene;
    if(!marvel_stage01_native_pool_view(&pool->registry,id,&p)||!p.native_pool||
       !marvel_native_player_pool_candidate(p.native_pool,marvel_stage01_native_pool_disposed_time,&pool->registry,&player)||
       !player||!marvel_stage01_native_pool_owns_body(&pool->registry,&p,player)||
       !marvel_stage01_native_materialized_body(r->bodies,player,&b)||!b||b->phase!=MARVEL_NATIVE_BODY_READY||
       player->c.scene||player->c.obj.index!=-1||!player->c.obj.disposed||!player->c.obj.initialized||
       !player->c.obj.pooled||b->player_info||b->fixed_hero||b->alternate_hero||b->character_info||b->fixed_health.installed)goto done;
    x->body=b;progress(x,2,2);if(x->diagnostic_progress)x->diagnostic_progress[1]=(uint32_t)b->allocation_generation;SceneObject*o=&player->c.obj;
    /* Original SpawnObject does set_Scene before insertion, inside Add,
     * then after clearing Disposed and conditional Init. */
    if(!marvel_stage01_native_body_attach_scene(r->bodies,player,s))goto done;
    progress(x,2,3);if(!sceneAddPooledPlayerBody(s,o))goto done;
    progress(x,2,4);if(!sceneNativeMembershipRead(s->nativeMembership,s,o,&x->incarnation)||!live(x))goto done;
    progress(x,3,5);
    if(!marvel_stage01_native_body_attach_scene(r->bodies,player,s)||!live(x))goto done;
    progress(x,3,6);if(!marvel_stage01_native_body_base_scene(r->bodies,player,false))goto done;
    progress(x,3,7);if(!marvel_stage01_native_body_set_disposed(r->bodies,player,false)||o->disposed||!live(x))goto done;
    o->initialPos=pos;o->startActive=true;
    progress(x,3,8);if(!marvel_stage01_native_body_clear_creator(r->bodies,player)||!o->initialized)goto done;
    progress(x,3,9);if(!marvel_stage01_native_body_attach_scene(r->bodies,player,s)||!live(x))goto done;
    progress(x,4,10);if(!marvel_stage01_native_body_reset(r->bodies,player)||!live(x))goto done;
    progress(x,5,11);if(!marvel_stage01_native_body_post_reset(r->bodies,player)||!live(x))goto done;
    progress(x,6,12);if(!marvel_stage01_native_body_load(r->bodies,player)||!live(x))goto done;
    progress(x,6,13);if(!marvel_stage01_native_body_just_spawned(r->bodies,player)||!live(x))goto done;
    progress(x,7,14);const MarvelStage01SourceRegistryRow*row=NULL;
    if(!marvel_stage01_source_registry_find_body(registry,o,&row)||!row||!row->member_id||
       !marvel_scene_identity_bind(&registry->room->identities,o,&x->member)||x->member!=row->member_id||
       o->disposed||!o->initialized||!o->active||player->c.bodyEnabled||player->c.state!=MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO||
       b->player_info||b->fixed_hero||b->alternate_hero||b->character_info||b->fixed_health.installed||player->marvelPlacementIdentity||
       o->pos.x!=pos.x||o->pos.y!=pos.y||!isfinite(o->pos.z)||s->playerCount||registry->room->participants.count)goto done;
    ok=true;progress(x,8,15);
done:
    if(!marvel_source_hero_pool_leave(pool))ok=false;
    if(!ok)return fail(x); /* partial actual admission never retried */
    x->complete=true;return true;
}

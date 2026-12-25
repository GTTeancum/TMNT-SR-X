#include "marvel_stage01_product_spawn_position.h"
#include "marvel_stage01_native_scene_roles.h"
#include <math.h>
#include <string.h>
typedef struct Query {
    const MarvelStage01ProductSpawnPositionOwner*owner;
    const MarvelSourcePlayer*requested;
    bool at_spawn_point;
    SceneObject*markers[4];size_t marker_count;
    MarvelSceneBinding values[MARVEL_SCENE_SEATS*MARVEL_SCENE_HEROES_PER_SEAT];size_t value_count;
    uint64_t generation;
    bool markers_ready,values_ready;
} Query;
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static MarvelOriginalSpawnPosition pos(Vec3 p){return(MarvelOriginalSpawnPosition){p.x,p.y,p.z};}
static bool active(const Query*q)
{
    const MarvelStage01ProductSpawnPositionOwner*o=q?q->owner:NULL;
    MarvelStage01RoomOwner*r=o?o->room:NULL;MarvelCommonContext c;
    return o&&q->requested&&o->players&&!o->players->failed&&!o->players->class_empty_only&&
       q->requested->live&&q->requested->local&&q->requested->started&&q->requested->player_id< MARVEL_SOURCE_MAX_PLAYERS&&
       marvel_source_player(o->players,q->requested->id)==q->requested&&
       o->bodies&&!o->bodies->failed&&r&&!r->failed&&r->selection_observed&&r->selection.original_story_handoff&&
       r->resources_prepared&&r->scene&&r->scene_id&&r->phase>=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&r->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&
       o->registry&&o->registry->room==r&&!o->registry->class_proof&&o->registry->generation==q->generation&&
       marvel_stage01_source_registry_active_scene(o->registry,r->scene)&&
       o->common&&!o->common->failed&&!o->common->class_only&&!o->common->pre_context&&o->common->room==r&&
       marvel_stage01_product_common_read_context(o->common,&c)&&!c.editor&&!c.network_connected&&c.active_scene==r->scene&&c.room_generation==r->room_generation&&
       o->source&&o->source->owns_reached_get_spawn_position(o->source->ctx,r,q->requested,q->at_spawn_point);
}
static bool forced(void*u,uint8_t*id,MarvelOriginalSpawnPosition*out)
{
    const Query*q=u;Vec3 v;const MarvelStage01ProductSpawnPositionOwner*o=q->owner;
    if(!active(q)||!o->source->read_original_scene_id(o->source->ctx,o->room,id)||
       !o->source->read_original_forced_spawn_position(o->source->ctx,o->room,&v)||!finite3(v))return false;
    *out=pos(v);return active(q);
}
static bool camera(void*u,MarvelOriginalSpawnCamera*out)
{
    const Query*q=u;const MarvelStage01ProductSpawnPositionOwner*o=q->owner;MarvelStage01RoomOwner*r=o->room;
    const Scene*s=r->scene;const CameraObject*a=r->camera;const MarvelStage01SourceRegistryRow*rr=NULL;
    if(!active(q)||!r->camera_id||!s->camera||!a||!a->obj.initialized||a->obj.disposed||!finite3(a->obj.pos)||
       !marvel_stage01_source_registry_find_body(o->registry,&a->obj,&rr)||!rr||rr->member_id!=r->camera_id||
       !rr->source||rr->source->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||
       a->obj.pos.x!=s->camera->x||a->obj.pos.y!=s->camera->y)return false;
    MarvelOriginalSpawnCamera v={.x=a->obj.pos.x,.y=a->obj.pos.y};
    if(!o->source->read_actual_current_camera_geometry(o->source->ctx,r,a,&v.width,&v.height,&v.zoom))return false;
    *out=v;return active(q);
}
static bool marker_member(const Query*q,const SceneObject*b,const MarvelStage01NativeSceneRole**out)
{
    const MarvelStage01ProductSpawnPositionOwner*o=q->owner;const MarvelStage01SourceRegistryRow*rr=NULL;
    if(!b||b->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT||!marvel_stage01_source_registry_find_body(o->registry,b,&rr)||
       !rr||rr->texture||rr->external||rr->pooled||rr->pending||!rr->member_id||!rr->source||
       rr->source->type!=MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT||!b->initialized||b->disposed||!finite3(b->pos))return false;
    const MarvelStage01NativeSceneRole*a=(const MarvelStage01NativeSceneRole*)b;
    if(!a->admitted||a->failed||!a->original_init_done||a->role!=MARVEL_STAGE01_ROLE_SPAWN||
       a->scene!=o->room->scene||a->player_index<0||a->player_index>=MARVEL_SOURCE_MAX_PLAYERS||
       !marvel_stage01_native_scene_role_member(a,o->room->scene,&o->room->identities,rr->member_id))return false;
    *out=a;return true;
}
static bool spawn_count(void*u,size_t*out)
{
    Query*q=u;const MarvelStage01ProductSpawnPositionOwner*o=q->owner;const Scene*s=o->room->scene;
    if(!active(q)||q->markers_ready||q->marker_count||!o->source->owns_original_spawn_list(o->source->ctx,o->room,s)||
       s->objectCount<0||s->objectCount>SCENE_MAX_OBJECTS)return false;
    bool indices[4]={0};
    for(int i=0;i<s->objectCount;i++){
        SceneObject*b=s->objects[i];if(!b)return false;
        if(b->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)continue;
        const MarvelStage01NativeSceneRole*a=NULL;
        if(q->marker_count>=4||!marker_member(q,b,&a)||indices[a->player_index]||b->index!=i)return false;
        q->markers[q->marker_count++]=b;indices[a->player_index]=true;
    }
    /* Actual Stage01 complete source inventory is four authored
       PlayerSpawnPoints; source markers are not dynamic prefab substitutes. */
    if(q->marker_count!=4||!active(q))return false;
    q->markers_ready=true;*out=q->marker_count;return true;
}
static bool spawn_point(void*u,size_t i,int32_t*index,MarvelOriginalSpawnPosition*out)
{
    Query*q=u;const MarvelStage01NativeSceneRole*a=NULL;
    if(!active(q)||!q->markers_ready||i>=q->marker_count||!marker_member(q,q->markers[i],&a))return false;
    *index=a->player_index;*out=pos(a->obj.pos);return true;
}
static bool player_count(void*u,size_t*out)
{
    Query*q=u;const MarvelStage01ProductSpawnPositionOwner*o=q->owner;
    const MarvelSceneParticipants*m=&o->room->participants;
    if(!active(q)||q->values_ready||q->value_count||m->count>MARVEL_SCENE_SEATS||
       !o->source->owns_original_scene_player_dictionary(o->source->ctx,o->room,m))return false;
    bool seen[MARVEL_SCENE_SEATS]={0};
    for(size_t i=0;i<m->count;i++){
        MarvelSceneIdentity id=0;size_t at=0;
        if(m->count==1)id=m->seats[0].participant;
        else if(!o->source->read_original_scene_player_key||!o->source->read_original_scene_player_key(o->source->ctx,o->room,i,&id))return false;
        while(at<m->count&&m->seats[at].participant!=id)++at;
        if(!id||at==m->count||seen[at])return false;seen[at]=true;
        const MarvelSceneSeat*t=m->seats+at;
        if(!t->count||t->count>MARVEL_SCENE_HEROES_PER_SEAT)return false;
        for(unsigned j=0;j<t->count;j++){
            if(!t->actor[j]||q->value_count>=sizeof q->values/sizeof q->values[0])return false;
            for(size_t k=0;k<q->value_count;k++)if(q->values[k].actor==t->actor[j])return false;
            q->values[q->value_count++]=(MarvelSceneBinding){id,t->actor[j],j};
        }
    }
    q->values_ready=true;*out=q->value_count;return active(q);
}
static bool player_body(void*u,size_t i,bool*on,bool*active_object,MarvelOriginalSpawnPosition*out)
{
    Query*q=u;const MarvelStage01ProductSpawnPositionOwner*o=q->owner;const MarvelStage01SourceRegistryRow*rr=NULL;
    if(!active(q)||!q->values_ready||i>=q->value_count)return false;
    const MarvelSceneBinding*t=q->values+i;SceneObject*b=NULL;MarvelStage01DetachedBody*d=NULL;
    if(!marvel_scene_identity_resolve(&o->room->identities,t->actor,&b)||!b||b->kind!=OBJ_PLAYER||
       !marvel_stage01_source_registry_find_body(o->registry,b,&rr)||!rr||rr->member_id!=t->actor||!rr->external||rr->pooled||rr->pending||!b->pooled||
       !marvel_stage01_native_materialized_body(o->bodies,(Player*)b,&d)||!d||&d->player.c.obj!=b||d->player.c.scene!=o->room->scene||
       d->player.marvelPlacementIdentity!=t->actor||d->player.marvelPlayerIndex!=t->hero_index)return false;
    *on=b->active;*active_object=false;
    if(!*on)return true; /* original Active short-circuit */
    if(d->player.c.state==0||!d->player_info)return true; /* source IsActiveHero */
    const MarvelSourcePlayer*p=marvel_source_player(o->players,d->player_info);
    if(!p||p->id!=t->participant||p->current_hero>=p->hero_limit)return false;
    if(p->current_hero!=t->hero_index)return true;
    int32_t hp=0,max=0;if(!marvel_stage01_first_live_health_read(d,&hp,&max))return false;
    if(hp<=0)return true; /* original Player.IsActivePlayerObject */
    if(!finite3(b->pos))return false;*active_object=true;*out=pos(b->pos);return true;
}
static const MarvelTstgFloorView*source_floor(const Query*q)
{
    if(!active(q))return NULL;
    MarvelStage01RoomOwner*r=q->owner->room;const MarvelTstgFloorView*v=&r->prepared.floor;
    const MarvelStage01NativeContent*c=r->plan?r->plan->original:NULL;const CollisionMap*m=v->map;
    if(!c||!c->has_collision||!c->playfield.is_3d||!m||r->prepared.native_scene!=r->scene||
       r->prepared.native_stage!=r->stage||m!=r->scene->map||m->width!=c->collision.width||
       m->height!=c->collision.height||m->tileSize!=c->collision.tile_scale||
       m->width<=0||m->height<=0||m->tileSize<=0)return NULL;
    return v;
}
static bool playfield(void*u,bool*is3d,int32_t*scale)
{
    const Query*q=u;const MarvelTstgFloorView*v=source_floor(q);
    if(!v)return false;*is3d=q->owner->room->plan->original->playfield.is_3d;*scale=v->map->tileSize;return true;
}
static bool flag(void*u,float x,float y,uint32_t*out)
{
    const MarvelTstgFloorView*v=source_floor(u);
    if(!v||!isfinite(x)||!isfinite(y)||(double)x<INT32_MIN||(double)x>INT32_MAX||(double)y<INT32_MIN||(double)y>INT32_MAX)return false;
    const CollisionMap*m=v->map;
    int32_t col=(int32_t)x/m->tileSize,row=(int32_t)y/m->tileSize;
    if(col<0)col=0;else if(col>=m->width)col=m->width-1;
    if(row<0)row=0;else if(row>=m->height)row=m->height-1;
    /* Original GetPlayfieldFlagAtPos #16553 is raw clamped integer
       grid sample; unlike GetHeightAtPos it never applies diagonal. */
    return marvel_tstg_floor_flags(v,(size_t)row*(size_t)m->width+(size_t)col,out);
}
static bool height(void*u,float x,float y,int16_t*out)
{
    const MarvelTstgFloorView*v=source_floor(u);MarvelTstgFloorSample sample;
    if(!v||!marvel_tstg_world_floor(v,x,y,&sample))return false;*out=sample.height;return true;
}
static bool pits(void*u,bool*out){const Query*q=u;return active(q)&&q->owner->source->read_original_allow_spawning_over_pits(q->owner->source->ctx,q->owner->room,out);}
static bool drop(void*u,bool*out){const Query*q=u;return active(q)&&q->owner->source->read_original_drop_from_ceiling(q->owner->source->ctx,q->owner->room,out);}
static bool resolution(void*u,float*out){const Query*q=u;return active(q)&&q->owner->source->read_original_game_resolution_height(q->owner->source->ctx,q->owner->room,out);}
bool marvel_stage01_product_get_spawn_position(const MarvelStage01ProductSpawnPositionOwner*o,const MarvelSourcePlayer*p,bool at,MarvelOriginalSpawnPositionReceipt*out)
{
    if(!o||!o->bodies||!o->registry||!o->source||!out||!o->source->owns_reached_get_spawn_position||
       !o->source->read_original_scene_id||!o->source->read_original_forced_spawn_position||
       !o->source->read_actual_current_camera_geometry||!o->source->read_original_allow_spawning_over_pits||
       !o->source->read_original_drop_from_ceiling||!o->source->read_original_game_resolution_height||
       !o->source->owns_original_spawn_list||!o->source->owns_original_scene_player_dictionary)return false;
    Query q={.owner=o,.requested=p,.at_spawn_point=at,.generation=o->registry->generation};MarvelOriginalSpawnPositionReceipt result;
    const MarvelOriginalSpawnPosOps ops={&q,forced,camera,spawn_count,spawn_point,player_count,player_body,playfield,flag,height,pits,drop,resolution};
    if(!active(&q)||!marvel_original_scene_get_spawn_position(&ops,(int32_t)p->player_id,at,&result)||!active(&q))return false;
    *out=result;return true;
}

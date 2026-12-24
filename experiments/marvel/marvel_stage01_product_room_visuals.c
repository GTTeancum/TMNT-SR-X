#include "marvel_stage01_product_room_visuals.h"
#include <limits.h>
#include <math.h>
static bool live(const MarvelStage01ProductRoomVisuals*o,const MarvelStage01RoomOwner*r)
{return o&&o->prepared&&!o->failed&&r==o->room&&!r->failed&&r->phase>=MARVEL_STAGE01_ROOM_STAGED&&
    r->phase<=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&o->registry->room==r&&!o->registry->class_proof&&
    o->common->room==r&&!o->common->class_only&&o->draw->room==r&&o->draw->source_registry==o->registry&&o->draw->source_common==o->common;}
static bool shell(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const SceneObject*b)
{MarvelStage01ProductRoomVisuals*o=u;return live(o,r)&&marvel_level01_owns_live_basic_shell(o->draw,r,j,b);}
static bool basic(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,SceneObject*b,MarvelLevel01BasicSourceVisit v)
{MarvelStage01ProductRoomVisuals*o=u;return live(o,r)&&j&&b&&marvel_level01_live_basic_visit(o->draw,r,b,v);}
static bool init(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,SceneObject*b){return basic(u,r,j,b,MARVEL_BASIC_SOURCE_INIT);}
static bool reset(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,SceneObject*b){return basic(u,r,j,b,MARVEL_BASIC_SOURCE_RESET);}
static bool post(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,SceneObject*b){return basic(u,r,j,b,MARVEL_BASIC_SOURCE_POSTRESET);}
static bool verify(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const SceneObject*b,MarvelStage01SourceActorVisit v)
{MarvelStage01ProductRoomVisuals*o=u;return live(o,r)&&j&&b&&v<=MARVEL_SOURCE_ACTOR_VISIBILITY&&
    marvel_level01_live_basic_verify_visit(o->draw,r,b,(MarvelLevel01BasicSourceVisit)(v+1));}
static bool texture(void*u,MarvelStage01RoomOwner*r,size_t i,const MarvelStage01TypedActor*a,MarvelStage01SourceActorVisit v)
{
    MarvelStage01ProductRoomVisuals*o=u;MarvelLevel01BasicSourceVisit w=(MarvelLevel01BasicSourceVisit)(v+1);
    return live(o,r)&&i<417&&a==r->plan->catalog->objects+i&&a->is_texture&&v<=MARVEL_SOURCE_ACTOR_VISIBILITY&&
       marvel_level01_product_texture_visit(o->textures,r,i,w)&&marvel_level01_product_texture_verify(o->textures,r,i,w);
}
static bool default_visibility(MarvelStage01ProductRoomVisuals*o,SceneObject*b)
{
    bool visible;if(!marvel_stage01_product_camera_runtime_visible(o->camera,o->room->scene,(Rect){0,0,0,0},&visible))return false;
    b->visibleOnScreen=visible;b->animAudible=visible;return true;
}
static bool animated(MarvelStage01ProductRoomVisuals*o,const MarvelStage01NativeAnimatedBase*a)
{
    if(!a||!a->initialized||!marvel_stage01_native_animated_is_live(a)||!a->input||!a->animator||
       !a->animator->set||a->animator->audible!=&a->object->animAudible)return false;
    Vec3 p=a->animator_position,q=a->object->pos,d=a->animation_offset;Rect z;bool visible,audible;
    if(p.x!=q.x+d.x||p.y!=q.y+d.y||p.z!=q.z+d.z||
       !marvel_original_visibility_frame_rect(a->animator,p,a->object->flipped,false,1.f,0.f,&z)||
       !marvel_stage01_product_camera_runtime_visible(o->camera,o->room->scene,z,&visible))return false;
    const int32_t*v=a->input->audibility_zone;
    if(v[0]||v[1]||v[2]||v[3]){
        if(!isfinite(q.x)||!isfinite(q.y)||fabsf(q.x)>536870912.f||fabsf(q.y)>536870912.f)return false;
        int64_t x=(int64_t)v[0]+(int)q.x,y=(int64_t)v[1]+(int)q.y;
        if(x<INT_MIN||x>INT_MAX||y<INT_MIN||y>INT_MAX||
           !marvel_stage01_product_camera_runtime_visible(o->camera,o->room->scene,(Rect){(int)x,(int)y,v[2],v[3]},&audible))return false;
    }else audible=visible;
    a->object->visibleOnScreen=visible;a->object->animAudible=audible;return true;
}
static bool visibility(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,SceneObject*b)
{
    MarvelStage01ProductRoomVisuals*o=u;const MarvelStage01SourceRegistryRow*v=NULL;
    if(!live(o,r)||!j||j->emitted_index>=412||!b||!b->active||!b->initialized||b->disposed||o->updated[j->emitted_index]||
       !marvel_stage01_source_registry_find_body(o->registry,b,&v)||!v||!v->source||v->external||v->pooled||v->pending||
       v->source!=r->plan->catalog->objects+j->source_ordinal)return false;
    const MarvelCookedStageType t=v->source->type;
    bool ok=false;
    if(b->kind==OBJ_BASICANIM)ok=basic(o,r,j,b,MARVEL_BASIC_SOURCE_VISIBILITY);
    else if(b->kind==OBJ_ENEMY||b->kind==OBJ_BREAKABLE){
        MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&o->common->common,(Character*)b);
        ok=a&&!a->hero&&a->eager&&a->eager->source==v->source&&marvel_stage01_common_runtime_visibility(&o->common->common,(Character*)b,
            o->camera,marvel_stage01_product_camera_runtime_visible);
    }else if(b->kind==OBJ_PICKUP){
        const MarvelStage01LivePickup*p=(const MarvelStage01LivePickup*)b;
        /* Exact source initial Pickup constructor unit scale, rotation
           zero, vertical flip false, verified actual source class. */
        ok=(t==MARVEL_COOKED_STAGE_HEALTH_PICKUP||t==MARVEL_COOKED_STAGE_ENERGY_PICKUP||t==MARVEL_COOKED_STAGE_CUBE_PICKUP)&&
            p->reset_done&&marvel_stage01_live_pickup_matches(p,b)&&animated(o,&p->base);
    }else if(b->kind==OBJ_MARVEL_ENEMY_SPAWNER){
        const MarvelStage01LiveSpawner*p=(const MarvelStage01LiveSpawner*)b;
        ok=t==MARVEL_COOKED_STAGE_ANIMATED_SPAWNER&&p->reset_done&&marvel_stage01_live_spawner_matches(p,b)&&animated(o,&p->base);
    }else if(b->kind==OBJ_PARTICLEFX){
        for(size_t i=0;i<o->eager->factory.particle_count;++i){
            const MarvelStage01LiveParticle*p=o->eager->factory.particles+i;
            if(&p->native.native.obj!=b)continue;
            ok=t==MARVEL_COOKED_STAGE_PARTICLE_FX&&p->join==j&&marvel_particle_fx_native_is_live(&p->native)&&default_visibility(o,b);break;
        }
    }else{
        switch(t){
        case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:ok=b->kind==OBJ_MARVEL_PLAYER_SPAWN_POINT;break;
        case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:ok=b->kind==OBJ_MARVEL_ROOM_ENTRANCE;break;
        case MARVEL_COOKED_STAGE_WAYPOINTS:ok=b->kind==OBJ_MARVEL_WAYPOINT_CONTAINER;break;
        case MARVEL_COOKED_STAGE_CURVE:ok=b->kind==OBJ_MARVEL_CURVE_OBJECT;break;
        case MARVEL_COOKED_STAGE_SOUND_TRIGGER:ok=b->kind==OBJ_MARVEL_SOUND_TRIGGER;break;
        default:return false;}
        ok=ok&&default_visibility(o,b);
    }
    if(!ok||!b->active)return false;
    size_t i=j->emitted_index;o->updated[i]=true;o->visible[i]=b->visibleOnScreen;o->audible[i]=b->animAudible;return true;
}
static bool verify_visibility(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01ActorJoin*j,const SceneObject*b)
{
    MarvelStage01ProductRoomVisuals*o=u;
    if(!live(o,r)||!j||j->emitted_index>=412||!b||!b->active||!o->updated[j->emitted_index]||
       o->visible[j->emitted_index]!=b->visibleOnScreen||o->audible[j->emitted_index]!=b->animAudible)return false;
    return b->kind!=OBJ_BASICANIM||verify(o,r,j,b,MARVEL_SOURCE_ACTOR_VISIBILITY);
}
static bool classify(void*u,MarvelStage01RoomOwner*r,SceneObject*b,uint64_t life,bool*out)
{
    MarvelStage01ProductRoomVisuals*o=u;const MarvelStage01SourceRegistryRow*v=NULL;
    if(!live(o,r)||!b||!out||!b->transient)return false;
    if(marvel_stage01_source_registry_find_body(o->registry,b,&v)&&v){
        if(!v->external||v->pending||!v->member_id||!v->external_owner)return false;
        *out=true;return true;
    }
    if(!o->owns_inserted_overlay||!o->owns_inserted_overlay(o->dynamic_ctx,b,life))return false;
    *out=false;return true;
}
static bool dynamic(void*u,MarvelStage01RoomOwner*r,SceneObject*b,uint64_t life)
{
    MarvelStage01ProductRoomVisuals*o=u;bool appended=false;const MarvelParticleFXNative*p=NULL;
    if(!classify(o,r,b,life,&appended)||!appended||!b->initialized||b->disposed)return false;
    if(!b->active)return true; /* genuine inherited NeedsVisibilityCheck */
    return b->kind==OBJ_PARTICLEFX&&o->read_dynamic_particle(o->dynamic_ctx,b,&p)&&p&&
        b==&p->native.obj&&marvel_particle_fx_native_is_live(p)&&default_visibility(o,b);
}
bool marvel_stage01_product_room_visuals_prepare(MarvelStage01ProductRoomVisuals*o,MarvelStage01RoomOwner*r,MarvelStage01SourceRegistry*reg,
    MarvelStage01ProductCommonOwner*c,MarvelStage01ProductCameraRuntime*camera,MarvelStage01EagerSession*eager,
    MarvelLevel01LiveDrawBridge*draw,MarvelLevel01ProductTextureOwner*textures,void*ctx,
    bool(*particle)(void*,const SceneObject*,const MarvelParticleFXNative**),bool(*overlay)(void*,const SceneObject*,uint64_t))
{
    if(!o||o->prepared||!r||!reg||!c||!camera||!eager||!draw||!draw->prepared||!textures||!textures->prepared||
       !ctx||!particle||!overlay||r->phase!=MARVEL_STAGE01_ROOM_STAGED)return false;
    *o=(MarvelStage01ProductRoomVisuals){.room=r,.registry=reg,.common=c,.camera=camera,.eager=eager,.draw=draw,.textures=textures,
      .dynamic_ctx=ctx,.read_dynamic_particle=particle,.owns_inserted_overlay=overlay,.prepared=true};
    o->ops=(MarvelStage01ProductActorSourceOps){.ctx=o,.owns_basic_shell=shell,.init_basic=init,.reset_basic=reset,.post_reset_basic=post,
       .verify_basic=verify,.texture_visit=texture,.visibility=visibility,.verify_visibility=verify_visibility,
       .classify_dynamic_visibility=classify,.visit_dynamic_visibility=dynamic};
    return live(o,r);
}

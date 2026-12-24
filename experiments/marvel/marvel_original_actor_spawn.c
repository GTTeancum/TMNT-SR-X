#include "marvel_original_actor_spawn.h"
#include <math.h>
#include <string.h>
static bool mark(volatile uint32_t*p,uint32_t n,bool v){if(p)*p=n;return v;}
static bool scope_live(const MarvelOriginalActorSpawnSubject*s)
{
    if(!s||!s->room||!s->registry||!s->common||s->registry->room!=s->room||s->common->room!=s->room)return false;
    if(s->scope){
        const MarvelStage01ClassLocalScope*q=s->scope;
        return q->proof&&s->room==&q->proof->room&&s->registry==&q->registry&&s->common==q->common&&
            marvel_stage01_product_common_class_scene_live(s->common)&&marvel_stage01_source_registry_class_ready(s->registry);
    }
    MarvelCommonContext c;
    return !s->registry->class_proof&&!s->common->class_only&&!s->common->class_local_scene&&s->room->scene_id&&
        s->room->phase>=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&s->room->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&
        marvel_stage01_product_common_read_context(s->common,&c)&&c.active_scene==s->room->scene&&
        c.room_generation==s->room->room_generation&&c.source_generation==s->common->source_generation&&
        !c.editor&&!c.network_connected&&marvel_stage01_source_registry_active_scene(s->registry,s->room->scene);
}
static bool same_observed(const MarvelOriginalActorSpawnSubject*s,volatile uint32_t*p)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    return mark(p,2201,s&&s->room&&s->registry&&s->common&&s->creator&&s->animated&&s->source&&s->member&&s->allocation)&&
        mark(p,2202,scope_live(s))&&
        mark(p,2203,s->registry->prepared&&!s->registry->failed)&&
        mark(p,2204,marvel_stage01_source_registry_find_body(s->registry,s->creator,&r)&&r&&r->source==s->source)&&
        mark(p,2205,!r->pooled&&!r->external&&!r->pending&&r->native_row&&r->member_id==s->member)&&
        mark(p,2206,s->creator->initialized&&!s->creator->disposed)&&
        mark(p,2207,s->animated->object==s->creator&&s->animated->input)&&
        mark(p,2208,s->animated->input->allocation_generation==s->allocation)&&
        mark(p,2209,s->native_source_generation&&s->animated->input->source_generation==s->native_source_generation&&
             s->native_source_generation==s->room->room_generation)&&
        mark(p,2210,s->source_generation==s->common->source_generation)&&
        mark(p,2211,marvel_stage01_native_animated_is_live(s->animated))&&mark(p,2212,true);
}
static bool same(const MarvelOriginalActorSpawnSubject*s){return same_observed(s,NULL);}
static bool character_subject(const MarvelStage01ClassLocalScope*q,const MarvelStage01RoomOwner*room,
    const MarvelStage01SourceRegistry*registry,MarvelStage01ProductCommonOwner*common,
    const MarvelStage01CommonRuntimeActor*e,MarvelOriginalActorSpawnSubject*out,volatile uint32_t*p)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!mark(p,2101,room&&registry&&common&&e&&out&&e->eager&&!e->hero&&e->common&&e->character))return false;
    if(!mark(p,2102,!e->failed&&e->registered)||
       !mark(p,2103,e->runtime==&common->common&&e->common==&e->eager->base&&e->eager->room==room&&
        e->source_generation==room->room_generation)||
       !mark(p,2104,&e->character->obj==e->common->animated.object)||
       !mark(p,2105,marvel_stage01_live_character_matches(e->eager,&e->character->obj))||
       !mark(p,2106,marvel_stage01_source_registry_find_body(registry,&e->character->obj,&r)&&r)||
       !mark(p,2107,r->source==e->eager->source)||
       !mark(p,2108,r->source->type==MARVEL_COOKED_STAGE_BREAKABLE||r->source->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE))return false;
    MarvelOriginalActorSpawnSubject v={.scope=q,.room=room,.registry=registry,.common=common,.creator=&e->character->obj,.animated=&e->common->animated,
        .source=r->source,.member=r->member_id,.allocation=e->allocation_generation,.native_source_generation=e->source_generation,.source_generation=common->source_generation};
    if(!same_observed(&v,p))return false;*out=v;return mark(p,2213,true);
}
bool marvel_original_actor_spawn_character_subject_observed(const MarvelStage01ClassLocalScope*q,const MarvelStage01CommonRuntimeActor*e,MarvelOriginalActorSpawnSubject*out,volatile uint32_t*p)
{return q&&q->proof&&character_subject(q,&q->proof->room,&q->registry,q->common,e,out,p);}
bool marvel_original_actor_spawn_character_subject(const MarvelStage01ClassLocalScope*q,const MarvelStage01CommonRuntimeActor*e,MarvelOriginalActorSpawnSubject*out)
{return marvel_original_actor_spawn_character_subject_observed(q,e,out,NULL);}
bool marvel_original_actor_spawn_character_subject_product(MarvelStage01RoomOwner*room,MarvelStage01SourceRegistry*registry,MarvelStage01ProductCommonOwner*common,const MarvelStage01CommonRuntimeActor*e,MarvelOriginalActorSpawnSubject*out)
{return character_subject(NULL,room,registry,common,e,out,NULL);}
static bool pickup_subject(const MarvelStage01ClassLocalScope*q,const MarvelStage01RoomOwner*room,const MarvelStage01SourceRegistry*registry,
    MarvelStage01ProductCommonOwner*common,const MarvelStage01LivePickup*p,uint64_t allocation,MarvelOriginalActorSpawnSubject*out)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!room||!room->plan||!registry||!common||!p||!out||!allocation||p->room!=room||
       p->source.type!=MARVEL_COOKED_STAGE_CUBE_PICKUP||!p->join||p->join->source_ordinal>=room->plan->catalog->object_count||
       !marvel_stage01_live_pickup_matches(p,&p->native.obj)||!marvel_stage01_source_registry_find_body(registry,&p->native.obj,&r)||
       !r||r->source!=room->plan->catalog->objects+p->join->source_ordinal||r->native_row!=p->native_row||
       p->animated.source_generation!=room->room_generation)return false;
    MarvelOriginalActorSpawnSubject v={.scope=q,.room=room,.registry=registry,.common=common,.creator=(SceneObject*)&p->native.obj,.animated=&p->base,.source=r->source,
        .member=r->member_id,.allocation=allocation,.native_source_generation=p->animated.source_generation,.source_generation=common->source_generation};
    if(!same(&v))return false;*out=v;return true;
}
bool marvel_original_actor_spawn_pickup_subject(const MarvelStage01ClassLocalScope*q,const MarvelStage01LivePickup*p,uint64_t allocation,MarvelOriginalActorSpawnSubject*out)
{return q&&q->proof&&pickup_subject(q,&q->proof->room,&q->registry,q->common,p,allocation,out);}
bool marvel_original_actor_spawn_pickup_subject_product(MarvelStage01RoomOwner*room,MarvelStage01SourceRegistry*registry,MarvelStage01ProductCommonOwner*common,const MarvelStage01LivePickup*p,uint64_t allocation,MarvelOriginalActorSpawnSubject*out)
{return pickup_subject(NULL,room,registry,common,p,allocation,out);}
static bool exact_event(const AnimSet*s,uint32_t kind,int32_t custom,const char*text,size_t first,size_t count)
{
    if(!s||!s->hdr||!s->strings||!s->msgs||!s->marvelMsgMeta||!text||
       first>s->hdr->msgCount||count>s->hdr->msgCount-first)return false;
    for(size_t i=first;i<first+count;i++){
        const TanmMsg*m=&s->msgs[i];if(m->kind!=kind||s->marvelMsgMeta[i].customType!=custom||m->data>=s->hdr->stringBytes)continue;
        const char*n=s->strings+m->data,*end=memchr(n,0,s->hdr->stringBytes-m->data);
        if(!end)return false;if(!strcmp(text,n))return true;
    }return false;
}
static bool actual_route(const MarvelOriginalActorSpawnSubject*s,const MarvelTypedAnimationValue*v)
{
    if(!v||!v->decoded||v->type!=MARVEL_CUSTOM_SPAWN||v->value.spawn.flip!=MARVEL_SPAWN_PARENT)return false;
    const MarvelCookedStageType t=s->source->type;
    /* Exact reached source encodings independently admitted for each
     * concrete class. Unknown future events still require source proof. */
    if(t==MARVEL_COOKED_STAGE_BREAKABLE)return !strcmp(v->original_value,"FX\\SpawnDumpster::Parent:Spawn:False");
    if(t==MARVEL_COOKED_STAGE_CUBE_BREAKABLE)return !strcmp(v->original_value,"FX\\CosmicCubeSparks::Parent:Sparks:True");
    if(t==MARVEL_COOKED_STAGE_CUBE_PICKUP)return !strcmp(v->original_value,"FX\\CosmicCubePickupSparks:Active:Parent:Sparks:False");
    return false;
}
static bool can(const MarvelOriginalActorSpawnOps*ops,const MarvelOriginalActorSpawnSubject*s,const Animator*a,const AnimSet*origin,
    uint32_t kind,int32_t custom,const char*text,MarvelTypedAnimationValue*v)
{
    return ops&&same(s)&&a==s->animated->animator&&origin&&a->set==origin&&origin->hdr&&origin->marvelClipMeta&&
        kind==TANM_MSG_MARVEL_CUSTOM&&custom==MARVEL_CUSTOM_SPAWN&&
        exact_event(origin,kind,custom,text,0,origin->hdr->msgCount)&&
        marvel_decode_typed_animation_value(custom,text,v)&&actual_route(s,v)&&
        ops->owns_subject&&ops->owns_subject(ops->ctx,s,a,origin)&&ops->qualify_source_pool&&
        ops->qualify_source_pool(ops->ctx,s,v->value.spawn.path)&&ops->spawn_actual&&ops->owns_spawned&&ops->set_creator&&
        ops->set_flip&&ops->on_spawned&&(!v->value.spawn.animation.size||(ops->is_animated&&ops->set_animation))&&
        (!v->value.spawn.linked||(ops->set_link_type&&ops->set_link_offset&&ops->set_link));
}
bool marvel_original_actor_spawn_qualify(const MarvelOriginalActorSpawnOps*ops,const MarvelOriginalActorSpawnSubject*s,
    const Animator*a,const AnimSet*origin,uint32_t kind,int32_t custom,const char*text)
{MarvelTypedAnimationValue v;return can(ops,s,a,origin,kind,custom,text,&v);}
static bool anchor(const AnimSet*s,const TanmFrame*f,MarvelAnimationText name,float*x,float*y,bool*found)
{
    if(!name.data||f->anchorFirst>s->hdr->anchorCount||f->anchorCount>s->hdr->anchorCount-f->anchorFirst||
       (f->anchorCount&&!s->anchors))return false;
    *found=false;for(unsigned i=0;i<f->anchorCount;i++){
        const TanmAnchor*a=s->anchors+f->anchorFirst+i;if(a->name>=s->hdr->stringBytes)return false;
        const char*n=s->strings+a->name,*end=memchr(n,0,s->hdr->stringBytes-a->name);
        if(!end)return false;if((size_t)(end-n)==name.size&&!memcmp(n,name.data,name.size)){
            if(*found)return false;*found=true;*x=a->x;*y=a->y;
        }
    }return true;
}
bool marvel_original_actor_spawn_project(const MarvelOriginalActorSpawnOps*ops,const MarvelOriginalActorSpawnSubject*s,
    const Animator*a,const AnimSet*origin,uint32_t kind,int32_t custom,const char*text,MarvelOriginalActorSpawnRequest*out)
{
    MarvelTypedAnimationValue v;
    if(!out||!can(ops,s,a,origin,kind,custom,text,&v)||a->anim<0||(unsigned)a->anim>=origin->hdr->animCount||
       a->frame<0||a->frame>=origin->anims[a->anim].frameCount)return false;
    uint32_t frame=animatorFrame(a);if(frame>=origin->hdr->frameCount)return false;
    const TanmFrame*f=origin->frames+frame;
    if(!exact_event(origin,kind,custom,text,f->msgFirst,f->msgCount))return false;
    float x=0,y=0;bool found=false;
    if(v.value.spawn.anchor.size&&!anchor(origin,f,v.value.spawn.anchor,&x,&y,&found))return false;
    if(!found&&!anchor(origin,f,(MarvelAnimationText){"FX",2},&x,&y,&found))return false;
    /* Complete original inheritance scan: these three concrete classes
     * inherit AnimatedGameObject.GetAnimatorSpawnMessagePosition =
     * virtual object Position, LinkType = 0. OnSpawnedObject inherits
     * GameObject2d.Ret; native source AnimatedBase writes source Animator
     * flip and GameObject2d flip into one physical carrier field. */
    Vec3 offset={found?(s->creator->flipped?-x:x):0,.1f,found?-y:0};
    Vec3 pos={s->creator->pos.x+offset.x,s->creator->pos.y+offset.y,s->creator->pos.z+offset.z};
    if(!isfinite(pos.x)||!isfinite(pos.y)||!isfinite(pos.z))return false;
    *out=(MarvelOriginalActorSpawnRequest){.scene=s->room->scene,.creator=s->creator,.animator=a,.origin=origin,
        .source=s->source,.creator_member=s->member,.creator_allocation=s->allocation,.creator_native_source_generation=s->native_source_generation,.source_generation=s->source_generation,
        .current_frame=frame,.path=v.value.spawn.path,.animation=v.value.spawn.animation,.requested_anchor=v.value.spawn.anchor,
        .offset=offset,.position=pos,.flip_setting=v.value.spawn.flip,.link_type=0,.linked=v.value.spawn.linked,
        .flipped=s->creator->flipped,.used_anchor=found,.send_network=false,.reliable=false,.persistent=true,.player_partition=-1};
    return true;
}
bool marvel_original_actor_spawn_deliver(const MarvelOriginalActorSpawnOps*ops,const MarvelOriginalActorSpawnSubject*s,
    const Animator*a,const AnimSet*origin,uint32_t kind,int32_t custom,const char*text,SceneObject**out)
{
    MarvelOriginalActorSpawnRequest r;SceneObject*n=NULL;
    if(!out||!marvel_original_actor_spawn_project(ops,s,a,origin,kind,custom,text,&r)||
       !ops->spawn_actual(ops->ctx,&r,&n)||!n||!ops->owns_spawned(ops->ctx,&r,n)||!ops->set_creator(ops->ctx,&r,n))return false;
    if(r.animation.size){bool animated=false;if(!ops->is_animated(ops->ctx,n,&animated)||
        (animated&&!ops->set_animation(ops->ctx,n,r.animation)))return false;}
    if(r.linked&&(!ops->set_link_type(ops->ctx,n,r.link_type)||!ops->set_link_offset(ops->ctx,n,r.offset)||
       !ops->set_link(ops->ctx,n,r.creator)))return false;
    if(!ops->set_flip(ops->ctx,n,r.flipped)||!ops->on_spawned(ops->ctx,&r,n)||!ops->owns_spawned(ops->ctx,&r,n)||!same(s))return false;
    *out=n;return true;
}

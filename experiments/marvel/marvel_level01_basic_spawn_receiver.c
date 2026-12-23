#include "marvel_level01_basic_spawn_receiver.h"
#include <math.h>
#include <string.h>
static bool same_actor(const MarvelLevel01BasicSpawnOps*ops,const Scene*s,const BasicAnim*b,const AnimSet*origin)
{
    return ops&&s&&b&&origin&&b->scene==s&&b->obj.kind==OBJ_BASICANIM&&b->anim.set==origin&&
        b->obj.index>=0&&b->obj.index<s->objectCount&&s->objects[b->obj.index]==&b->obj&&
        ops->current_source_actor&&ops->current_source_actor(ops->ctx,s,b,origin);
}
bool marvel_level01_basic_spawn_qualify(const MarvelLevel01BasicSpawnOps*ops,Scene*s,const BasicAnim*b,
    const AnimSet*origin,const MarvelTypedAnimationValue*v)
{
    return same_actor(ops,s,b,origin)&&v&&v->decoded&&v->type==MARVEL_CUSTOM_SPAWN&&
        v->value.spawn.path.data&&v->value.spawn.path.size&&v->value.spawn.flip<=MARVEL_SPAWN_NO_FLIP&&
        ops->qualify_source_pool&&ops->qualify_source_pool(ops->ctx,s,b,v->value.spawn.path)&&
        ops->spawn_actual&&ops->owns_spawned&&ops->set_creator&&ops->set_flip&&ops->on_spawned&&
        (!v->value.spawn.animation.size||(ops->is_animated&&ops->set_animation))&&
        (!v->value.spawn.linked||(ops->set_link_type&&ops->set_link_offset&&ops->set_link));
}
static bool find_anchor(const AnimSet*origin,uint32_t frame,MarvelAnimationText name,float*x,float*y,bool*found)
{
    if(!origin||!origin->hdr||!origin->frames||frame>=origin->hdr->frameCount||!found||!x||!y||!name.data)return false;
    *found=false;const TanmFrame*f=origin->frames+frame;
    if(f->anchorFirst>origin->hdr->anchorCount||f->anchorCount>origin->hdr->anchorCount-f->anchorFirst||
       (f->anchorCount&&!origin->anchors))return false;
    for(unsigned i=0;i<f->anchorCount;i++){
        const TanmAnchor*a=origin->anchors+f->anchorFirst+i;
        if(a->name>=origin->hdr->stringBytes)return false;
        const char*n=origin->strings+a->name,*end=memchr(n,0,origin->hdr->stringBytes-a->name);
        if(!end)return false;
        if((size_t)(end-n)==name.size&&!memcmp(n,name.data,name.size)){
            if(*found)return false; /* source dictionary must be unambiguous */
            *found=true;*x=a->x;*y=a->y;
        }
    }return true;
}
bool marvel_level01_basic_spawn_project(const MarvelLevel01BasicSpawnOps*ops,Scene*s,BasicAnim*b,const AnimSet*origin,
    const MarvelTypedAnimationValue*v,MarvelLevel01BasicSpawnRequest*out)
{
    if(!out||!marvel_level01_basic_spawn_qualify(ops,s,b,origin,v)||!origin->strings||
       b->anim.anim<0||!origin->hdr||(unsigned)b->anim.anim>=origin->hdr->animCount)return false;
    uint32_t frame=animatorFrame(&b->anim);float x=0,y=0;bool found=false;
    if(v->value.spawn.anchor.size&&!find_anchor(origin,frame,v->value.spawn.anchor,&x,&y,&found))return false;
    if(!found&&!find_anchor(origin,frame,(MarvelAnimationText){"FX",2},&x,&y,&found))return false;
    Vec3 offset={found?(b->obj.flipped?-x:x):0.f,.1f,found?-y:0.f};
    Vec3 pos={b->obj.pos.x+offset.x,b->obj.pos.y+offset.y,b->obj.pos.z+offset.z};
    if(!isfinite(pos.x)||!isfinite(pos.y)||!isfinite(pos.z))return false;
    bool flip=false;switch(v->value.spawn.flip){
        case MARVEL_SPAWN_PARENT:flip=b->obj.flipped;break;
        case MARVEL_SPAWN_INVERT_PARENT:flip=!b->obj.flipped;break;
        case MARVEL_SPAWN_FLIP:flip=true;break;
        case MARVEL_SPAWN_NO_FLIP:flip=false;break;
        default:return false;
    }
    *out=(MarvelLevel01BasicSpawnRequest){.scene=s,.creator=b,.origin=origin,.current_frame=frame,
        .path=v->value.spawn.path,.animation=v->value.spawn.animation,.requested_anchor=v->value.spawn.anchor,
        .offset=offset,.position=pos,.flip_setting=v->value.spawn.flip,.linked=v->value.spawn.linked,
        .flipped=flip,.used_anchor=found,.send_network=false,.reliable=false,.persistent=true,.player_partition=-1};
    return true;
}
bool marvel_level01_basic_spawn_deliver(const MarvelLevel01BasicSpawnOps*ops,Scene*s,BasicAnim*b,const AnimSet*origin,
    const MarvelTypedAnimationValue*v,SceneObject**result)
{
    MarvelLevel01BasicSpawnRequest r;SceneObject*n=NULL;
    if(!result||!marvel_level01_basic_spawn_project(ops,s,b,origin,v,&r)||
       !ops->spawn_actual(ops->ctx,&r,&n)||!n||!ops->owns_spawned(ops->ctx,&r,n))return false;
    /* Original source order after actual pool SpawnObject lifecycle. */
    if(!ops->set_creator(ops->ctx,&r,n))return false;
    if(r.animation.size){bool animated=false;if(!ops->is_animated(ops->ctx,n,&animated)||
        (animated&&!ops->set_animation(ops->ctx,n,r.animation)))return false;}
    if(r.linked&&(!ops->set_link_type(ops->ctx,n,0)||!ops->set_link_offset(ops->ctx,n,r.offset)||
       !ops->set_link(ops->ctx,n,&b->obj)))return false;
    if(!ops->set_flip(ops->ctx,n,r.flipped)||!ops->on_spawned(ops->ctx,&r,n)||
       !ops->owns_spawned(ops->ctx,&r,n))return false;
    *result=n;return true;
}

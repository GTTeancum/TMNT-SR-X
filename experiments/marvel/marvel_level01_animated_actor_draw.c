#include "marvel_level01_animated_actor_draw.h"
#include <math.h>
#include <string.h>

static bool key_equal(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool priority(const MarvelLevel01AnimatedDrawServices*s,const MarvelStage01RoomOwner*r,
    const SceneObject*o,const char**name,bool*background)
{
    if(!s||!r||!r->stage||!r->stage->hdr||!s->read_priority||
       !s->read_priority(s->ctx,r,o,name,background)||!*name)return false;
    int found=-1;
    for(size_t i=0;i<r->stage->hdr->priorityCount;i++){
        const TstgPriority*p=r->stage->priorities+i;
        const char*actual=marvel_draw_native_string(r->stage,p->name);
        if(!actual)return false;
        if(!strcmp(actual,*name)){
            if(found>=0||*background!=(p->background!=0))return false;
            found=(int)i;
        }
    }
    return found>=0;
}
/* Pure exact draw projection; owns_lease observes the retained real
 * resource/current palette/clip and live current owner. No other
 * Animator's frames or palette row may be substituted. */
static bool project(const MarvelLevel01AnimatedDrawServices*s,const MarvelStage01RoomOwner*r,
    const SceneObject*o,const MarvelStage01NativeAnimatedBase*base,const Animator*a,
    MarvelCookedBytes source_key,MarvelLevel01AnimatedDrawRole role,const char*layer,bool flat,StageActor*out)
{
    MarvelLevel01AnimatedDrawLease v={0};
    if(!s||!s->read_lease||!s->owns_lease||!base||!base->bound||base->failed||base->object!=o||
       !a||!a->set||!a->set->hdr||a->anim<0||(unsigned)a->anim>=a->set->hdr->animCount||
       !a->visible||animatorMarvelMessageFault(a)||!out||!layer||
       !s->read_lease(s->ctx,r,o,a,source_key,role,&v)||
       !s->owns_lease(s->ctx,r,o,a,source_key,role,&v))return false;
    const AnimSet*d=v.live.native_data;AnimSet*view=v.live.native_view;
    if(!d||!view||!d->hdr||!d->blob||!view->sheets||!v.live.bytes||
       a->set->blob!=d->blob||view->blob!=d->blob||v.live.actual_blob!=d->blob||
       view->hdr!=d->hdr||v.variant>=d->hdr->variantCount||v.palette<0||
       (d->hdr->paletteRows?(v.palette>=d->hdr->paletteRows||view->paletteRow!=v.palette):v.palette!=0)||
       !animLoadRequiredVariantClip(view,(unsigned)a->anim,v.variant)||
       !animRequiredVariantClipReady(view,(unsigned)a->anim,v.variant))return false;
    if(role==MARVEL_DRAW_PRIMARY&&memcmp(v.rgba,base->current_rgba,4))return false;
    Vec3 p=o->pos,offset=base->animation_offset;
    if(!isfinite(p.x)||!isfinite(p.y)||!isfinite(p.z)||
       !isfinite(offset.x)||!isfinite(offset.y)||!isfinite(offset.z))return false;
    const float a01=v.rgba[3]/255.f;
    *out=(StageActor){.set=view,.frame=animatorFrame(a),.variant=v.variant,.x=p.x,.y=p.y,.z=p.z,
        .flipX=o->flipped,.layer=layer,.scale=1.f,.colorFade=true,.hidden=v.rgba[3]==0,
        .marvelOriginalFlat=flat,.marvelOriginalBasicColor=true,
        .marvelComposedColor=C2D_Color32((uint8_t)(v.rgba[0]*a01),(uint8_t)(v.rgba[1]*a01),
            (uint8_t)(v.rgba[2]*a01),(uint8_t)(v.rgba[3]*a01)),
        .marvelDrawOffsetX=offset.x,.marvelDrawOffsetY=offset.y,.marvelDrawOffsetZ=offset.z,
        .marvelHasOriginalSortY=true,.marvelOriginalSortY=p.y+offset.y,
        .marvelOriginalPriorityBias=role==MARVEL_DRAW_SPAWNER_OVERLAY?-0.00001f:0.f};
    return true;
}
bool marvel_level01_collect_animated_spawner(const MarvelLevel01AnimatedDrawServices*s,
    const MarvelStage01RoomOwner*r,const MarvelStage01LiveSpawner*a,StageActor*out,size_t cap,size_t*n)
{
    if(!r||!a||!out||!n||!a->obj.active||a->room!=r||!a->initialized||!a->reset_done||
       !marvel_stage01_live_spawner_matches(a,&a->obj)||!a->join||
       !marvel_stage01_room_verify_actor_join((void*)r,r->scene,a->join->emitted_index,a->native_row,&a->obj)||
       !key_equal(a->source.animator,a->animated.animator_key)||
       !a->base.initialized||a->base.failed||a->base.animator!=&a->animator||
       !r->plan->original->playfield.is_3d)return false;
    *n=0;
    const char*layer=NULL;bool bg=false;
    if(!priority(s,r,&a->obj,&layer,&bg))return false;
    /* AnimatedGameObject.ShouldRenderAnimator: !InvisibleFromBlinking
     * && MasterVisibility. Animator2d.Render checks its own Visible. */
    if(a->base.orientation!=0&&a->base.orientation!=1)return false;
    bool primary=!a->base.invisible_from_blinking&&a->base.master_visibility&&a->animator.visible;
    bool overlay=a->overlay_animator.visible;
    if((size_t)primary+(size_t)overlay>cap)return false;
    if(primary){
        if(a->base.orientation==1&&!bg)return false; /* exact native flat path currently only validated for background */
        if(!project(s,r,&a->obj,&a->base,&a->animator,a->source.animator,MARVEL_DRAW_PRIMARY,layer,a->base.orientation==1,out+*n))return false;
        ++*n;
    }
    /* AnimatedEnemySpawner.Render's independent overlay: actual same
     * source Animator, object flip, Position+AnimationOffset, priority
     * GetRenderPriority - 1e-5. It does NOT inherit primary visibility. */
    if(overlay){
        if(!project(s,r,&a->obj,&a->base,&a->overlay_animator,a->source.animator,
           MARVEL_DRAW_SPAWNER_OVERLAY,layer,false,out+*n))return false;
        ++*n;
    }
    return true;
}
bool marvel_level01_verify_animated_spawner(const MarvelLevel01AnimatedDrawServices*s,
    const MarvelStage01RoomOwner*r,const MarvelStage01LiveSpawner*a,const StageActor*actual)
{
    if(!a||!actual||actual->marvelActualObject!=&a->obj)return false;
    StageActor rows[2];size_t n=0;
    if(!marvel_level01_collect_animated_spawner(s,r,a,rows,2,&n))return false;
    for(size_t i=0;i<n;i++){
        StageActor*p=rows+i;
        p->marvelActualObject=&a->obj;
        p->marvelSourceOrdinalPlusOne=a->obj.marvelSourceOrdinalPlusOne;
        p->marvelSourceDrawSuborder=(uint16_t)(2*i+(p->marvelOriginalFlat?0:1));
        /* Native rows originate from this exact zero-initializing projection;
         * compare semantic source fields rather than padding. */
        if(actual->set==p->set&&actual->frame==p->frame&&actual->variant==p->variant&&
           actual->x==p->x&&actual->y==p->y&&actual->z==p->z&&actual->flipX==p->flipX&&
           actual->layer==p->layer&&actual->marvelOriginalFlat==p->marvelOriginalFlat&&
           actual->marvelOriginalBasicColor&&actual->marvelComposedColor==p->marvelComposedColor&&
           actual->hidden==p->hidden&&actual->marvelDrawOffsetX==p->marvelDrawOffsetX&&
           actual->marvelDrawOffsetY==p->marvelDrawOffsetY&&actual->marvelDrawOffsetZ==p->marvelDrawOffsetZ&&
           actual->marvelHasOriginalSortY&&actual->marvelOriginalSortY==p->marvelOriginalSortY&&
           actual->marvelOriginalPriorityBias==p->marvelOriginalPriorityBias&&
           actual->marvelSourceOrdinalPlusOne==p->marvelSourceOrdinalPlusOne&&
           actual->marvelSourceDrawSuborder==p->marvelSourceDrawSuborder&&!actual->shadow)return true;
    }
    return false;
}

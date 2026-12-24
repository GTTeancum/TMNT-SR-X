#include "marvel_stage01_hero_trail.h"
#include "anim.h"
#include <math.h>
#include <string.h>
static bool owned(const MarvelRetainedAnimOwner*r,const MarvelRetainedAnimAsset*a,const MarvelStage01DetachedBody*b)
{return a&&b&&b->plan&&b->plan->assets&&b->plan->assets->allow_paged_metadata&&b->primary_view.paged_metadata&&a->paged?marvel_retained_anim_owns_paged(r,a):marvel_retained_anim_owns(r,a);}
static bool live(const MarvelSourceHeroTrail*t)
{
    MarvelStage01DetachedBody*b=NULL;
    return t&&t->initialized&&t->body&&marvel_stage01_native_materialized_body(t->body->owner,&t->body->player,&b)&&
        b==t->body&&owned(t->resources,t->asset,t->body)&&
        t->asset->source_palette_rows&&t->source_indexed&&t->begin_trail==animBeginTrail&&t->end_trail==animEndTrail;
}
bool marvel_source_hero_trail_init(MarvelSourceHeroTrail*t,MarvelStage01DetachedBody*b,
    const MarvelRetainedAnimOwner*r,const MarvelRetainedAnimAsset*a,bool indexed)
{
    if(!t||t->initialized||!b||!indexed||!owned(r,a,b)||!a->source_palette_rows||
        b->primary_view.native_anim!=&a->base)return false;
    /* Player ctor original Trail(5,.033333335,1). Original indexed
     * shader/filter available as real native animBeginTrail renderer.
     * This scoped hero source has indexed material, never substitute
     * native direct-color approximation for original Standard filter. */
    *t=(MarvelSourceHeroTrail){.body=b,.resources=r,.asset=a,.interval=.03333333507180214f,
        .source_indexed=true,.initialized=true,.begin_trail=animBeginTrail,.end_trail=animEndTrail};
    return live(t);
}
bool marvel_source_hero_trail_reset(MarvelSourceHeroTrail*t)
{
    if(!live(t))return false;
    t->active=false;t->extra_timer=0;t->following=false;t->timer=0;t->count=0;
    /* Original MotionTrail.Reset clears queue; Trail.Setup binds actual
     * primary Animator. ForceActive and blink backing intentionally retained. */
    t->target=&t->body->player.c.anim;return true;
}
bool marvel_source_hero_trail_stop(MarvelSourceHeroTrail*t){if(!live(t))return false;t->active=false;return true;}
bool marvel_source_hero_trail_tick(MarvelSourceHeroTrail*t,float dt)
{
    if(!live(t)||!isfinite(dt)||dt<0)return false;
    if(t->extra_timer>0)t->extra_timer-=dt;
    t->following=t->active||t->force_active||t->extra_timer>0;
    if(t->following)t->blink_timer+=dt;
    else t->blink_interval=t->blink_timer=0;
    if(t->timer>0){t->timer-=dt;return true;}
    t->timer=t->interval;
    MarvelSourceTrailItem v={0};
    if(t->following&&t->target){
        const Animator*a=t->target;const MarvelStage01NativeAnimatedBase*o=&t->body->common.animated;
        if(!a->set||a->anim<0||a->frame<0||a->set->anims!=t->asset->base.anims)return false;
        /* Source origin orientation stays zero for scoped first-live
         * movement. Actual nonzero rotation needs later original draw owner. */
        v=(MarvelSourceTrailItem){.x=o->animator_position.x,.y=o->animator_position.y-o->animator_position.z,
            .clip=a->anim,.frame=a->frame,.visible=a->visible,.flipped=t->body->player.c.obj.flipped};
    }
    /* Original CircularList fixed capacity5 with interpolation count1:
     * one entry at each elapsed interval, even when invisible. */
    if(t->count==5){memmove(t->items,t->items+1,4*sizeof v);t->count=4;}
    t->items[t->count++]=v;return true;
}

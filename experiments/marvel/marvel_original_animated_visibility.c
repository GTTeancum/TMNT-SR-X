#include "marvel_original_animated_visibility.h"
#include <math.h>
#include <limits.h>
static bool position(Vec3 p,int*x,int*y)
{
    if(!isfinite(p.x)||!isfinite(p.y-p.z)||fabsf(p.x)>536870912.f||fabsf(p.y-p.z)>536870912.f)return false;
    *x=(int)p.x;*y=(int)(p.y-p.z);return true;
}
bool marvel_original_visibility_frame_rect(const Animator*a,Vec3 p,bool hflip,bool vflip,float scale,float rotation,Rect*out)
{
    int x,y; if(!a||!out||scale!=1||rotation!=0||!position(p,&x,&y))return false;
    /* Source absent frame/clip is the explicit 20x20 positioned branch.
     * This never authorizes absent real resource ownership; actual caller
     * separately proves the source Animator backing. */
    if(!a->set||!a->set->hdr||!a->set->anims||a->anim<0||(unsigned)a->anim>=a->set->hdr->animCount||
       a->frame<0||(unsigned)a->frame>=a->set->anims[a->anim].frameCount){*out=(Rect){x,y,20,20};return true;}
    const uint32_t at=a->set->anims[a->anim].firstFrame+(unsigned)a->frame;
    if(!a->set->frames||at>=a->set->hdr->frameCount)return false;
    const TanmFrame*f=a->set->frames+at;Rect r={f->rectX,f->rectY,f->rectW,f->rectH};
    /* ParisMath.TransformBox exits unchanged when Width<=0; otherwise
     * scale1/rotation0 flips rectangle then adds truncated Position2D. */
    if(r.w>0){if(hflip)r.x=-r.w-r.x;if(vflip)r.y=-r.h-r.y;r.x+=x;r.y+=y;}
    *out=r;return true;
}
static bool member(MarvelStage01ClassLocalScope*s,SceneObject*b)
{
    const MarvelStage01SourceRegistryRow*r=NULL;
    return s&&s->proof&&s->common&&b&&b->initialized&&!b->disposed&&
      marvel_stage01_product_common_class_scene_live(s->common)&&
      marvel_stage01_source_registry_find_body(&s->registry,b,&r)&&r&&!r->pending&&!r->texture&&r->member_id;
}
bool marvel_original_animated_visibility(MarvelStage01ClassLocalScope*s,const MarvelStage01NativeAnimatedBase*a,
    float scale,float rotation,bool vflip,bool*visible,bool*audible)
{
    if(!a||!visible||!audible||!a->initialized||!marvel_stage01_native_animated_is_live(a)||
       !member(s,a->object)||!a->input||!a->animator->set||a->animator->audible!=&a->object->animAudible)return false;
    Vec3 p=a->animator_position,q=a->object->pos,d=a->animation_offset;
    if(p.x!=q.x+d.x||p.y!=q.y+d.y||p.z!=q.z+d.z)return false;
    Rect v;if(!marvel_original_visibility_frame_rect(a->animator,p,a->object->flipped,vflip,scale,rotation,&v)||
       !marvel_stage01_class_local_scope_visible_rect(s,s->proof->room.scene,v,visible))return false;
    /* Original AnimatedGameObject.GetAudibilityZone returns nullable null
     * for Rectangle.Empty; otherwise OffsetExt by raw source Position. */
    const int32_t*z=a->input->audibility_zone;
    if(z[0]||z[1]||z[2]||z[3]){
        if(!isfinite(q.x)||!isfinite(q.y)||fabsf(q.x)>536870912.f||fabsf(q.y)>536870912.f)return false;
        int64_t x=(int64_t)z[0]+(int)q.x,y=(int64_t)z[1]+(int)q.y;
        if(x<INT_MIN||x>INT_MAX||y<INT_MIN||y>INT_MAX||
           !marvel_stage01_class_local_scope_visible_rect(s,s->proof->room.scene,(Rect){(int)x,(int)y,z[2],z[3]},audible))return false;
    }else *audible=*visible;
    /* Original virtual AnimatedGameObject setters also write Animator
     * backing: the native carrier is shared via its actual audible ptr,
     * native visibleOnScreen remains independent from Animator.Visible. */
    a->object->visibleOnScreen=*visible;a->object->animAudible=*audible;return true;
}
bool marvel_original_default_visibility(MarvelStage01ClassLocalScope*s,SceneObject*b,bool*v,bool*a)
{
    if(!v||!a||!member(s,b)||!marvel_stage01_class_local_scope_visible_rect(s,s->proof->room.scene,(Rect){0,0,0,0},v))return false;
    *a=*v;b->visibleOnScreen=*v;b->animAudible=*a;return true;
}

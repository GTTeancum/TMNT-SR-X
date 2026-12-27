#include "marvel_product_prologue_camera_cinematic.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <float.h>
#include <math.h>
bool marvel_prologue_cinematic_camera_owns(const MarvelProloguePhysicalCamera*c){
 if(!c||!c->constructed||!c->appended||!c->initialized||c->failed||!c->layer||!c->data||!c->ops||!c->typed||c->typed->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||!c->native.obj.initialized||c->native.obj.disposed)return false;
 const MarvelPrologueLayerItem i={.data=c->data,.body=(SceneObject*)&c->native.obj,.typed=c->typed,.member=c->data->member,.incarnation=c->data->incarnation,.saveable=true};
 return marvel_product_prologue_camera_owns(c,&i);
}
static bool center(const MarvelProloguePhysicalCamera*c,const MarvelPrologueCameraReleaseOps*o,unsigned i,float*x,float*y){
 /* ParisEngine #12909 CenterPos -> #9382 Position2D invokes two virtual
    Position reads, then Size and Zoom actual current source fields. */
 if(!o->owns_getter(o->ctx,c,i,MPCAM_GET_POSITION_X))return false;const float ax=c->native.obj.pos.x;
 if(!o->owns_getter(o->ctx,c,i,MPCAM_GET_POSITION_Y))return false;const float ay=c->native.obj.pos.y;
 if(!o->owns_getter(o->ctx,c,i,MPCAM_GET_SIZE))return false;const float w=c->motion.width,h=c->motion.height;
 if(!o->owns_getter(o->ctx,c,i,MPCAM_GET_ZOOM))return false;const float z=c->motion.zoom;
 if(!(w>0&&h>0&&z>0)||!isfinite(ax)||!isfinite(ay)||!isfinite(w)||!isfinite(h)||!isfinite(z)||c->motion.position.x!=c->native.obj.pos.x||c->motion.position.y!=c->native.obj.pos.y)return false;
 *x=ax+(w/z)/2.f;*y=ay+(h/z)/2.f;return isfinite(*x)&&isfinite(*y);
}
bool marvel_prologue_cinematic_camera_release(MarvelProloguePhysicalCamera*c,const MarvelPrologueCameraReleaseOps*o){
 if(!marvel_prologue_cinematic_camera_owns(c)||!o||!o->owns_release||!o->owns_getter||!o->owns_release(o->ctx,c)||!c->native.cutscene)return false;
 /* #4120 source writes line drag ratio before any CenterPos reads.
    Native alias is same source field. Never reset drag segment here. */
 c->line_drag_ratio=c->motion_native.dragRatio=-1.f;
 float x,y,x2,y2,px=0,py=0,ratio=-FLT_MAX;
 if(!center(c,o,0,&x,&y)||!center(c,o,1,&x2,&y2))return false;
 /* #4131 null waypoint exact return Zero/-FLT_MAX before game resolution.
    Actual current source Prologue path otherwise has exactly one segment,
    so exactly one reached HorizontalDirection setter. No generalized
    weighted path approximation, no stock cameraEndTakeover. */
 if(c->waypoint){
    if(c->waypoint->count!=2||c->waypoint->segment_count!=1||c->waypoint->layer!=c->layer)return false;
    float w,h;int direction;
    if(!c->ops->read_game_resolution(c->ops->ctx,c,&w,&h)||!(w>0&&h>0)||!isfinite(w)||!isfinite(h)||
       !marvel_product_prologue_camera_flat_point(c->waypoint,x,y,&px,&py,&ratio,&direction))return false;
    c->motion.horizontal_direction=direction;
 }
 /* Second CenterPos is original weight target but actual weight=0; no
    use in chosen mode1. Values were read in original order nonetheless. */
 (void)x2;(void)y2;
 c->path_pos[0]=px;c->path_pos[1]=py;c->motion_native.pathRatio=ratio;
 c->previous_on_path[0]=px;c->previous_on_path[1]=py;c->motion_native.pathSpeed=0;
 return true;
}
#endif

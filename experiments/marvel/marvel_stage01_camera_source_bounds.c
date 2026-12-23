#include "marvel_stage01_camera_source_bounds.h"
#include <math.h>
#include <limits.h>
static bool integer(float x,int*o)
{if(!isfinite(x)||(double)x<INT_MIN||(double)x>INT_MAX)return false;*o=(int)x;return true;}
bool marvel_stage01_camera_source_bounds(void*u,const Scene*scene,Rect*screen,Rect*collision,bool*permit,bool*force)
{
    const MarvelStage01CameraBoundsOwner*o=u;const MarvelStage01SourceRegistryRow*row=NULL;
    if(!o||!o->registry||!o->read_current_size_zoom||!scene||!screen||!collision||!permit||!force||
       !marvel_stage01_source_registry_active_scene(o->registry,scene))return false;
    const MarvelStage01RoomOwner*r=o->registry->room;SceneObject*body=NULL;
    if(!r||!r->camera||!r->camera_id||!scene->camera||
       !marvel_scene_identity_resolve(&r->identities,r->camera_id,&body)||body!=&r->camera->obj||
       !marvel_stage01_source_registry_find_body(o->registry,body,&row)||!row||row->source!=r->plan->catalog->objects+r->plan->camera_source||
       row->source->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA||!cameraObjectProductResetReady(r->camera,scene))return false;
    const MarvelCookedRoleField*estate=marvel_stage01_typed_scalar(r->plan->catalog,row->source,"BeatEmUpCamera","ScreenYNavigatableEstateFromBottom"),
      *enabled=marvel_stage01_typed_scalar(r->plan->catalog,row->source,"BeatEmUpCamera","PermitCameraBoundCollisions");
    float w,h,zoom;
    if(!estate||estate->kind!=MARVEL_ROLE_F32||estate->width!=1||!enabled||enabled->kind!=MARVEL_ROLE_BOOL||
       !o->read_current_size_zoom(o->ctx,r->camera,&w,&h,&zoom)||!isfinite(zoom)||zoom<=0||!isfinite(w)||!isfinite(h)||w<=0||h<=0)return false;
    Rect s;
    if(!integer(scene->camera->x,&s.x)||!integer(scene->camera->y,&s.y)||!integer(w/zoom,&s.w)||!integer(h/zoom,&s.h)||s.w<=0||s.h<=0)return false;
    Rect c=s;int ch;const float f=estate->value.floatv[0];
    if(!isfinite(f)||f<0.f||f>1.f||!integer((float)s.h*f,&ch))return false;
    int64_t cy=(int64_t)s.y+s.h-ch;
    if(cy<INT_MIN||cy>INT_MAX)return false;c.y=(int)cy;c.h=ch;
    *screen=s;*collision=c;*permit=enabled->value.flag;*force=scene->camera->forceReset;return true;
}
bool marvel_stage01_camera_source_visible_rect(void*u,const Scene*s,Rect zone,bool*out)
{
    Rect screen,collision;bool permit,force;
    if(!out||!marvel_stage01_camera_source_bounds(u,s,&screen,&collision,&permit,&force))return false;
    /* Actual Scene2d.GetGameCameras exactly current one source
     * camera in Stage01, excludes ForceReset before Intersects. */
    *out=!force&&(int64_t)screen.x<((int64_t)zone.x+zone.w)&&(int64_t)zone.x<((int64_t)screen.x+screen.w)&&
       (int64_t)screen.y<((int64_t)zone.y+zone.h)&&(int64_t)zone.y<((int64_t)screen.y+screen.h);
    return true;
}

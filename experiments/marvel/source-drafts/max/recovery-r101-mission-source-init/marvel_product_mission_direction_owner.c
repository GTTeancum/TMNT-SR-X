#include "marvel_product_mission_direction_owner.h"
#include <math.h>
static bool current(const MarvelProductMissionInitOwner*r,const MarvelProductMissionDirectionOps*h,uint64_t v,float dt)
{
 if(!r||!h||!h->ctx||!h->owns_actual_direction_visit||!h->owns_actual_node||!h->read_actual_controller||
    !h->read_actual_direction||!h->read_actual_list_count||!h->read_actual_list_node||!h->read_actual_locked||!h->read_actual_position||
    !v||!isfinite(dt)||dt<0||!marvel_product_mission_init_owns_completed(r))return false;
 const MarvelProductPostbootFrontend*f=r->frontend;
 const MarvelProductPostbootRootBinding*b=f->binding;
 const MarvelStage01ProductApplicationOwner*a=b->app;
 MarvelProductPostbootRegistrySnapshot s={0};
 return f->entered&&f->focused&&!f->phase&&f->menu.state==0&&a&&a->handed_off&&a->in_context_visit&&
    a->last_context==v&&a->last_dispatch==v&&b->loader.source_inflight&&b->loader.last_visit==v&&
    b->loader.main_thread==SDL_ThreadID()&&!b->loader.worker&&!b->loader.thread&&a->contexts&&!a->contexts->pending&&
    !a->contexts->loader_worker&&marvel_product_postboot_registry_read(&b->registry,&s)&&s.loaded&&
    s.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&s.source.context==f->info->context&&s.source.ticket==f->info->ticket&&
    s.source.actual_source_object==f&&!s.source.worker&&!s.source.exiting&&!s.source.postboot_should_render_loading&&
    (s.source.loading_state==4||s.source.loading_state==5)&&h->owns_actual_direction_visit(h->ctx,r,v,dt);
}
static bool pos(const MarvelProductMissionDirectionOps*h,const void*n,float xyz[3])
{return h->read_actual_position(h->ctx,n,xyz)&&isfinite(xyz[0])&&isfinite(xyz[1])&&isfinite(xyz[2]);}
static bool item(const MarvelProductMissionDirectionOps*h,const void*d,const void*from,MarvelMissionDirectionList k,size_t i,const void**out)
{return h->read_actual_list_node(h->ctx,d,from,k,i,out)&&*out&&h->owns_actual_node(h->ctx,d,*out);}
bool marvel_product_mission_direction_choose(const MarvelProductMissionInitOwner*r,const MarvelProductMissionDirectionOps*h,uint64_t v,float dt,const void*from,const void**winner)
{
 if(!winner||!from||!current(r,h,v,dt)||!r->node_dictionary||!h->owns_actual_node(h->ctx,r->node_dictionary,from))return false;
 const void*d=r->node_dictionary,*best_node=NULL;
 uint64_t controller=0,action_controller=0;float dir[2];
 /* #1906 independently reads Controller then Controller.MenuMove
    before GetDirection(true,false). Actual source input provider
    authenticates current Mission frame/physical scan; no default edge. */
 if(!h->read_actual_controller(h->ctx,&controller)||!controller||controller!=r->frontend->menu.controller||
    !h->read_actual_controller(h->ctx,&action_controller)||action_controller!=controller||
    !h->read_actual_direction(h->ctx,controller,action_controller,true,false,dir)||!isfinite(dir[0])||!isfinite(dir[1]))return false;
 float squared=dir[0]*dir[0]+dir[1]*dir[1];
 if(!isfinite(squared))return false;
 if(!(squared>0)){*winner=NULL;return true;}
 /* Actual FNA Vector2.Normalize independently computes float sum,
    Math.Sqrt(double), then conv.r4 before reciprocal. */
 float norm_squared=dir[0]*dir[0]+dir[1]*dir[1];
 float inv=1.f/(float)sqrt((double)norm_squared);dir[0]*=inv;dir[1]*=inv;dir[1]=-dir[1];
 float limit=0;
 for(MarvelMissionDirectionList k=MARVEL_MISSION_PREVIOUS;k<=MARVEL_MISSION_NEXT;k++){
    size_t count=0;if(!h->read_actual_list_count(h->ctx,d,from,k,&count)||count>64)return false;
    for(size_t i=0;i<count;i++){
       const void*n=NULL;float a[3],b[3];
       /* Original PreviousStages FIRST, then NextStages; actual
          current.Position read before linked node.Position each time. */
       if(!item(h,d,from,k,i,&n)||!pos(h,from,a)||!pos(h,n,b))return false;
       float x=a[0]-b[0],y=a[1]-b[1],z=a[2]-b[2];
       float squared3=x*x+y*y+z*z;
       float length=(float)sqrt((double)squared3);if(!isfinite(length))return false;
       if(length>limit)limit=length;
    }
 }
 limit+=5.f;float best=.5f;size_t count=0;
 if(!h->read_actual_list_count(h->ctx,d,from,MARVEL_MISSION_DICTIONARY_VALUES,&count)||count>64)return false;
 for(size_t i=0;i<count;i++){
    const void*n=NULL;bool locked=false;float a[3],b[3];
    if(!item(h,d,from,MARVEL_MISSION_DICTIONARY_VALUES,i,&n))return false;
    if(n==from)continue;
    if(!h->read_actual_locked(h->ctx,n,&locked))return false;
    if(locked)continue;
    /* Original candidate.Position BEFORE current.Position, XY range,
       then normalized dot with source Y-inverted input. Equal scores
       retain the first actual dictionary occurrence. */
    if(!pos(h,n,a)||!pos(h,from,b))return false;
    float x=a[0]-b[0],y=a[1]-b[1],squared2=x*x+y*y;
    float length=(float)sqrt((double)squared2);
    if(!isfinite(length))return false;
    if(length>limit||!(length>0))continue;
    float norm2=x*x+y*y;
    float reciprocal=1.f/(float)sqrt((double)norm2);x*=reciprocal;y*=reciprocal;
    float dot=x*dir[0]+y*dir[1];
    if(dot>best){best=dot;best_node=n;}
 }
 if(!current(r,h,v,dt))return false;
 *winner=best_node;return true;
}

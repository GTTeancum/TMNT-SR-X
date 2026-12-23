#include "marvel_stage01_mission_map_view.h"
#include <math.h>
static bool fail(MarvelSourceMissionMapView*o){if(o)o->failed=true;return false;}
static bool live(MarvelSourceMissionMapView*o){return o&&o->ready&&!o->failed&&o->ops->owns_source_map(o->ops->ctx,o->tree);}
bool marvel_source_mission_map_offset(float previous,float center,float left,float resolution,int32_t width,float*out)
{
    if(!out||!isfinite(previous)||!isfinite(center)||!isfinite(left)||left<0||left>.2f||!isfinite(resolution)||resolution<=0||width<=0)return false;
    const float t=(.2f-left)/.2f;
    /* Original Easing.#12214 -> #12217 mixed Linear (t<.5) and
     * original Sine #12230 with float-rounded Pi constants. */
    const float ease=t<.5f?t:(float)(sin((double)t*3.1415927410125732-1.5707963705062866)+1.)/2.f;
    const float x=(float)((double)previous+((double)center-(double)previous)*(double)ease);
    float min=x-resolution/2.f,max=(float)width-resolution/2.f;
    /* #1906 literally Clamp(0, x-half, frameWidth-half), not an assumed
     * reordered clamp. Source Clamp #12378 swaps if max<min. */
    if(max<min){float old=min;min=max;max=old;}
    const float v=0<min?min:0>max?max:0.f;
    *out=-v;return true;
}
bool marvel_source_mission_map_prepare(MarvelSourceMissionMapView*o,MarvelNativeMenuTree*t,const MarvelSourceMissionMapOps*p,float resolution)
{
    if(!o||o->ready||o->failed||!t||!t->live||!p||!p->read_item_geometry||!p->read_bg_frame_width||
        !p->write_control_position||!p->owns_source_map||!p->owns_source_map(p->ctx,t)||
        !marvel_cooked_string_equals(t->typed->key,"Menu\\Project\\MissionSelect")||!isfinite(resolution)||resolution<=0)return fail(o);
    MarvelNativeMenuControl *bg=NULL,*group=NULL,*cursor=NULL;
    for(size_t i=0;i<t->count;++i){MarvelNativeMenuControl*n=t->node+i;
        if(marvel_cooked_string_equals(n->source->base.name,"BG")){if(bg)return fail(o);bg=n;}
        if(marvel_cooked_string_equals(n->source->base.name,"Stages")){if(group)return fail(o);group=n;}
        if(marvel_cooked_string_equals(n->source->base.name,"Cursor")){if(cursor)return fail(o);cursor=n;}
    }
    if(!bg||!group||!cursor)return fail(o);
    *o=(MarvelSourceMissionMapView){.ops=p,.tree=t,.bg=bg,.group=group,.cursor=cursor,.resolution_x=resolution,.ready=true};
    return true;
}
bool marvel_source_mission_map_begin(void*ctx,const MarvelFrontendMissionItem*i,float duration)
{
    MarvelSourceMissionMapView*o=ctx;int32_t z[4];float p[3];
    if(!live(o)||!i||!i->live||duration!=.2f||!o->ops->read_item_geometry(o->ops->ctx,i,z,p)||z[2]<0||z[3]<0)return fail(o);
    o->previous_center_x=(float)(z[0]+z[2]/2);o->previous_center_y=(float)(z[1]+z[3]/2);return true;
}
bool marvel_source_mission_map_tick(void*ctx,const MarvelFrontendMissionItem*i,float left)
{
    MarvelSourceMissionMapView*o=ctx;int32_t z[4],width;float p[3],x;
    if(!live(o)||!i||!i->live||!o->ops->read_item_geometry(o->ops->ctx,i,z,p)||z[2]<0||z[3]<0||
        !isfinite(p[0])||!isfinite(p[1])||!isfinite(p[2])||
        !o->ops->read_bg_frame_width(o->ops->ctx,o->bg,&width)||
        !marvel_source_mission_map_offset(o->previous_center_x,(float)(z[0]+z[2]/2),left,o->resolution_x,width,&x)||
        !o->ops->write_control_position(o->ops->ctx,o->group,x,0,0)||
        /* Source #1906 reads selected item.Position after group placement,
         * retaining actual source parent transform behavior. */
        !o->ops->read_item_geometry(o->ops->ctx,i,z,p)||
        !o->ops->write_control_position(o->ops->ctx,o->cursor,p[0],p[1],p[2]))return fail(o);
    return true;
}

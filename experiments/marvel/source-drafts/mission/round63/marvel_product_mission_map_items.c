#include "marvel_product_mission_map_items.h"
#include "marvel_product_boot_shared_identity.h"
#include <float.h>
#include <math.h>
#include <string.h>
static bool fail(MarvelProductMissionMapItems*m){if(m)m->failed=true;return false;}
static bool span(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool root(const MarvelProductMissionMapItems*m){
 return m&&m->prepared&&!m->failed&&m->frontend&&m->frontend->prepared&&!m->frontend->failed&&m->flow&&!m->flow->failed&&
   m->flow->actual_mission_reset_ctx==m&&m->stage_data&&marvel_product_stage_data_runtime_owns_loaded(m->stage_data)&&m->ops;
}
static bool reset_scope(const MarvelProductMissionMapItems*m){
 return root(m)&&m->constructed&&!m->reset&&m->frontend->phase==7&&
   marvel_product_postboot_registry_owns_entering(&m->frontend->binding->registry,m->frontend->info);
}
static bool current_scope(const MarvelProductMissionMapItems*m){
 if(!root(m)||!m->reset)return false;
 const MarvelProductPostbootRootBinding*b=m->frontend->binding;
 MarvelProductPostbootRegistrySnapshot s={0};
 return b->app->in_context_visit&&b->app->last_dispatch==m->flow->visit&&b->loader.source_inflight&&
    b->loader.main_thread==SDL_ThreadID()&&b->loader.last_visit==m->flow->visit&&
    marvel_product_postboot_registry_read(&b->registry,&s)&&s.loaded&&s.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
    !s.source.worker&&s.source.actual_source_object==m->frontend&&s.source.context==m->flow->current.actual_context;
}
static bool identity(MarvelProductMissionMapItems*m,uint64_t*out){
 return marvel_product_boot_next_identity(m->frontend->binding->registry.state,m->frontend->binding->app->serial,out)&&*out;
}
static MarvelProductMissionMapItem*find(MarvelProductMissionMapItems*m,MarvelCookedBytes key){
 for(size_t i=0;i<m->count;i++)if(span(m->rows[i].stage->occurrence.row.name,key))return m->rows+i;return NULL;
}
static MarvelProductMissionMapItem*from_flow(MarvelProductMissionMapItems*m,const MarvelFrontendMissionItem*i){
 if(!root(m)||!i)return NULL;
 for(size_t n=0;n<m->count;n++)if(i==m->flow->items+n&&i->live&&m->rows[n].stage==i->stage&&m->rows[n].identity==i->item&&m->rows[n].control->id==i->control)return m->rows+n;
 return NULL;
}
bool marvel_product_mission_map_items_construct(MarvelProductMissionMapItems*m){
 if(!root(m)||m->constructed||m->frontend->phase!=1||!m->frontend->info||
   !marvel_product_postboot_registry_owns_info(&m->frontend->binding->registry,m->frontend->info,2)||
   !m->ops->owns_actual_constructor(m->ops->ctx,m)||!identity(m,&m->dictionary))return fail(m);
 /* #1879 CLR rightmost0, explicit leftmost Single.MaxValue. */
 m->leftmost=FLT_MAX;m->constructed=true;return true;
}
static bool animation(MarvelProductMissionMapItems*m,MarvelProductMissionMapItem*r){
 const char*name=r->selected?"Nodeactive":r->locked?"Nodelocked":"Nodeunlocked";
 if(!m->ops->write_actual_node_animation(m->ops->ctx,r->control,name))return false;
 ++r->animation_visits;return true;
}
bool marvel_product_mission_map_items_set_selected(void*u,const MarvelFrontendMissionItem*i,bool selected){
 MarvelProductMissionMapItems*m=u;MarvelProductMissionMapItem*r=from_flow(m,i);
 if(!r||!(m->reset?current_scope(m):reset_scope(m)&&m->phase==4))return false;
 /* Actual running original map Tick is authenticated independently by
    source control animation callback on this same native member. */
 r->selected=selected;return animation(m,r);
}
bool marvel_product_mission_map_items_read_geometry(void*u,const MarvelFrontendMissionItem*i,int32_t zone[4],float pos[3]){
 MarvelProductMissionMapItems*m=u;MarvelProductMissionMapItem*r=from_flow(m,i);
 if(!r||!zone||!pos||!r->constructed||!(m->reset?current_scope(m):reset_scope(m)&&m->phase==4)||
    !m->ops->read_actual_position(m->ops->ctx,r->control,pos)||!isfinite(pos[0])||!isfinite(pos[1])||!isfinite(pos[2]))return false;
 memcpy(zone,r->selection_zone,sizeof r->selection_zone);return true;
}
bool marvel_product_mission_map_items_read_selected(void*u,const MarvelFrontendMissionItem**out,bool*locked){
 MarvelProductMissionMapItems*m=u;
 if(!out||!locked||!current_scope(m)||m->flow->selected>=m->count)return false;
 size_t chosen=m->flow->selected;
 for(size_t i=0;i<m->count;i++)if(m->rows[i].selected!=(i==chosen))return false;
 *out=m->flow->items+chosen;*locked=m->rows[chosen].locked;return true;
}
static bool position(MarvelProductMissionMapItems*m,const MarvelNativeMenuControl*c,float p[3]){
 return m->ops->read_actual_position(m->ops->ctx,c,p)&&isfinite(p[0])&&isfinite(p[1])&&isfinite(p[2]);
}
static bool rect(MarvelProductMissionMapItems*m,const MarvelNativeMenuControl*c,int32_t b[4]){
 return m->ops->read_current_frame_rect(m->ops->ctx,c,b)&&b[2]>=0&&b[3]>=0&&
   (int64_t)b[0]+b[2]<=INT32_MAX&&(int64_t)b[0]+b[2]>=INT32_MIN;
}
static bool construct_rows(MarvelProductMissionMapItems*m){
 MarvelFrontendFlow*f=m->flow;MarvelNativeMenuTree*t=f->tree;
 if(!t||t!=&m->frontend->tree||t->count!=92||!t->source_initialized||f->item_count||m->count||
    !f->stages||f->stages!=&m->stage_data->globals->data->stage_catalog||f->stages->count!=16||
    !m->ops->owns_actual_stage_catalog_read(m->ops->ctx,f->stages))return false;
 MarvelNativeMenuControl*group=t->node+4;
 if(!marvel_cooked_string_equals(group->source->base.name,"Stages"))return false;
 for(size_t n=0;n<f->stages->count;n++){
    const MarvelStageDataObject*s=marvel_stage_data_catalog_at(f->stages,n);if(!s)return false;
    MarvelNativeMenuControl*c=NULL;
    for(size_t j=0;j<t->count;j++)if(t->node[j].parent==group->id&&span(t->node[j].source->base.name,s->occurrence.row.name)){
       if(c)return false;c=t->node+j;
    }
    if(!c)continue;
    if(!marvel_cooked_string_equals(c->source->base.reader_name,"ParisSerializer.AnimatedObjectControlReadWriter"))return false;
    if(m->count>=16||find(m,s->occurrence.row.name))return false;
    MarvelProductMissionMapItem*r=m->rows+m->count;
    /* #1909 actual independent lists, then assigned BasePanel/Stage and
       actual GetSelectionZone; no stand-in screen rectangle. */
    if(!identity(m,&r->identity)||!identity(m,&r->next_list)||!identity(m,&r->previous_list))return false;
    r->stage=s;r->control=c;
    if(!m->ops->read_selection_zone(m->ops->ctx,c,r->selection_zone))return false;
    r->constructed=true;
    float pos[3];if(!position(m,c,pos))return false;
    f->items[m->count]=(MarvelFrontendMissionItem){.stage=s,.control=c->id,.item=r->identity,.x=pos[0],.y=pos[1],.z=pos[2],.live=true};
    ++m->count;++f->item_count;
    int32_t b[4];
    /* Original #1882 leftmost and rightmost getters and recomputation. */
    if(!rect(m,c,b))return false;
    if(pos[0]+(float)(b[0]+b[2])<m->leftmost){if(!position(m,c,pos)||!rect(m,c,b))return false;m->leftmost=pos[0]+(float)(b[0]+b[2]);}
    if(!position(m,c,pos)||!rect(m,c,b))return false;
    if(pos[0]-(float)b[0]>m->rightmost){if(!position(m,c,pos)||!rect(m,c,b))return false;m->rightmost=pos[0]-(float)b[0];}
 }
 return m->count==16;
}
static bool links(MarvelProductMissionMapItems*m){
 for(size_t i=0;i<m->count;i++){
    MarvelProductMissionMapItem*a=m->rows+i;
    const MarvelProductStageDataRuntimeRow*r=marvel_product_stage_data_runtime_find(m->stage_data,a->stage);
    if(!r||r->init_visits!=1)return false;
    const MarvelProductStageIDList*next=&r->init[0].next;
    /* Original #1882 dictionary.TryGetValue StageID.ID, then Append next,
       previous.Contains before Append. Uses actual retained StageID list. */
    for(size_t j=0;j<next->count;j++){
       MarvelProductMissionMapItem*b=find(m,next->rows[j].id);if(!b)continue;
       if(a->next_count>=16)return false;a->next[a->next_count++]=b;++m->edges;
       bool exists=false;for(size_t k=0;k<b->previous_count;k++)if(b->previous[k]==a)exists=true;
       if(!exists){if(b->previous_count>=16)return false;b->previous[b->previous_count++]=a;}
    }
 }
 return true;
}
static bool setup(MarvelProductMissionMapItems*m,MarvelCookedBytes first){
 if(!m->ops->read_actual_host_save(m->ops->ctx,&m->host_save)||!m->host_save||m->host_save!=m->flow->save)return false;
 /* Source #1927 Index==0 completed true and unlocked; all other rows use
    real Save.IsStageUnlocked/IsStageCompleted in original order. */
 for(size_t i=0;i<m->count;i++){
    MarvelProductMissionMapItem*r=m->rows+i;bool unlocked=false;
    if(!r->stage->occurrence.row.index){r->completed=true;r->locked=false;if(!animation(m,r))return false;}
    else{
       if(!m->ops->read_actual_stage_unlocked(m->ops->ctx,m->host_save,r->stage,&unlocked))return false;
       r->locked=!unlocked;if(!animation(m,r)||!m->ops->read_actual_stage_completed(m->ops->ctx,m->host_save,r->stage,&r->completed))return false;
    }
    m->flow->items[i].locked=r->locked;++r->setup_visits;++m->setups;
 }
 MarvelCookedBytes last={0};
 if(!m->ops->read_actual_last_stage(m->ops->ctx,m->host_save,&last))return false;
 MarvelProductMissionMapItem*selected=find(m,last.size?last:first);if(!selected)return false;
 for(size_t i=0;selected->locked&&selected->previous_count;i++){if(i>=m->count)return false;selected=selected->previous[0];}
 m->flow->selected=(size_t)(selected-m->rows);return m->flow->selected<m->count;
}
static bool reset_map(void*u,MarvelFrontendFlow*f,MarvelCookedBytes first,bool(*info)(MarvelFrontendFlow*),bool(*sound)(MarvelFrontendFlow*,const char*,bool)){
 MarvelProductMissionMapItems*m=u;
 if(!reset_scope(m)||f!=m->flow||m->phase||!info||!sound)return fail(m);
 m->phase=1;
 if(!m->ops->reset_prefix(m->ops->ctx,m)||!construct_rows(m)||!m->ops->hide_actual_challenges_panel(m->ops->ctx))return fail(m);
 m->phase=2;if(!links(m))return fail(m);
 m->timer=15.f;
 if(!m->ops->set_actual_timer(m->ops->ctx,m->timer))return fail(m);
 m->phase=3;if(!setup(m,first))return fail(m);
 m->phase=4;
 if(!info(f)||!m->ops->set_actual_bg(m->ops->ctx,false)||!sound(f,"HeroAndMapSelectionMusic",true))return fail(m);
 m->phase=5;
 if(!m->ops->finish_actual_reset_tail(m->ops->ctx,m)||m->frontend->menu.state!=0)return fail(m);
 m->phase=0;m->reset=true;return true;
}
static bool direction(void*u,MarvelFrontendFlow*f,float x,float y,size_t*out){
 MarvelProductMissionMapItems*m=u;
 if(!out||!current_scope(m)||f!=m->flow||f->selected>=m->count||!isfinite(x)||!isfinite(y)||
    !m->ops->owns_actual_direction_visit(m->ops->ctx,m,x,y))return false;
 *out=SIZE_MAX;float norm=x*x+y*y;if(!(norm>0))return true;
 float inv=1.f/sqrtf(norm);x*=inv;y=-(y*inv);
 MarvelProductMissionMapItem*a=m->rows+f->selected;
 if(!a->selected)return false;
 float limit=0;
 /* Original #1906 PreviousStages then NextStages positions/3D length,
    and real dictionary iteration; no raw authored graph reconstruction. */
 for(unsigned pass=0;pass<2;pass++){
    MarvelProductMissionMapItem*const*list=pass?a->next:a->previous;size_t count=pass?a->next_count:a->previous_count;
    for(size_t j=0;j<count;j++){
       float p[3],q[3];if(!position(m,a->control,p)||!position(m,list[j]->control,q))return false;
       float dx=p[0]-q[0],dy=p[1]-q[1],dz=p[2]-q[2];limit=fmaxf(limit,sqrtf(dx*dx+dy*dy+dz*dz));
    }
 }
 limit+=5.f;float best=.5f;
 for(size_t j=0;j<m->count;j++){
    MarvelProductMissionMapItem*b=m->rows+j;if(b==a||b->locked)continue;
    float p[3],q[3];if(!position(m,b->control,p)||!position(m,a->control,q))return false;
    float dx=p[0]-q[0],dy=p[1]-q[1],len=sqrtf(dx*dx+dy*dy);
    if(len>limit||!(len>0))continue;
    float r=1.f/len;dx*=r;dy*=r;float dot=dx*x+dy*y;
    if(dot>best){best=dot;*out=j;}
 }
 return true;
}
bool marvel_product_mission_map_items_prepare(MarvelProductMissionMapItems*m,MarvelProductPostbootFrontend*f,MarvelFrontendFlow*flow,MarvelProductStageDataRuntime*d,const MarvelProductMissionMapItemOps*o){
 if(!m||m->prepared||m->failed||!f||!f->prepared||f->kind!=MARVEL_NY_NATIVE_MISSION_SELECT||f->info||
    !flow||flow->actual_mission_reset||flow->actual_mission_direction||flow->actual_mission_reset_ctx||!d||d!=f->binding->app->globals->stage_data_runtime||
    !marvel_product_stage_data_runtime_owns_loaded(d)||!o||!o->owns_actual_constructor||!o->reset_prefix||
    !o->owns_actual_stage_catalog_read||!o->read_selection_zone||!o->read_current_frame_rect||!o->read_actual_position||!o->owns_actual_direction_visit||!o->hide_actual_challenges_panel||
    !o->set_actual_timer||!o->read_actual_host_save||!o->read_actual_stage_unlocked||!o->read_actual_stage_completed||
    !o->read_actual_last_stage||!o->write_actual_node_animation||!o->set_actual_bg||!o->finish_actual_reset_tail)return false;
 *m=(MarvelProductMissionMapItems){.frontend=f,.flow=flow,.stage_data=d,.ops=o,.prepared=true};
 flow->actual_mission_reset=reset_map;flow->actual_mission_direction=direction;flow->actual_mission_reset_ctx=m;return root(m)||fail(m);
}

#include "marvel_prologue_camera_pass.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "render.h"
#include "pal.h"
#include <math.h>
#include <string.h>
/* Added narrow native backend state query; no source target or state is fabricated in the query. */
extern bool tmnxRenderOriginalCameraOpaqueState(const C3D_RenderTarget*);
static bool fail(MarvelPrologueCameraPass*p){if(p)p->failed=true;return false;}
static bool current_target(const C3D_RenderTarget*t){
 bool open=false;const C3D_RenderTarget*a=NULL,*b=NULL;
 return tmnxRenderOriginalFrameState(&open,&a,&b)&&open&&a==t;
}
static bool source(const MarvelPrologueCameraPass*p){
 if(!p||p->failed||!p->ops||!p->renderer||!p->life||!p->camera)return false;
 const MarvelProductBootRenderer*r=p->renderer;
 const MarvelPrologueSceneLifecycle*l=p->life;
 const MarvelProloguePhysicalCamera*c=p->camera;
 const MarvelPrologueSceneOwner*s=l->scene;
 const MarvelProductPrologueStageSource*g=l->stage;
 const MarvelProductPrologueLayer*a=l->layer;
 MarvelProductPostbootRegistrySnapshot snap={0};
 if(!r->prepared||r->failed||!r->ops||!r->boot||!r->generation||!r->outer_live||!r->outer_lock||
 r->worker_live||!r->in_frame||!r->render_current||r->original_custom_pass||
 r->owner_thread!=SDL_ThreadID()||!r->outer_visit||r->outer_visit!=p->outer||!r->context_target||
 !r->ops->owns_actual_epoch(r->ops->ctx,r->generation,r->engine)||
 !marvel_product_boot_renderer_read_postboot(r,&snap)||!snap.loaded||snap.source.worker||
 snap.source.worker_alive||snap.source.editor||snap.kind!=MARVEL_NY_NATIVE_PROLOGUE_STAGE||
 !g||!g->prepared||!g->constructed||!g->initialized||!g->reset||g->failed||g->phase||g->uninitialized||
 g->registry!=r->postboot_registry||!g->info||g->info!=g->registry->current||
 g->info->object!=snap.source.actual_source_object||g->info->context!=snap.source.context||
 g->info->ticket!=snap.source.ticket||r->frame_context!=snap.source.context||
 !l->prepared||!l->read_complete||!l->loaded||!l->initialized||l->phase||l->failed||
 l->initializing||l->resetting||l->reset_round!=2||
 !s||!s->constructed||s->constructing||s->failed||s->diagnostic||s->stage_owner!=g||
 !s->scene||!s->open||!s->open->common||s->open->common->active!=s->scene||
 s->context!=snap.source.context||s->ticket!=snap.source.ticket||!s->scene_id||
 !s->ops||!s->ops->owns_scene_allocation(s->ops->ctx,s,s->scene,s->source_lifetime,s->native_lifetime)||
 !a||a!=s->layer||a->stage_owner!=g||a->diagnostic||a->failed||!a->serialized||!a->registered||
 !a->initialized||a->scene!=s->scene||a->context!=s->context||a->stage_ticket!=s->ticket||
 a->scene_id!=s->scene_id||c->layer!=a||!c->constructed||!c->appended||!c->initialized||c->failed||
 !c->data||!c->data->member||!c->data->incarnation||!c->native.obj.active||!c->native.obj.initialized||
 c->native.obj.disposed||c->native.obj.index<0||c->native.obj.index>=s->scene->objectCount||
 s->scene->objects[c->native.obj.index]!=&c->native.obj||s->scene->camera!=&c->motion_native)return false;
 /* One actual source camera in this narrow pass; no list rewrite or current-camera getter from Init scope. */
 const MarvelPrologueSceneList*list=s->collections+MPS_GAME_CAMERAS;
 return list->identity&&list->count==1&&list->capacity>=1&&list->rows&&
 list->element_size==sizeof(MarvelProloguePhysicalCamera*)&&
 ((MarvelProloguePhysicalCamera*const*)list->rows)[0]==c&&
 s->ops->owns_collection(s->ops->ctx,s,MPS_GAME_CAMERAS,list,list->identity);
}
static bool visit(MarvelPrologueCameraPass*p,MarvelPrologueCameraPassVisit v,uint64_t id){
 return source(p)&&id&&id>p->visit&&p->ops->owns_visit(p->ops->ctx,p,v,id);
}
static bool projection(float w,float h,float p[16]){
 if(!isfinite(w)||!isfinite(h)||w<1||h<1||w>1024||h>1024||floorf(w)!=w||floorf(h)!=h)return false;
 const float q[16]={(float)(2.0/(double)w),0,0,0,0,(float)(-2.0/(double)h),0,0,0,0,1,0,-1,1,0,1};
 memcpy(p,q,sizeof q);return true; /* FNA #1836, then source #12947 Z-flip */
}
static bool actual_target(const MarvelPrologueCameraPass*p){
 return p&&p->target&&p->target_identity&&p->width&&p->height&&
 p->target!=p->renderer->context_target&&p->target!=p->renderer->post&&p->target!=p->renderer->display&&
 p->target!=p->renderer->custom_output&&p->target->depth&&p->target->frameBuf.colorBuf&&
 p->target->logicalW==(int)p->width&&p->target->logicalH==(int)p->height&&
 p->ops->owns_target(p->ops->ctx,p);
}
bool marvel_prologue_camera_pass_start(MarvelPrologueCameraPass*p,const MarvelPrologueCameraPassOps*o,
 MarvelProductBootRenderer*r,MarvelPrologueSceneLifecycle*l,MarvelProloguePhysicalCamera*c,uint64_t id){
 if(!p||p->failed||!o||!o->owns_visit||!o->read_start_arguments||!o->read_saved_renderer||
 !o->store_target||!o->store_viewport||!o->store_projection||!o->owns_target||!o->read_basis||
 !o->publish_world||!o->owns_world||!o->publish_end||!o->read_item||!o->owns_item||
 !o->owns_restore||!o->publish_restore||!o->owns_dispose||!o->clear_target||!r||!l||!c||
 (p->phase!=MPCP_EMPTY&&p->phase!=MPCP_PARENT_RESTORED))return false;
 if(p->phase==MPCP_EMPTY){
  if(p->ops||p->target||p->visit||p->outer)return false;
  p->ops=o;p->renderer=r;p->life=l;p->camera=c;
 }else if(p->ops!=o||p->renderer!=r||p->life!=l||p->camera!=c||p->outer>=r->outer_visit)return false;
 p->outer=r->outer_visit;
 if(!visit(p,MPCP_START_RENDER,id)||!marvel_product_boot_renderer_owns_current_draw(r,l->scene->context))return fail(p);
 unsigned index=UINT_MAX,count=0,max=0,arg=UINT_MAX;
 MarvelPrologueRendererSaved saved={0};
 if(!o->read_start_arguments(o->ctx,p,&index,&count,&max,&arg)||index||count!=1||!max||max!=(unsigned)r->settings.max_players||arg!=max||
 !o->read_saved_renderer(o->ctx,p,&saved)||saved.target!=r->context_target||
 saved.viewport_w<=0||saved.viewport_h<=0||!current_target(saved.target))return fail(p);
 p->saved=saved;
 /* #12947 reaches size/zoom; this narrow real one-camera path supports actual zoom1 and exact integer extent only.
    When the original requires resize later, fail closed rather than delete/rebind an unretired source target. */
 float w=c->motion.width/c->motion.zoom,h=c->motion.height/c->motion.zoom,pr[16];
 if(c->motion.zoom!=1.f||!projection(w,h,pr))return fail(p);
 if(!p->target){
  p->width=(unsigned)w;p->height=(unsigned)h;
  p->target=C3D_RenderTargetCreate((int)p->width,(int)p->height,GPU_RB_RGBA8,0);
  if(!p->target||!o->store_target(o->ctx,p,p->target,&p->target_identity)||!p->target_identity||
     !o->store_viewport(o->ctx,p,0,0,(int)p->width,(int)p->height)||
     !o->store_projection(o->ctx,p,pr)||memcmp(c->render_projection,pr,sizeof pr))return fail(p);
 }else if(p->width!=(unsigned)w||p->height!=(unsigned)h||memcmp(c->render_projection,pr,sizeof pr))return fail(p);
 if(!actual_target(p))return fail(p);
 p->visit=id;p->phase=MPCP_TARGET_READY;return true;
}
bool marvel_prologue_camera_pass_begin(MarvelPrologueCameraPass*p,uint64_t id){
 if(!p||p->phase!=MPCP_TARGET_READY||!visit(p,MPCP_BEGIN_WORLD,id)||!actual_target(p)||
 !current_target(p->saved.target))return fail(p);
 MarvelPrologueRendererBasis b={0};
 MarvelProloguePhysicalCamera*c=p->camera;MarvelPrologueSceneOwner*s=p->life->scene;
 if(!p->ops->read_basis(p->ops->ctx,p,&b)||b.editor||b.forced_sampler||!b.actual_simple_effect||
 b.angle||!isfinite(b.position_x)||!isfinite(b.position_y)||!isfinite(c->native.obj.pos.x)||
 !isfinite(c->native.obj.pos.y)||c->native.obj.pos.x!=c->motion.position.x||c->native.obj.pos.y!=c->motion.position.y)return fail(p);
 /* #13228 Begin(-floor(Position2D), viewport,1,true) and #15541 unit-scale actual matrix. */
 const float hx=(float)p->width/2.f,hy=(float)p->height/2.f;
 const float px=-floorf(c->native.obj.pos.x),py=-floorf(c->native.obj.pos.y);
 const float sx=b.position_x+px,sy=b.position_y+py;
 const float nx=sx+hx,ny=sy+hy;
 if(!isfinite(nx)||!isfinite(ny))return fail(p);
 const float tx=(float)trunc((double)nx)-hx,ty=(float)trunc((double)ny)-hy;
 const float ox=s->offset_x+c->shake_offset[0],oy=s->offset_y+c->shake_offset[1];
 if(!isfinite(tx)||!isfinite(ty)||floorf(tx)!=tx||floorf(ty)!=ty||!isfinite(ox)||!isfinite(oy))return fail(p);
 p->view=(MarvelPrologueStaticCameraDraw){.scene=s->scene,.camera=c,.target=p->target,.context=s->context,
  .scene_identity=s->scene_id,.camera_identity=c->data->incarnation,.outer=p->outer,.visit=id,
  .width=p->width,.height=p->height,.viewport_width=p->width,.viewport_height=p->height,.offset_x=ox,.offset_y=oy,
  .source_world={1,0,0,0,0,1,0,0,0,0,1,0,tx,ty,0,1}};
 memcpy(p->view.source_projection,c->render_projection,sizeof p->view.source_projection);
 /* Actual renderer End/SetRenderTarget then Begin physical scope; never FrameBegin/Present inside this owner. */
 C2D_Flush();palEnd();C2D_SceneBegin(p->target);C2D_Prepare();
 C2D_TargetClear(p->target,C2D_Color32(s->background_color[0],s->background_color[1],s->background_color[2],s->background_color[3]));
 C3D_AlphaTest(false,GPU_ALWAYS,0);C3D_DepthTest(true,GPU_GEQUAL,GPU_WRITE_ALL);
 C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
 p->visit=id;p->phase=MPCP_WORLD_OPEN;
 return (p->ops->publish_world(p->ops->ctx,p,&p->view,s->background_color)&&
 p->ops->owns_world(p->ops->ctx,p)&&tmnxRenderOriginalCameraOpaqueState(p->target))||fail(p);
}
static bool item(const MarvelPrologueCameraPass*p,const MarvelProloguePhysicalTexture*t,MarvelPrologueRenderListItem*i){
 return p&&p->phase==MPCP_WORLD_OPEN&&source(p)&&actual_target(p)&&p->ops->owns_world(p->ops->ctx,p)&&
 tmnxRenderOriginalCameraOpaqueState(p->target)&&t&&t->layer==p->life->layer&&
 p->ops->read_item(p->ops->ctx,p,t,i)&&i->normal&&i->actor==t&&i->visit&&
 p->ops->owns_item(p->ops->ctx,p,i);
}
bool marvel_prologue_camera_pass_static_view(void*u,const MarvelProloguePhysicalTexture*t,MarvelPrologueStaticCameraDraw*out){
 MarvelPrologueCameraPass*p=u;MarvelPrologueRenderListItem i={0};
 if(!out||!item(p,t,&i))return false;
 *out=p->view;out->visit=i.visit;out->has_forced_tint=i.has_forced_tint;memcpy(out->forced_tint,i.forced_tint,4);return true;
}
bool marvel_prologue_camera_pass_owns_static(void*u,const MarvelProloguePhysicalTexture*t,const MarvelPrologueStaticCameraDraw*v,float priority){
 MarvelPrologueCameraPass*p=u;MarvelPrologueStaticCameraDraw a={0};MarvelPrologueRenderListItem i={0};
 if(!v||!item(p,t,&i)||i.priority!=priority||!marvel_prologue_camera_pass_static_view(p,t,&a)||i.visit!=a.visit||
 i.has_forced_tint!=a.has_forced_tint||memcmp(i.forced_tint,a.forced_tint,4))return false;
 return a.scene==v->scene&&a.camera==v->camera&&a.target==v->target&&a.context==v->context&&
 a.scene_identity==v->scene_identity&&a.camera_identity==v->camera_identity&&a.outer==v->outer&&a.visit==v->visit&&
 a.width==v->width&&a.height==v->height&&a.viewport_x==v->viewport_x&&a.viewport_y==v->viewport_y&&
 a.viewport_width==v->viewport_width&&a.viewport_height==v->viewport_height&&a.offset_x==v->offset_x&&a.offset_y==v->offset_y&&
 !memcmp(a.source_world,v->source_world,sizeof a.source_world)&&!memcmp(a.source_projection,v->source_projection,sizeof a.source_projection)&&
 a.has_forced_tint==v->has_forced_tint&&!memcmp(a.forced_tint,v->forced_tint,4);
}
bool marvel_prologue_camera_pass_end(MarvelPrologueCameraPass*p,uint64_t id){
 if(!p||p->phase!=MPCP_WORLD_OPEN||!visit(p,MPCP_END_WORLD,id)||!actual_target(p)||!current_target(p->target))return fail(p);
 C2D_Flush();palEnd();
 if(!p->ops->publish_end(p->ops->ctx,p)||!current_target(p->target)||p->world_ends==UINT64_MAX)return fail(p);
 ++p->world_ends;p->visit=id;p->phase=MPCP_WORLD_ENDED;return true;
 /* Original End(false) leaves camera target bound. No premature parent restore or frame completion. */
}
bool marvel_prologue_camera_pass_restore(MarvelPrologueCameraPass*p,uint64_t id){
 if(!p||p->phase!=MPCP_WORLD_ENDED||!visit(p,MPCP_RESTORE_PARENT,id)||!actual_target(p)||
 !p->ops->owns_restore(p->ops->ctx,p)||p->saved.target!=p->renderer->context_target)return fail(p);
 /* Actual #13228 later SetRenderTarget(saved target, saved projection), after real HUD/overlay/wipe source work.
    Renderer.Begin(clear,saved viewport,MainShader), Scene base/under-game draw and camera-target sampling are separate. */
 C2D_Flush();palEnd();C2D_SceneBegin(p->saved.target);
 if(!p->ops->publish_restore(p->ops->ctx,p,&p->saved)||
 !marvel_product_boot_renderer_owns_current_draw(p->renderer,p->life->scene->context))return fail(p);
 p->visit=id;p->phase=MPCP_PARENT_RESTORED;return true;
}
bool marvel_prologue_camera_pass_dispose(MarvelPrologueCameraPass*p,uint64_t id,uint64_t frame){
 if(!p||p->failed||p->phase!=MPCP_PARENT_RESTORED||!p->target||!p->target_identity||!id||id<=p->visit||!frame)return false;
 MarvelProductBootRenderer*r=p->renderer;
 bool open;const C3D_RenderTarget*a,*b;
 if(!r||!r->worker_live||r->worker_thread!=SDL_ThreadID()||r->in_frame||r->outer_lock||
 r->completed_context!=p->view.context||r->completed_frame!=frame||
 !tmnxRenderOriginalFrameState(&open,&a,&b)||open||!p->ops->owns_dispose(p->ops->ctx,p,frame)||
 !p->ops->owns_visit(p->ops->ctx,p,MPCP_DISPOSE_TARGET,id))return fail(p);
 C3D_RenderTargetDelete(p->target); /* actual #12940 Dispose, then source null setter */
 p->target=NULL;p->target_identity=0;
 if(!p->ops->clear_target(p->ops->ctx,p))return fail(p);
 p->visit=id;p->phase=MPCP_RETIRED;return true;
}
#endif

#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
extern bool tmnxRenderOriginalCameraCompositeState(const C3D_RenderTarget*);
extern bool tmnxRenderOriginalCameraComposite(const C3D_RenderTarget*,C3D_RenderTarget*,int,int,unsigned,unsigned);
static bool parent_basis_projection(const MarvelPrologueRendererSaved*s){
 if(!s->target||s->viewport_x||s->viewport_y||s->viewport_w!=s->target->logicalW||
 s->viewport_h!=s->target->logicalH)return false;
 float q[16];
 if(!projection((float)s->viewport_w,(float)s->viewport_h,q))return false;
 /* Parent projection actual source depth is immaterial to depth-disabled pass;
    require the exact XY orthographic transform, accept either source Z sign. */
 if(s->projection[10]==-1.f)q[10]=-1.f;
 return !memcmp(q,s->projection,sizeof q);
}
bool marvel_prologue_camera_parent_begin(MarvelPrologueCameraPass*p,MarvelPrologueCameraComposite*b,
 const MarvelPrologueCameraCompositeOps*o,uint64_t id){
 if(!p||!b||!o||!o->read_main_basis||!o->publish_parent_begin||!o->owns_parent_begin||
 !o->read_copy||!o->owns_copy||p->phase!=MPCP_PARENT_RESTORED||
 !visit(p,MPCP_BEGIN_PARENT,id)||!actual_target(p)||!current_target(p->saved.target)||
 !parent_basis_projection(&p->saved)||b->outer>=p->outer||
 (b->outer&&(!b->copy_visit||b->copy_visit<=b->begin_visit)))return fail(p);
 MarvelPrologueRendererBasis r={0};
 const void*shader=NULL,*data=NULL;
 if(!o->read_main_basis(o->ctx,p,&r,&shader,&data)||!shader||!data||
 r.editor||r.forced_sampler||!r.actual_simple_effect||r.angle||
 !isfinite(r.position_x)||!isfinite(r.position_y)||p->camera->motion.zoom!=1.f)return fail(p);
 const float hx=(float)p->saved.viewport_w/2.f,hy=(float)p->saved.viewport_h/2.f;
 const float nx=r.position_x+hx,ny=r.position_y+hy;
 if(!isfinite(nx)||!isfinite(ny))return fail(p);
 const float tx=(float)trunc((double)nx)-hx,ty=(float)trunc((double)ny)-hy;
 if(!isfinite(tx)||!isfinite(ty)||floorf(tx)!=tx||floorf(ty)!=ty)return fail(p);
 *b=(MarvelPrologueCameraComposite){.outer=p->outer,.begin_visit=id,.main_shader=shader,.main_data=data,
  .world={1,0,0,0,0,1,0,0,0,0,1,0,tx,ty,0,1}};
 memcpy(b->projection,p->saved.projection,sizeof b->projection);
 C2D_Flush();palEnd();C2D_Prepare();
 C2D_TargetClear(p->saved.target,C2D_Color32(p->saved.clear_color[0],p->saved.clear_color[1],
 p->saved.clear_color[2],p->saved.clear_color[3]));
 C3D_AlphaTest(false,GPU_ALWAYS,0);C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_COLOR);
 C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
 p->visit=id;
 return (o->publish_parent_begin(o->ctx,p,b)&&o->owns_parent_begin(o->ctx,p,b)&&
 tmnxRenderOriginalCameraCompositeState(p->saved.target))||fail(p);
}
static bool allwhite(const uint8_t c[4]){return c[0]==255&&c[1]==255&&c[2]==255&&c[3]==255;}
bool marvel_prologue_camera_parent_copy(MarvelPrologueCameraPass*p,MarvelPrologueCameraComposite*b,
 const MarvelPrologueCameraCompositeOps*o,uint64_t id){
 if(!p||!b||!o||!o->owns_parent_begin||!o->read_copy||!o->owns_copy||
 p->phase!=MPCP_PARENT_RESTORED||!visit(p,MPCP_COPY_CAMERA,id)||!actual_target(p)||
 b->outer!=p->outer||b->begin_visit!=p->visit||b->copy_visit||
 !o->owns_parent_begin(o->ctx,p,b)||!current_target(p->saved.target))return fail(p);
 MarvelPrologueCameraCompositeRead v={0};
 if(!o->read_copy(o->ctx,p,b,&v)||v.main_shader!=b->main_shader||v.main_data!=b->main_data||
 v.source!=p->target||v.destination!=p->saved.target||v.camera_index!=0||v.editor||v.forced_sampler||
 !v.point_clamp||!v.source_simple||v.depth||v.total_scale!=1.f||v.offset_x||v.offset_y||
 !allwhite(v.diffuse)||(v.has_forced_tint&&!allwhite(v.forced_tint))||
 v.view_w!=(int)p->width||v.view_h!=(int)p->height||
 memcmp(v.world,b->world,sizeof b->world)||memcmp(v.projection,b->projection,sizeof b->projection)||
 !o->owns_copy(o->ctx,p,b,&v))return fail(p);
 /* Unit total-scale, integer source Rectangle operands, zero Offset:
    source Math.Round midpoint-even is identity here; then actual world translation. */
 if(v.view_x< -8388608||v.view_x>8388608||v.view_y< -8388608||v.view_y>8388608||
 fabsf(b->world[12])>8388608.f||fabsf(b->world[13])>8388608.f)return fail(p);
 const float x=(float)v.view_x+b->world[12],y=(float)v.view_y+b->world[13];
 if(floorf(x)!=x||floorf(y)!=y)return fail(p);
 C2D_Flush();palEnd(); /* same actual SpriteBatch ordering, before source target sampling */
 if(!tmnxRenderOriginalCameraComposite(p->target,p->saved.target,(int)x,(int)y,p->width,p->height)||
 !source(p)||!actual_target(p)||!o->owns_copy(o->ctx,p,b,&v))return fail(p);
 p->visit=id;b->copy_visit=id;return true;
 /* Deliberately leaves actual parent Begin open for original End then HUD/wipe composition.
    This is no completed frame or next-context receipt. */
}
#endif

#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
static bool output_view(const MarvelPrologueCameraPass*p,MarvelPrologueCameraOutputKind k,const C3D_RenderTarget**out){
 if(!source(p)||!out||(k!=MPCO_HUD&&k!=MPCO_WIPE))return false;
 const MarvelPrologueSceneLifecycleOps*o=p->life->ops;
 MarvelPrologueSceneStaticViews a={0};const void*t=NULL;
 if(!o||!o->read_static_views||!o->read_view_target||!o->owns_view_target||
 !o->read_static_views(o->ctx,k==MPCO_HUD?MPSL_HUD_VIEWS:MPSL_WIPE_VIEWS,&a)||
 !a.array||a.count!=(size_t)p->renderer->settings.max_players+1u||!a.count||
 !o->read_view_target(o->ctx,&a,0,&t)||!t||!o->owns_view_target(o->ctx,&a,0,t))return false;
 const C3D_RenderTarget*q=t;
 if(q==p->target||q==p->saved.target||q==p->renderer->post||q==p->renderer->display||
 q==p->renderer->custom_output||!q->frameBuf.colorBuf||!q->depth||
 q->logicalW!=(int)p->width||q->logicalH!=(int)p->height||
 q->frameBuf.width!=p->width||q->frameBuf.height!=p->height)return false;
 *out=q;return true;
}
bool marvel_prologue_camera_output_begin(MarvelPrologueCameraPass*p,MarvelPrologueCameraOverlayOutput*v,
 const MarvelPrologueCameraComposite*w,const MarvelPrologueCameraOverlayOutputOps*o,MarvelPrologueCameraOutputKind k,uint64_t id){
 if(!p||!v||!w||!o||!o->read_basis||!o->publish_begin||!o->owns_begin||!o->read_copy||
 !o->owns_copy||!o->read_wipe_mask||!o->owns_wipe_mask||(k!=MPCO_HUD&&k!=MPCO_WIPE)||
 p->phase!=MPCP_PARENT_RESTORED||!visit(p,k==MPCO_HUD?MPCP_BEGIN_HUD_OUTPUT:MPCP_BEGIN_WIPE_OUTPUT,id)||
 !actual_target(p)||!current_target(p->saved.target)||w->outer!=p->outer||!w->copy_visit||
 !parent_basis_projection(&p->saved))return fail(p);
 if(k==MPCO_HUD){
  if(v->outer>=p->outer||w->copy_visit!=p->visit||
   (v->outer&&(!v->copy[0]||!v->wipe_checked||(v->alpha_mask&&!v->copy[1]))))return fail(p);
  *v=(MarvelPrologueCameraOverlayOutput){.ops=o,.world=w,.outer=p->outer,.world_copy=w->copy_visit};
 }else if(v->ops!=o||v->world!=w||v->outer!=p->outer||v->world_copy!=w->copy_visit||
 !v->copy[0]||!v->wipe_checked||!v->alpha_mask||v->wipe_visit!=p->visit||
 !o->owns_wipe_mask(o->ctx,p,v->alpha_mask)||v->begin[1])return fail(p);
 const C3D_RenderTarget*t=NULL;MarvelPrologueRendererBasis b={0};const void*shader=NULL,*data=NULL;
 if(!output_view(p,k,&t)||!o->read_basis(o->ctx,p,k,&b,&shader,&data)||!shader||!data||
 b.editor||b.forced_sampler||!b.actual_simple_effect||b.angle||
 !isfinite(b.position_x)||!isfinite(b.position_y)||p->camera->motion.zoom!=1.f)return fail(p);
 const float hx=(float)p->saved.viewport_w/2.f,hy=(float)p->saved.viewport_h/2.f;
 const float nx=b.position_x+hx,ny=b.position_y+hy;
 if(!isfinite(nx)||!isfinite(ny))return fail(p);
 const float tx=(float)trunc((double)nx)-hx,ty=(float)trunc((double)ny)-hy;
 if(!isfinite(tx)||!isfinite(ty)||floorf(tx)!=tx||floorf(ty)!=ty)return fail(p);
 const float mat[16]={1,0,0,0,0,1,0,0,0,0,1,0,tx,ty,0,1};
 memcpy(v->matrix[k],mat,sizeof mat);v->shader[k]=shader;v->data[k]=data;v->begin[k]=id;
 /* Actual original End then Begin(false,...): retain same parent pixels, do not clear. */
 C2D_Flush();palEnd();C2D_Prepare();
 C3D_AlphaTest(false,GPU_ALWAYS,0);C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_COLOR);
 C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
 p->visit=id;
 return (o->publish_begin(o->ctx,p,v,k)&&o->owns_begin(o->ctx,p,v,k)&&
 tmnxRenderOriginalCameraCompositeState(p->saved.target))||fail(p);
}
bool marvel_prologue_camera_output_copy(MarvelPrologueCameraPass*p,MarvelPrologueCameraOverlayOutput*v,
 MarvelPrologueCameraOutputKind k,uint64_t id){
 if(!p||!v||!v->ops||!v->world||(k!=MPCO_HUD&&k!=MPCO_WIPE)||
 p->phase!=MPCP_PARENT_RESTORED||!visit(p,k==MPCO_HUD?MPCP_COPY_HUD_OUTPUT:MPCP_COPY_WIPE_OUTPUT,id)||
 !actual_target(p)||v->outer!=p->outer||v->world_copy!=v->world->copy_visit||
 !v->begin[k]||v->begin[k]!=p->visit||v->copy[k]||
 !v->ops->owns_begin(v->ops->ctx,p,v,k)||!current_target(p->saved.target))return fail(p);
 if(k==MPCO_WIPE&&(!v->wipe_checked||!v->alpha_mask||
 !v->ops->owns_wipe_mask(v->ops->ctx,p,v->alpha_mask)))return fail(p);
 const C3D_RenderTarget*t=NULL;MarvelPrologueCameraCompositeRead q={0};
 if(!output_view(p,k,&t)||!v->ops->read_copy(v->ops->ctx,p,v,k,&q)||
 q.main_shader!=v->shader[k]||q.main_data!=v->data[k]||q.source!=t||
 q.destination!=p->saved.target||q.camera_index||q.editor||q.forced_sampler||
 !q.point_clamp||!q.source_simple||q.depth||q.total_scale!=1.f||q.offset_x||q.offset_y||
 !allwhite(q.diffuse)||(q.has_forced_tint&&!allwhite(q.forced_tint))||
 q.view_w!=(int)p->width||q.view_h!=(int)p->height||
 memcmp(q.world,v->matrix[k],sizeof q.world)||memcmp(q.projection,p->saved.projection,sizeof q.projection)||
 !v->ops->owns_copy(v->ops->ctx,p,v,k,&q))return fail(p);
 if(q.view_x< -8388608||q.view_x>8388608||q.view_y< -8388608||q.view_y>8388608||
 fabsf(v->matrix[k][12])>8388608.f||fabsf(v->matrix[k][13])>8388608.f)return fail(p);
 /* Original HUD/Wipe destination (RenderView.w+TotalScale-1)/TotalScale:
    supported exact TotalScale=1 makes it same integral source extent. */
 const float x=(float)q.view_x+v->matrix[k][12],y=(float)q.view_y+v->matrix[k][13];
 if(floorf(x)!=x||floorf(y)!=y)return fail(p);
 C2D_Flush();palEnd();
 if(!tmnxRenderOriginalCameraComposite(t,p->saved.target,(int)x,(int)y,p->width,p->height)||
 !source(p)||!actual_target(p)||!output_view(p,k,&t)||t!=q.source||
 !v->ops->owns_copy(v->ops->ctx,p,v,k,&q))return fail(p);
 p->visit=id;v->copy[k]=id;return true;
}
bool marvel_prologue_camera_output_wipe_branch(MarvelPrologueCameraPass*p,MarvelPrologueCameraOverlayOutput*v,
 uint64_t id,bool*has){
 if(!p||!v||!has||!v->ops||v->outer!=p->outer||!v->copy[0]||v->copy[0]!=p->visit||
 v->wipe_checked||!visit(p,MPCP_CHECK_WIPE_OUTPUT,id)||!current_target(p->saved.target))return fail(p);
 const void*mask=NULL;
 if(!v->ops->read_wipe_mask(v->ops->ctx,p,&mask)||!v->ops->owns_wipe_mask(v->ops->ctx,p,mask))return fail(p);
 v->alpha_mask=mask;v->wipe_visit=id;v->wipe_checked=true;p->visit=id;*has=mask!=NULL;
 return true; /* caller follows actual branch, then later RenderCameraGrid / global HUD */
}
#endif

#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
static bool list_source(const MarvelPrologueRenderList*r){
 return r&&r->prepared&&!r->failed&&r->ops&&r->camera&&r->playfield&&r->source_list&&r->monitor&&r->items&&r->capacity&&
 source(r->camera)&&r->camera->phase==MPCP_WORLD_OPEN&&r->camera->life->playfield==r->playfield&&
 r->camera->life->scene->playfield==r->playfield&&r->playfield->initialized&&!r->playfield->failed&&
 r->playfield->scene==r->camera->life->scene->scene&&r->playfield->stage_owner==r->camera->life->stage&&
 r->playfield->context==r->camera->life->scene->context&&r->playfield->ticket==r->camera->life->scene->ticket&&
 r->playfield->scene_id==r->camera->life->scene->scene_id&&r->playfield->layers[2]==r->camera->life->layer->gameobject_layer&&
 r->ops->owns_list(r->ops->ctx,r)&&r->ops->owns_render(r->ops->ctx,r);
}
bool marvel_prologue_render_list_prepare(MarvelPrologueRenderList*r,const MarvelPrologueRenderListOps*o,
 MarvelPrologueCameraPass*p,MarvelProloguePlayfieldRuntime*f,const void*list,SDL_mutex*monitor,
 MarvelPrologueRenderListEntry*items,size_t cap){
 if(!r||r->prepared||!o||!p||!f||!list||!monitor||!items||!cap||
 !o->owns_list||!o->owns_render||!o->playfield_prefix||!o->layer_hidden||!o->begin_layer||!o->layer_tint||!o->open_layer_enumerator||!o->end_layer||
 !o->actor_gate||!o->begin_children||!o->next_child||!o->end_children||!o->owns_sublayer||
 !o->tile_identity||!o->read_is3d||!o->read_can_flat||!o->read_priority||!o->read_shadow_priority||
 !o->read_render_editor||!o->read_shadow_state||!o->set_tint||!o->read_shadows||!o->render_entry||!o->collision_tint||!o->collision_render)return false;
 *r=(MarvelPrologueRenderList){.ops=o,.camera=p,.playfield=f,.source_list=list,.monitor=monitor,.items=items,.capacity=cap,.prepared=true};
 if(!o->owns_list(o->ctx,r)){r->failed=true;return false;}return true;
}
static bool append_entry(MarvelPrologueRenderList*r,MarvelPrologueRenderListEntry v){
 if(!list_source(r)||!r->locked||r->visit!=MPRL_COLLECT||r->used>=r->capacity||!isfinite(v.priority))return false;
 v.insertion=r->used;r->items[r->used++]=v;r->refresh=true;return true;
}
static bool add_sublayer(MarvelPrologueRenderList*r,const void*sub,uint64_t id,const MarvelPrologueLayerItem*row,
 const MarvelPrologueSceneObjectRef*ref,bool tinted,const uint8_t tint[4]){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;
 if(!sub||!id||!o->owns_sublayer(u,r,sub,id))return false;
 MarvelPrologueRenderListEntry v={.sublayer=sub,.incarnation=id,.has_forced_tint=tinted,.primary=row!=NULL};
 if(row){if(!ref||ref->object!=sub||ref->incarnation!=id)return false;v.row=*row;v.actor=*ref;}
 memcpy(v.forced_tint,tint,4);
 bool is3d,flat;
 /* Original #16372 Get_Is3D -> if true CanRenderFlat -> if true flat priority/Add,
    then normal priority/Add, preserving insertion order. */
 if(!o->read_is3d(u,r,&is3d))return false;
 if(is3d){if(!o->read_can_flat(u,r,sub,&flat))return false;
  if(flat){v.type=1;if(!o->read_priority(u,r,sub,true,&v.priority)||!append_entry(r,v))return false;}}
 v.type=0;
 return o->read_priority(u,r,sub,false,&v.priority)&&append_entry(r,v)&&o->owns_sublayer(u,r,sub,id);
}
static bool owns_go_list(const MarvelPrologueSceneOwner*s,const MarvelPrologueSceneList*a){
 return a&&a==s->collections+MPS_GO_LIST&&a->identity&&a->rows&&a->count<=a->capacity&&
 a->element_size==sizeof(MarvelPrologueLayerItem)&&s->ops->owns_collection(s->ops->ctx,s,MPS_GO_LIST,a,a->identity);
}
static bool registered_actor(const MarvelPrologueSceneOwner*s,const MarvelPrologueSceneObjectRef*a){
 const MarvelPrologueSceneList*l=s->collections+MPS_REGISTRY;
 if(!l->identity||!l->rows||l->count>l->capacity||l->element_size!=sizeof(MarvelPrologueSceneRegistryEntry)||
 !s->ops->owns_collection(s->ops->ctx,s,MPS_REGISTRY,l,l->identity))return false;
 const MarvelPrologueSceneRegistryEntry*q=l->rows;unsigned matches=0;
 for(size_t i=0;i<l->count;i++)if(q[i].object==a->object&&q[i].native==a->native&&q[i].incarnation==a->incarnation)++matches;
 return matches==1;
}
static bool actor_children(MarvelPrologueRenderList*r,const MarvelPrologueSceneObjectRef*a,bool tinted,const uint8_t tint[4]){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;const void*it=NULL;
 if(!o->begin_children(u,r,a,&it))return false;
 if(!it)return true; /* original actual null SubLayers getter */
 bool ok=true;
 for(;;){const void*item=NULL;uint64_t id=0;bool has=false;
  if(!o->next_child(u,r,it,&item,&id,&has)){ok=false;break;}
  if(!has){if(item||id)ok=false;break;}
  if(!add_sublayer(r,item,id,NULL,NULL,tinted,tint)){ok=false;break;}
 }
 return o->end_children(u,r,it)&&ok;
}
static bool collect_gameobjects(MarvelPrologueRenderList*r,bool tinted,const uint8_t tint[4]){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;const MarvelPrologueSceneOwner*s=r->camera->life->scene;
 const MarvelPrologueSceneList*a=s->collections+MPS_GO_LIST;
 if(!owns_go_list(s,a))return false;
 const size_t count=a->count;const void*rows=a->rows;const uint64_t generation=a->identity;
 for(size_t i=0;i<count;i++){
  if(!owns_go_list(s,a)||a->count!=count||a->rows!=rows||a->identity!=generation)return false;
  const MarvelPrologueLayerItem row=((const MarvelPrologueLayerItem*)rows)[i];
  MarvelPrologueSceneObjectRef ref={0};
  if(!row.data||!row.incarnation||!s->ops->read_item_source(s->ops->ctx,s,&row,&ref)||
   !ref.object||ref.incarnation!=row.incarnation||ref.native!=row.body||
   !s->ops->owns_source_object(s->ops->ctx,s,&ref))return false;
  bool active,initialized,allow;
  /* Actual #16458 order, short circuit before getter of next predicate. No Visible test. */
  if(!o->actor_gate(u,r,&row,&ref,0,&active)||(row.body&&active!=row.body->active))return false;
  if(!active)continue;
  if(!o->actor_gate(u,r,&row,&ref,1,&initialized)||(row.body&&initialized!=row.body->initialized))return false;
  if(!initialized)continue;
  if(!o->actor_gate(u,r,&row,&ref,2,&allow))return false;
  if(!allow)continue;
  const Scene*actual=NULL;
  if(!s->ops->read_source_scene(s->ops->ctx,&ref,&actual)||actual!=s->scene||!registered_actor(s,&ref)||
    !add_sublayer(r,ref.object,ref.incarnation,&row,&ref,tinted,tint)||
    !actor_children(r,&ref,tinted,tint))return false;
 }
 return owns_go_list(s,a)&&a->count==count&&a->rows==rows&&a->identity==generation;
}
static bool add_layer(MarvelPrologueRenderList*r,unsigned index){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;const void*l=r->playfield->layers[index];bool hidden,force;
 if(!l||!o->layer_hidden(u,r,l,false,&hidden))return false;
 if(hidden)return true;
 if(!o->layer_hidden(u,r,l,true,&force))return false;
 if(force)return true;
 const void*enumerable=NULL,*iter=NULL;bool tinted=false;uint8_t tint[4]={0};
 if(!o->begin_layer(u,r,l,&enumerable)||!enumerable||!o->layer_tint(u,r,l,&tinted,tint)||
 !o->open_layer_enumerator(u,r,enumerable,&iter)||!iter)return false;
 bool ok=true;
 if(ok&&index==1){uint64_t id=0;
  /* #16683 TileLayer.SubLayers yields this once and then ends. */
  ok=o->tile_identity(u,r,l,&id)&&add_sublayer(r,l,id,NULL,NULL,tinted,tint);
 }else if(ok&&index==2)ok=collect_gameobjects(r,tinted,tint);
 else if(ok)ok=false;
 return o->end_layer(u,r,iter)&&ok;
}
static bool precedes(const MarvelPrologueRenderListEntry*a,const MarvelPrologueRenderListEntry*b){
 return a->priority>b->priority||(a->priority==b->priority&&a->insertion<b->insertion);
}
static bool emit_item(MarvelPrologueRenderList*r,const MarvelPrologueRenderListEntry*i,MarvelPrologueRenderListVisit v){
 if(!list_source(r)||!r->locked||!r->rendering||!i||r->serial==UINT64_MAX)return false;
 if(i->type!=2&&(!i->sublayer||!r->ops->owns_sublayer(r->ops->ctx,r,i->sublayer,i->incarnation)))return false;
 r->current=i;r->visit=v;r->current_visit=++r->serial;
 bool ok;
 if(v==MPRL_NORMAL&&i->primary&&i->row.typed&&i->row.typed->is_texture){
  /* Exact actual source TextureGameObject.Render, not stock draw or source role alias. */
  MarvelProloguePhysicalTexture*t=(MarvelProloguePhysicalTexture*)i->row.body;
  ok=t&&marvel_product_prologue_texture_owns(t,&i->row)&&marvel_product_prologue_texture_render(t);
 }else ok=r->ops->render_entry(r->ops->ctx,r,i,v);
 return ok&&list_source(r)&&r->current==i&&r->visit==v;
}
static bool draw_list(MarvelPrologueRenderList*r){
 const MarvelPrologueRenderListOps*o=r->ops;void*u=o->ctx;bool editor=false;
 const void*shadow=NULL;
 r->visit=MPRL_RENDER_PREFIX;
 if(!r->refresh||!o->read_render_editor(u,r,&editor)||editor)return false;
 /* Original #16375 list refresh, descending Single priority, tie ascending insertion Index.
    All admitted priorities finite. Deterministic insertion sort yields identical order. */
 for(size_t n=1;n<r->used;n++){MarvelPrologueRenderListEntry a=r->items[n];size_t j=n;
  while(j&&precedes(&a,&r->items[j-1])){r->items[j]=r->items[j-1];--j;}
  r->items[j]=a;
 }
 r->refresh=false;
 if(!o->read_shadow_state(u,r,&shadow)||shadow!=r->playfield->shadow)return false;
 r->rendering=true;
 for(size_t n=0;n<r->used;n++){
  const MarvelPrologueRenderListEntry*i=r->items+n;
  r->current=i;r->visit=MPRL_NONE;r->current_visit=0;
  if(!o->set_tint(u,r,i))return false;
  if(i->type==0){if(!emit_item(r,i,MPRL_NORMAL))return false;}
  else if(i->type==1){bool shadows;
   if(!o->read_shadows(u,r,&shadows)||
    (shadows&&!shadow&&!emit_item(r,i,MPRL_SHADOW_DRAW))||!emit_item(r,i,MPRL_FLAT))return false;
  }else if(i->type==2){bool shadows;
   if(!o->read_shadows(u,r,&shadows))return false;
   if(shadows&&shadow){
    r->marker=i;
    if(!emit_item(r,i,MPRL_SHADOW_BEGIN))return false;
    /* Actual sorted flat enumeration in shadow target, no extra ForcedTint setter. */
    for(size_t j=0;j<r->used;j++)if(r->items[j].type==1&&!emit_item(r,r->items+j,MPRL_SHADOW_DRAW))return false;
    if(!emit_item(r,i,MPRL_SHADOW_END)||!emit_item(r,i,MPRL_SHADOW_COMPOSITE))return false;
    r->marker=NULL;
   }
  }else return false;
 }
 r->current=NULL;r->current_visit=0;r->visit=MPRL_NONE;r->rendering=false;return true;
}
bool marvel_prologue_render_list_run(MarvelPrologueRenderList*r){
 if(!list_source(r)||r->locked||r->rendering||r->current||r->outer>=r->camera->outer||SDL_LockMutex(r->monitor))return false;
 r->locked=true;r->outer=r->camera->outer;r->visit=MPRL_PLAYFIELD_PREFIX;
 bool ok=list_source(r)&&r->ops->playfield_prefix(r->ops->ctx,r);
 if(ok){r->used=0;r->layer_visits=0;r->refresh=true;r->visit=MPRL_COLLECT;}
 for(unsigned i=1;i<3&&ok;i++){++r->layer_visits;ok=add_layer(r,i);}
 if(ok){MarvelPrologueRenderListEntry shadow={.type=2};
  ok=r->ops->read_shadow_priority(r->ops->ctx,r,&shadow.priority)&&append_entry(r,shadow);
 }
 if(ok)ok=draw_list(r);
 if(ok){const uint8_t tint[4]={192,192,192,192}; /* FNA Color.FromNonPremultiplied white/192 */
  r->visit=MPRL_COLLISION;
  ok=r->ops->collision_tint(r->ops->ctx,r,r->playfield->layers[0],tint)&&
     r->ops->collision_render(r->ops->ctx,r,r->playfield->layers[0])&&list_source(r);
 }
 r->current=r->marker=NULL;r->current_visit=0;r->rendering=false;r->visit=MPRL_NONE;r->locked=false;
 if(SDL_UnlockMutex(r->monitor))ok=false;
 if(!ok)r->failed=true;
 return ok;
}
bool marvel_prologue_render_list_read_static(void*u,const MarvelPrologueCameraPass*p,
 const MarvelProloguePhysicalTexture*t,MarvelPrologueRenderListItem*out){
 const MarvelPrologueRenderList*r=u;
 if(!out||!t||!r||r->camera!=p||!list_source(r)||!r->locked||!r->rendering||r->outer!=p->outer||
 r->visit!=MPRL_NORMAL||!r->current_visit||!r->current||r->current->type||!r->current->primary||
 !r->current->row.typed||!r->current->row.typed->is_texture||
 !marvel_product_prologue_texture_owns(t,&r->current->row)||
 !r->ops->owns_sublayer(r->ops->ctx,r,r->current->sublayer,r->current->incarnation))return false;
 *out=(MarvelPrologueRenderListItem){.actor=t,.visit=r->current_visit,.priority=r->current->priority,.normal=true,.has_forced_tint=r->current->has_forced_tint};
 memcpy(out->forced_tint,r->current->forced_tint,4);return true;
}
bool marvel_prologue_render_list_owns_static(void*u,const MarvelPrologueCameraPass*p,const MarvelPrologueRenderListItem*i){
 MarvelPrologueRenderListItem a={0};
 return i&&marvel_prologue_render_list_read_static(u,p,i->actor,&a)&&a.visit==i->visit&&a.priority==i->priority&&
 a.normal==i->normal&&a.has_forced_tint==i->has_forced_tint&&!memcmp(a.forced_tint,i->forced_tint,4);
}
#endif

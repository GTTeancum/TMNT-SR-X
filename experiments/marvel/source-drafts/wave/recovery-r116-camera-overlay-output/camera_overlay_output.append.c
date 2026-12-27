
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

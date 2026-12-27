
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

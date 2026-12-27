from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;s=q/'egr-stage/experiments/marvel';x=q/'xbox'
def edit(p,pairs):
 v=p.read_text()
 for old,new in pairs:
  assert v.count(old)==1,(str(p),old[:100],v.count(old))
  v=v.replace(old,new)
 p.write_text(v)
edit(x/'render/render.h',[
 ('bool tmnxOriginalDeviceViewportRead(uint64_t,int*,int*,int*,int*);','''bool tmnxOriginalDeviceViewportRead(uint64_t,int*,int*,int*,int*);
bool tmnxOriginalContextColorCreate(uint64_t,uint64_t,unsigned,int,int,int,int,bool,const C3D_RenderTarget**,const void**);
bool tmnxOriginalContextNativeTargetOwns(uint64_t,uint64_t,unsigned,const C3D_RenderTarget*,const void*,const void*,bool);
bool tmnxOriginalContextMSAAQuery(uint64_t,uint64_t,unsigned,const C3D_RenderTarget*,const void*,int,int,int*);
bool tmnxOriginalContextDepthCreate(uint64_t,uint64_t,unsigned,const C3D_RenderTarget*,const void*,int,int,int,const void**);'''),
])
edit(x/'render/render.c',[
 ('static C3D_RenderTarget *targetNew(int physicalW,int physicalH,int logicalW,int logicalH){',(d/'native-context-targets.c.inc').read_text()+'\nstatic C3D_RenderTarget *targetNew(int physicalW,int physicalH,int logicalW,int logicalH){'),
 ('''    framebufferBytes-=sizeof(*t)+(size_t)t->logicalW*t->logicalH*8;
    free(t->frameBuf.colorBuf);free(t->depth);free(t);''','''    size_t bytes=sizeof(*t)+(size_t)t->logicalW*t->logicalH*8;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    bytes=sourceContextTargetDeleteBytes(t,bytes);
#endif
    framebufferBytes-=bytes;
    free(t->frameBuf.colorBuf);free(t->depth);free(t);'''),
 ('void C2D_SceneBegin(C3D_RenderTarget *t){C2D_Flush();target=t;if(frameOpen)frameTarget=t;}','''void C2D_SceneBegin(C3D_RenderTarget *t){
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(sourceContextTargetPartial(t)){sourceContextTargetFault=true;return;}
#endif
    C2D_Flush();target=t;if(frameOpen)frameTarget=t;
}'''),
 ('''void C2D_TargetClear(C3D_RenderTarget *t,u32 c){
    if(!t)return;
    C2D_Flush();''','''void C2D_TargetClear(C3D_RenderTarget *t,u32 c){
    if(!t)return;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(sourceContextTargetPartial(t)){sourceContextTargetFault=true;return;}
#endif
    C2D_Flush();'''),
 ('''bool tmnxRenderOriginalFrameState(bool*open,const C3D_RenderTarget**current,const C3D_RenderTarget**completed){
#ifdef TMNX_MARVEL_ORIGINAL_FORCED_SAMPLER''','''bool tmnxRenderOriginalFrameState(bool*open,const C3D_RenderTarget**current,const C3D_RenderTarget**completed){
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(sourceContextTargetFault)return false;
#endif
#ifdef TMNX_MARVEL_ORIGINAL_FORCED_SAMPLER'''),
])
edit(s/'marvel_stage01_product_boot_renderer.h',[
 ('#include "marvel_source_graphics_resources.h"','#include "marvel_source_graphics_resources.h"\n#include "marvel_source_context_targets.h"'),
 ('    MarvelSourceRendererInitTail *source_init;','    MarvelSourceContextTargets source_context;\n    MarvelSourceContextTargetOps source_context_ops;\n    MarvelSourceRendererInitTail *source_init;'),
 ('bool marvel_product_boot_renderer_context_targets(MarvelProductBootRenderer*);','bool marvel_product_boot_renderer_context_targets(MarvelProductBootRenderer*);\n#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\nbool marvel_product_boot_renderer_owns_source_context_targets(MarvelProductBootRenderer*);\n#endif'),
])
edit(s/'marvel_stage01_product_boot_renderer.c',[
 ('bool marvel_product_boot_renderer_context_targets(MarvelProductBootRenderer*r){','#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT\n'+(d/'context-target-root.c.inc').read_text()+'\nbool marvel_product_boot_renderer_owns_source_context_targets(MarvelProductBootRenderer*r){return live(r)&&r->services->binary_process&&r->original_context_targets&&marvel_source_context_targets_owns(&r->source_context);}\n#endif\nbool marvel_product_boot_renderer_context_targets(MarvelProductBootRenderer*r){'),
 ('''    r->post=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);
    r->display=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);''','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    if(r->services->binary_process){
      if(!construct_source_context_targets(r))return fail(r);
    }else
#endif
    {
      r->post=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);
      r->display=C3D_RenderTargetCreate(480,270,GPU_RB_RGBA8,0);
    }'''),
])
edit(s/'marvel_product_boot_render_registration.c',[
 (''' return live(r)&&id&&id==r->targets&&b->original_context_targets&&b->post&&b->display&&b->post!=b->display&&
 b->post->frameBuf.colorBuf&&b->display->frameBuf.colorBuf&&b->post->depth&&b->display->depth;''',''' if(!live(r)||!id||id!=r->targets||!b->original_context_targets||!b->post||!b->display||b->post==b->display||
    !b->post->frameBuf.colorBuf||!b->display->frameBuf.colorBuf||!b->post->depth||!b->display->depth)return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(r->globals->binary_process&&!marvel_product_boot_renderer_owns_source_context_targets(b))return false;
#endif
 return true;'''),
])

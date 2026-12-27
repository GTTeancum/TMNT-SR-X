#include "marvel_prologue_static_draw.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "render.h"
#include "pal.h"
#include <math.h>
#include <limits.h>
#include <string.h>

static bool row(const MarvelProloguePhysicalTexture*t,unsigned*k) {
 if(!t||!k||!t->layer||!t->layer->catalog||t->layer->catalog->object_count<2||!t->typed)return false;
 const MarvelStage01TypedActor*a=t->layer->catalog->objects;
 unsigned i=t->typed==a?0:t->typed==a+1?1:2;
 if(i>=2||!a[i].is_texture||
 !marvel_cooked_string_equals(a[i].texture.texture_asset_path,marvel_prologue_first_static_key(i))||
 !marvel_cooked_string_equals(a[i].common.render_priority,i?"BG/Main Ground":"BG/Pit Ground"))return false;
 *k=i;return true;
}
/* FNA DrawTexture #15564 Math.Round(double) of the source float sum. Explicit ties-even
   avoids roundf's ties-away and dependence on native FP rounding control. */
static bool rounded(float v,int*out){
 double d=(double)v;if(!out||!isfinite(v)||d<(double)INT_MIN||d>(double)INT_MAX)return false;
 double b=floor(d),f=d-b;int q=(int)b;
 if(f>.5||(f==.5&&q%2!=0)){if(q==INT_MAX)return false;++q;}
 *out=q;return true;
}
static bool matrices(const MarvelPrologueStaticCameraDraw*v){
 if(!v||!v->target||!v->width||!v->height||v->width>1024||v->height>1024||
 v->viewport_x||v->viewport_y||v->viewport_width!=v->width||v->viewport_height!=v->height||
 v->target->logicalW!=(int)v->width||v->target->logicalH!=(int)v->height||
 !v->target->frameBuf.colorBuf||!v->target->depth||
 !isfinite(v->offset_x)||!isfinite(v->offset_y))return false;
 float w[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};
 float p[16]={(float)(2.0/(double)v->width),0,0,0,0,(float)(-2.0/(double)v->height),0,0,
             0,0,1,0,-1,1,0,1};
 /* Source StartRender#12947 orthographic offcenter * Z-flip. Only integral
    translation/unit-scale camera world and exact full native viewport admitted. */
 for(unsigned i=0;i<16;++i){
  if(!isfinite(v->source_world[i])||v->source_projection[i]!=p[i])return false;
  if(i==12||i==13){if(floorf(v->source_world[i])!=v->source_world[i])return false;}
  else if(v->source_world[i]!=w[i])return false;
 }
 return true;
}
static bool current(const MarvelPrologueStaticCameraDraw*v){
 bool open=false;const C3D_RenderTarget*a=NULL,*b=NULL;
 return tmnxRenderOriginalFrameState(&open,&a,&b)&&open&&a==v->target;
}
static bool white(const uint8_t*c){return c&&c[0]==255&&c[1]==255&&c[2]==255&&c[3]==255;}
bool marvel_prologue_first_static_draw(void*u,MarvelProloguePhysicalTexture*t,const MarvelPrologueTextureLease*l,
 float cx,float cy,float cw,float ch,float x,float y,float dw,float dh,float rotation,float ox,float oy,
 unsigned flip,const uint8_t color[4],float priority){
 const MarvelPrologueStaticDrawOps*o=u;
 unsigned k=2;
 if(!o||!o->read_logical||!o->read_actual_camera_draw||!o->owns_actual_draw||
 !row(t,&k)||!t->constructed||!t->appended||t->failed||!t->ops||!t->ops->owns_texture||
 !t->layer->scene||!t->layer->serialized||!t->layer->registered||!t->layer->initialized||t->layer->failed||
 !t->native.obj.active||!t->native.obj.initialized||t->native.obj.disposed||
 t->native.obj.index<0||t->native.obj.index>=t->layer->scene->objectCount||
 t->layer->scene->objects[t->native.obj.index]!=&t->native.obj||
 l!=&t->lease||!l->source_texture||!l->native_texture||!l->source_generation||!l->lease||
 !t->ops->owns_texture(t->ops->ctx,t,l)||cx||cy||cw||ch||dw||dh||rotation||ox||oy||flip||
 x!=t->native.obj.pos.x||y!=t->native.obj.pos.y||!isfinite(x)||!isfinite(y)||
 !white(color)||memcmp(color,t->has_override?t->override:t->color,4)||
 priority!=(k?.5f:.65384614467620849609375f))return false;
 const MarvelPrologueFirstStaticBacking*b=NULL;
 const MarvelPrologueFirstStaticLogical*q=NULL;
 MarvelPrologueFirstStaticView s={0};
 MarvelPrologueStaticCameraDraw v={0};
 if(!o->read_logical(o->ctx,t,l,&b,&q)||!b||!q||q->row!=k||
 l->native_texture!=q||l->source_generation!=q->source_generation||
 !marvel_prologue_first_static_view(b,q,&s)||s.width!=l->width||s.height!=l->height||
 !s.sheet||!s.sheet->data||s.sheet->filter!=GPU_NEAREST||!s.palette||!s.pieces||
 s.piece_count!=(k?1u:3u)||!s.sheet_lease||
 !o->read_actual_camera_draw(o->ctx,t,&v)||v.scene!=t->layer->scene||!v.camera||
 !v.context||v.context!=t->layer->context||!v.scene_identity||v.scene_identity!=t->layer->scene_id||
 !v.camera_identity||!v.outer||!v.visit||
 !matrices(&v)||!current(&v)||(v.has_forced_tint&&!white(v.forced_tint))||
 !o->owns_actual_draw(o->ctx,t,l,b,q,&v,priority))return false;
 /* Keep the original two rounding stages separate: source destination position
    round(x+Offset) BEFORE actual source world translation. Native framebuffer
    clips to the live target; do not stock SCREEN_W/H cull these authored rows. */
 const float sx=x+v.offset_x,sy=y+v.offset_y;
 int rx,ry;
 if(!rounded(sx,&rx)||!rounded(sy,&ry))return false;
 double dx=(double)rx+(double)v.source_world[12],dy=(double)ry+(double)v.source_world[13];
 /* Exact integer placement representable by the native float coordinate API. */
 if(dx < -16777216.0||dx+(double)s.width>16777216.0||
    dy < -16777216.0||dy+(double)s.height>16777216.0)return false;
 const float z=1.f-priority; /* FNA LessEqual depth -> equivalent native GEQUAL with clear0 */
 bool ok=true;
 for(unsigned i=0;i<s.piece_count;++i){
  const TanmPiece*p=s.pieces+i;
  if(p->sheet||!p->w||!p->h||p->x+p->w>1024||p->y+p->h>1024||p->offX<0||p->offY<0||
   (unsigned)p->offX+p->w>s.width||(unsigned)p->offY+p->h>s.height){ok=false;break;}
  const Tex3DS_SubTexture uv={.width=p->w,.height=p->h,.left=(float)p->x/1024.f,
    .right=(float)(p->x+p->w)/1024.f,.top=1.f-(float)p->y/1024.f,.bottom=1.f-(float)(p->y+p->h)/1024.f};
  C2D_Image image={(C3D_Tex*)s.sheet,&uv}; /* C2D API non-const, borrows only */
  palBegin(s.palette,194,s.sheet);
  const bool drawn=C2D_DrawImageAt(image,(float)(dx+p->offX),(float)(dy+p->offY),z,NULL,1.f,1.f);
  palDone();if(!drawn){ok=false;break;}
 }
 /* Native queue takes the subtexture by value. End actual native draw before
    releasing or changing the source palette/lease/target. Never replay failure. */
 C2D_Flush();palEnd();
 return ok&&current(&v)&&marvel_prologue_first_static_owns(b,q)&&
    o->owns_actual_draw(o->ctx,t,l,b,q,&v,priority);
}
#endif

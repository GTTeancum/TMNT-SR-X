#include "marvel_native_ninepatch.h"
#include <citro2d.h>
#include <math.h>
#include <limits.h>
#include <float.h>
#include <string.h>
_Static_assert(sizeof(float)==sizeof(uint32_t)&&FLT_RADIX==2&&FLT_MANT_DIG==24&&FLT_MAX_EXP==128,"IEEE-754 binary32 native required");
static bool emit(size_t x,size_t y,const int64_t*sx,const int64_t*sy,const int64_t*sw,const int64_t*sh,
 const float*dx,const float*dy,const int64_t*dw,const int64_t*dh,bool wrapped,MarvelNinePatchCellFn fn,void*u){
 MarvelNinePatchCell c={sx[x],sy[y],sw[x],sh[y],dx[x],dy[y],(float)dw[x],(float)dh[y],wrapped};
 return fn(u,&c);
}
bool marvel_native_ninepatch_cells(size_t w,size_t h,const MarvelNinePatchSource*s,MarvelNinePatchCellFn fn,void*u){
 if(!w||!h||w>INT_MAX||h>INT_MAX||!s||!fn||!isfinite(s->x)||!isfinite(s->y)||s->size[2]<0||s->size[3]<0)return false;
 int64_t sw[3]={s->left,(int64_t)w-s->left-s->right,s->right};
 int64_t sh[3]={s->top,(int64_t)h-s->top-s->bottom,s->bottom};
 int64_t dw[3]={s->left,(int64_t)s->size[2]-s->left-s->right,s->right};
 int64_t dh[3]={s->top,(int64_t)s->size[3]-s->top-s->bottom,s->bottom};
 int64_t sx[3]={0,sw[0],sw[0]+sw[1]},sy[3]={0,sh[0],sh[0]+sh[1]};
 float dx[3]={s->x+s->size[0],s->x+s->size[0]+dw[0],s->x+s->size[0]+dw[0]+dw[1]};
 float dy[3]={s->y+s->size[1],s->y+s->size[1]+dh[0],s->y+s->size[1]+dh[0]+dh[1]};
 /* Source left and right columns gate their width by authored margin;
  * center column only by positive DEST center width. Source raw center
  * texture width may be negative; original passes signed Rectangle when
  * StretchMiddle. Vertical center guarded by both source and dest >0. */
 for(size_t x=0;x<3;x++){
  if((x==1?dw[1]<=0:sw[x]<=0))continue;
  for(size_t y=0;y<3;y++){
   if(y==1?(dh[1]<=0||sh[1]<=0):sh[y]<=0)continue;
   bool wrapped=!s->stretch_middle&&(x==1||y==1);
   if(!emit(x,y,sx,sy,sw,sh,dx,dy,dw,dh,wrapped,fn,u))return false;
  }
 }
 return true;
}
static float bounded(float x,float extent){
 if(x<0.0f)return 0.0f;
 if(x>=extent){
  /* extent is positive finite >=1 from validated source pixel width.
   * Exact IEEE-754 predecessor toward zero, equivalent to nextafterf.
   * nxdk pdclib nextafterf is an assert-only stub. */
  uint32_t bits;memcpy(&bits,&extent,sizeof bits);--bits;
  memcpy(&extent,&bits,sizeof extent);return extent;
 }
 return x;
}
bool marvel_native_point_clamp_spans(size_t extent,float src,float len,float dst,float dst_len,MarvelPointClampSpan out[3],size_t*n){
 if(!extent||extent>INT_MAX||!out||!n||!isfinite(src)||!isfinite(len)||!isfinite(dst)||!isfinite(dst_len)||!len||!dst_len)return false;
 float xs[4]={0,1},max=(float)extent;size_t count=2;
 float a=(0.0f-src)/len,b=(max-src)/len;
 if(a>0&&a<1)xs[count++]=a;
 if(b>0&&b<1)xs[count++]=b;
 for(size_t i=1;i<count;i++){float t=xs[i];size_t j=i;while(j&&xs[j-1]>t){xs[j]=xs[j-1];--j;}xs[j]=t;}
 *n=0;
 for(size_t i=0;i+1<count;i++){
  float lo=xs[i],hi=xs[i+1];if(hi<=lo)continue;
  float mid=src+len*(lo+hi)*.5f;
  float s0,s1;
  if(mid<0)s0=s1=.5f;
  else if(mid>=max)s0=s1=max-.5f;
  else{s0=bounded(src+len*lo,max);s1=bounded(src+len*hi,max);}
  float d0=dst+dst_len*lo,d1=dst+dst_len*hi;
  if(d0>d1){float x=d0;d0=d1;d1=x;x=s0;s0=s1;s1=x;}
  if(d1<=d0)continue;
  out[(*n)++]=(MarvelPointClampSpan){d0,d1,s0,s1};
 }
 return *n!=0;
}
typedef struct Draw {
 const MarvelNativeMenuTextureOwner *owner;
 const MarvelControllerOriginalContent*c;
 const MarvelNativeControllerTexture*t;
 float depth;uint32_t color;
} Draw;
static bool signed_draw(Draw*d,float sx,float sy,float sw,float sh,float dx,float dy,float dw,float dh){
 if(sw==0&&sh==0){sw=(float)d->t->width;sh=(float)d->t->height;}
 if(dw==0&&dh==0){dw=(float)d->t->width;dh=(float)d->t->height;}
 /* Original Renderer.DrawTexture rounds origin and converts float size
  * to int before SpriteBatch.Draw. Source integer coordinates retained. */
 dx=nearbyintf(dx);dy=nearbyintf(dy);dw=truncf(dw);dh=truncf(dh);
 sx=truncf(sx);sy=truncf(sy);sw=truncf(sw);sh=truncf(sh);
 if(!dw||!dh||!sw||!sh)return true;
 MarvelPointClampSpan x[3],y[3];size_t nx,ny;
 if(!marvel_native_point_clamp_spans(d->t->width,sx,sw,dx,dw,x,&nx)||
    !marvel_native_point_clamp_spans(d->t->height,sy,sh,dy,dh,y,&ny))return false;
 C2D_SetTintMode(C2D_TintMult);
 C2D_ImageTint tint;C2D_PlainImageTint(&tint,d->color,1.0f);
 bool ok=true;
 for(size_t i=0;i<nx&&ok;i++)for(size_t j=0;j<ny&&ok;j++){
  /* Native padded texture physical dimensions enter UV denominator only.
   * Original source sampler edge clamp expressed explicitly in spans. */
  Tex3DS_SubTexture sub={.width=1,.height=1,
   .left=x[i].source0/d->t->texture.width,.right=x[i].source1/d->t->texture.width,
   .top=1.0f-y[j].source0/d->t->texture.height,.bottom=1.0f-y[j].source1/d->t->texture.height};
  C2D_Image img={(C3D_Tex*)&d->t->texture,&sub};
  ok=C2D_DrawImageAt(img,x[i].dest0,y[j].dest0,d->depth,&tint,x[i].dest1-x[i].dest0,y[j].dest1-y[j].dest0);
 }
 C2D_SetTintMode(C2D_TintSolid);return ok;
}
static bool draw_cell(void*u,const MarvelNinePatchCell*c){
 Draw*d=u;
 if(!c->wrapped)return signed_draw(d,(float)c->source_x,(float)c->source_y,(float)c->source_w,(float)c->source_h,c->dest_x,c->dest_y,c->dest_w,c->dest_h);
 /* Original DrawTextureWrapped #15566 tiles min(source extent, remaining
  * destination); source code advances vertical by source WIDTH (preserve
  * literal behavior). Nonpositive source width would fail progress, so
  * reject a reached impossible wrapped branch instead of hanging Xbox. */
 if(c->source_w<=0||c->source_h<=0)return false;
 float left=c->dest_w,remaining_y=c->dest_h,x=c->dest_x,y=c->dest_y;
 if(left<=0||remaining_y<=0)return true;
 while(remaining_y>0){
  while(left>0){
   float w=fminf((float)c->source_w,left),h=fminf((float)c->source_h,remaining_y);
   if(w<=0||h<=0||!signed_draw(d,(float)c->source_x,(float)c->source_y,w,h,x,y,w,h))return false;
   x+=w;left-=w;
  }
  x=c->dest_x;y+=(float)c->source_w;left=c->dest_w;remaining_y-=(float)c->source_w;
 }
 return true;
}
bool marvel_native_ninepatch_draw(const MarvelNativeMenuTextureOwner*o,const MarvelControllerOriginalContent*c,const MarvelNativeControllerTexture*t,const MarvelNinePatchSource*s,float depth,uint32_t color){
 if(!marvel_native_menu_texture_owns(o,c,t)||!s||!isfinite(depth))return false;
 /* First real Popup/Title NinePatch Reset source tint is opaque white.
  * Nonopaque source Renderer premultiply semantics require matching native
  * blend-state proof; preserve fail-closed rather than approximate. */
 if(!(color>>24))return true;
 if((color>>24)!=255)return false;
 Draw d={o,c,t,depth,color};
 return marvel_native_ninepatch_cells(t->width,t->height,s,draw_cell,&d);
}

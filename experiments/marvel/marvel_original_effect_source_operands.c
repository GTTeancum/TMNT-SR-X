#include "marvel_original_effect_source_operands.h"
#include <math.h>
#include <string.h>
#include <limits.h>

static MarvelShaderVec scalar(float x){return(MarvelShaderVec){{x,0,0,0}};}
static MarvelShaderVec vec2(float x,float y){return(MarvelShaderVec){{x,y,0,0}};}
static MarvelShaderVec color(const uint8_t x[4]){
 MarvelShaderVec v;for(unsigned i=0;i<4;i++)v.c[i]=(float)x[i]/255.f;return v;
}
static bool finite_vec(MarvelShaderVec v){for(unsigned i=0;i<4;i++)if(!isfinite(v.c[i]))return false;return true;}
static bool outline(const MarvelOriginalEffectSourceOperands*d,const char*n,MarvelShaderVec*out){
 if(!isfinite(d->texture_size[0])||!isfinite(d->texture_size[1])||
    d->texture_size[0]<=1.f||d->texture_size[1]<=1.f)return false;
 float x=1.f/(d->texture_size[0]-1.f),y=1.f/(d->texture_size[1]-1.f);
 const int32_t*l=d->frame_rect;int64_t right=(int64_t)l[0]+l[2],bottom=(int64_t)l[1]+l[3];
 int64_t cx=(int64_t)l[0]+l[2]/2,cy=(int64_t)l[1]+l[3]/2;
 if(right<INT32_MIN||right>INT32_MAX||bottom<INT32_MIN||bottom>INT32_MAX||
    cx<INT32_MIN||cx>INT32_MAX||cy<INT32_MIN||cy>INT32_MAX)return false;
 if(!strcmp(n,"PixelToUV"))*out=vec2(x,y);
 else if(!strcmp(n,"FlipFactor"))*out=vec2(d->horizontal_flipped?-1.f:1.f,d->vertical_flipped?-1.f:1.f);
 else if(!strcmp(n,"FrameCenterUV"))*out=vec2((float)cx*x,(float)cy*y);
 else if(!strcmp(n,"FrameRectUV"))*out=(MarvelShaderVec){{((float)l[0]-.5f)*x,((float)l[1]-.5f)*y,((float)right-.5f)*x,((float)bottom-.5f)*y}};
 else return false;
 return finite_vec(*out);
}
static bool sampler(const MarvelOriginalEffectOwner*o,const char*key,uint64_t id,const MarvelOriginalEffectSourceOperands*d,
 const MarvelOriginalEffectSourceOperandOps*ops,const MarvelSourceShaderProgram*p,MarvelSourceShaderInvocation*x,const MarvelShaderParameter*q){
 if(q->count!=1||!ops->sample||!ops->owns_sampler)return false;
 const MarvelOriginalEffectSampler*s=NULL;
 if(!strcmp(q->name,"Texture")&&q->index==0)s=&d->texture;
 else if(!strcmp(q->name,"PaletteTex")&&q->index==1)s=&d->palette;
 if(!s||!s->source_texture||!s->native_backing||!s->resource||!s->lease||!s->source_width||!s->source_height||
    !ops->owns_sampler(ops->ctx,o,key,id,d,q->index,s))return false;
 return marvel_source_shader_bind_sampler(p,x,q->name);
}
static bool constant(const MarvelOriginalEffectSourceOperands*d,const MarvelSourceShaderProgram*p,MarvelSourceShaderInvocation*x,const MarvelShaderParameter*q){
 const char*n=q->name;MarvelShaderVec v[4]={0};if(q->register_set!=2)return false;
 if(!strcmp(n,"WorldViewProj")){
  if(q->count!=4||(d->matrix_source!=MARVEL_EFFECT_MATRIX_RENDERER_BEGIN&&d->matrix_source!=MARVEL_EFFECT_MATRIX_SHADER_DATA))return false;
  /* Original FNA Matrix is row fields; original EffectParameter SetValue
   * sends four column vectors to SM3's CTAB registers. */
  for(unsigned i=0;i<4;i++)for(unsigned j=0;j<4;j++)v[i].c[j]=d->world_view_projection[j*4+i];
 }else{
  if(q->count!=1)return false;
  if(!strcmp(n,"DiffuseColor"))v[0]=color(d->diffuse_rgba);
  else if(!strcmp(n,"TextColor"))v[0]=color(d->text_rgba);
  else if(!strcmp(n,"TextColor2"))v[0]=color(d->text2_rgba);
  else if(!strcmp(n,"TextOutline"))v[0]=color(d->text_outline_rgba);
  else if(!strcmp(n,"FlashColor"))v[0]=color(d->flash_rgba);
  else if(!strcmp(n,"OutlineColor"))v[0]=color(d->outline_rgba);
  else if(!strcmp(n,"PaletteID")){if(!d->palette.source_height)return false;v[0]=scalar(((float)d->palette_id+.5f)/(float)d->palette.source_height);}
  else if(!strcmp(n,"FlashMode"))v[0]=scalar((float)d->flash_mode/2.f);
  else if(!strcmp(n,"GradientY"))v[0]=scalar(d->gradient_y);
  else if(!strcmp(n,"Smooth"))v[0]=scalar(d->smooth?1.f:0.f);
  else if(!strcmp(n,"Is8Way"))v[0]=scalar(d->is8way?1.f:0.f);
  else if(!strcmp(n,"TextureSize")){if(d->texture_size[0]<=0.f||d->texture_size[1]<=0.f)return false;v[0]=vec2(d->texture_size[0],d->texture_size[1]);}
  else if(!strcmp(n,"GameResolution"))v[0]=vec2(d->game_resolution[0],d->game_resolution[1]);
  else if(!strcmp(n,"DisplayResolution"))v[0]=vec2(d->display_resolution[0],d->display_resolution[1]);
  else if(!strcmp(n,"GameScale"))v[0]=scalar(d->game_scale);
  else if(!strcmp(n,"WarpEnabled"))v[0]=scalar(d->warp_enabled?1.f:0.f);
  else if(!outline(d,n,v))return false;
 }
 for(size_t i=0;i<q->count;i++)if(!finite_vec(v[i]))return false;
 return marvel_source_shader_bind_constant(p,x,n,v,q->count);
}
bool marvel_original_effect_bind_source_operands(const MarvelOriginalEffectOwner*o,const char*key,uint64_t id,
 const MarvelOriginalEffectSourceOperands*d,const MarvelOriginalEffectSourceOperandOps*ops,bool pixel,MarvelSourceShaderInvocation*x){
 if(!o||!key||!id||!d||!d->actual_shader_data||!d->apply_generation||d->effect_generation!=o->generation||!ops||!ops->owns_apply||!x)return false;
 const MarvelSourceShaderProgram*p=marvel_original_effect_program(o,key,id,pixel);
 if(!p||!p->accepted||p->pixel!=pixel||!ops->owns_apply(ops->ctx,o,key,id,d,pixel))return false;
 MarvelSourceShaderInvocation next={0};
 memcpy(next.input,x->input,sizeof next.input);memcpy(next.input_mask,x->input_mask,sizeof next.input_mask);
 next.sample_ctx=ops->ctx;next.sample=ops->sample;
 for(size_t i=0;i<p->parameter_count;i++){
  const MarvelShaderParameter*q=p->parameters+i;
  if(q->register_set==3){if(!sampler(o,key,id,d,ops,p,&next,q))return false;}
  else if(!constant(d,p,&next,q))return false;
 }
 if(next.samplers!=p->sampler_mask)return false;
 /* Check same actual apply source again after independent texture backing
  * qualifiers; never publish partial/stale operand state. */
 if(!ops->owns_apply(ops->ctx,o,key,id,d,pixel))return false;
 *x=next;return true;
}

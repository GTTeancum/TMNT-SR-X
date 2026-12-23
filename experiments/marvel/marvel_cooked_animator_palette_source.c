#include "marvel_cooked_animator_palette_source.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static bool count(MarvelCookedReader*r,size_t*n){
 int32_t i;if(!marvel_cooked_i32(r,&i)||i<0||(size_t)i>r->bytes.size-r->at)return false;*n=(size_t)i;return true;
}
static bool str(MarvelCookedReader*r,MarvelCookedBytes*out){
 return marvel_cooked_string(r,out)&&(!out->size||!memchr(out->data,0,out->size));
}
static bool tag(MarvelCookedReader*r,const char*want){
 MarvelCookedBytes b;return str(r,&b)&&marvel_cooked_string_equals(b,want);
}
static bool real(MarvelCookedReader*r){float f;return marvel_cooked_f32(r,&f)&&isfinite(f);}
static bool i32s(MarvelCookedReader*r,size_t n){int32_t v;for(size_t i=0;i<n;i++)if(!marvel_cooked_i32(r,&v))return false;return true;}
static bool flag(MarvelCookedReader*r){bool b;return marvel_cooked_flag(r,&b);}
static bool boxes(MarvelCookedReader*r){
 size_t n;if(!count(r,&n))return false;for(size_t i=0;i<n;i++){MarvelCookedBytes x;if(!i32s(r,4)||!str(r,&x))return false;}return true;
}
static bool frame(MarvelCookedReader*r,size_t*messages){
 size_t n;if(!count(r,&n))return false;
 for(size_t i=0;i<n;i++){MarvelCookedBytes name;if(!str(r,&name)||!real(r)||!real(r))return false;}
 if(!boxes(r)||!real(r)||!flag(r)||!count(r,&n)||n>SIZE_MAX-*messages)return false;
 for(size_t i=0;i<n;i++){
  MarvelCookedBytes kind,data;if(!str(r,&kind)||!flag(r))return false;
  if(marvel_cooked_string_equals(kind,"ParisSerializer.AnimationCustomMessageReadWriter")){
   if(!i32s(r,1))return false;
  }else if(!marvel_cooked_string_equals(kind,"ParisSerializer.AnimationStringMessageReadWriter")&&
      !marvel_cooked_string_equals(kind,"ParisSerializer.AnimationAudioMessageReadWriter"))return false;
  if(!str(r,&data))return false;
 }
 *messages+=n;
 MarvelCookedBytes byte;return real(r)&&real(r)&&i32s(r,4)&&marvel_cooked_read_bytes(r,1,&byte)&&boxes(r);
}
static bool strings(MarvelCookedReader*r,MarvelCookedBytes**out,size_t*n){
 if(!count(r,n)||*n>SIZE_MAX/sizeof **out)return false;
 if(*n){*out=calloc(*n,sizeof **out);if(!*out)return false;}
 for(size_t i=0;i<*n;i++)if(!str(r,*out+i))return false;
 return true;
}
void marvel_cooked_animator_palette_source_release(MarvelCookedAnimatorPaletteSource*s){
 if(!s)return;
 free(s->palette_names);free(s->texture_names);memset(s,0,sizeof *s);
}
bool marvel_cooked_animator_palette_source_read(MarvelCookedBytes bytes,MarvelCookedAnimatorPaletteSource*out){
 if(!out||out->palette_names||out->texture_names||out->source.data||!bytes.data||!bytes.size)return false;
 MarvelCookedReader r={.bytes=bytes};MarvelCookedAnimatorPaletteSource s={.source=bytes};
 if(!tag(&r,"ParisSerializer.Animator2dDataReadWriter")||!count(&r,&s.clip_count))goto fail;
 for(size_t i=0;i<s.clip_count;i++){
  size_t n;MarvelCookedBytes name;
  if(!flag(&r)||!count(&r,&n)||n>SIZE_MAX-s.frame_count)goto fail;
  for(size_t j=0;j<n;j++)if(!frame(&r,&s.message_count))goto fail;
  s.frame_count+=n;
  if(!flag(&r)||!i32s(&r,1)||!str(&r,&name))goto fail;
 }
 int32_t base;
 if(!marvel_cooked_i32(&r,&base)||base<0||
    !strings(&r,&s.palette_names,&s.palette_count)||!str(&r,&s.shader_palette)||
    !strings(&r,&s.texture_names,&s.texture_count)||r.at!=bytes.size)goto fail;
 s.base_texture_count=(size_t)base;
 *out=s;return true;
fail:marvel_cooked_animator_palette_source_release(&s);return false;
}

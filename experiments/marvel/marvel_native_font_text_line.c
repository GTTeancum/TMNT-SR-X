#include "marvel_native_font_text_line.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef struct Text {uint16_t *chars;size_t count;} Text;
static bool decode(MarvelCookedBytes b,Text*t){
 if(!t||(!b.data&&b.size)||b.size>SIZE_MAX/sizeof(uint16_t))return false;
 t->chars=calloc(b.size?b.size:1,sizeof(uint16_t));if(!t->chars)return false;
 for(size_t i=0;i<b.size;){
  uint32_t c=b.data[i++];unsigned n=0;uint32_t min=0;
  if(c>=0xC2&&c<=0xDF){c&=31;n=1;min=0x80;}
  else if(c>=0xE0&&c<=0xEF){c&=15;n=2;min=0x800;}
  else if(c>=0xF0&&c<=0xF4){c&=7;n=3;min=0x10000;}
  else if(c>=0x80)goto fail;
  for(unsigned k=0;k<n;k++){if(i>=b.size||(b.data[i]&0xC0)!=0x80)goto fail;c=(c<<6)|(b.data[i++]&63u);}
  if(c<min||c>0x10FFFF||(c>=0xD800&&c<=0xDFFF)||c==10)goto fail;
  /* Explicitly refuse bracket source markup in this ordinary line path.
   * Actual EULA/title source strings have no markup; action/icon/color
   * changes are the separate original text walker. */
  if(c==91)goto fail;
  if(c<0x10000)t->chars[t->count++]=(uint16_t)c;
  else{c-=0x10000;t->chars[t->count++]=(uint16_t)(0xD800+(c>>10));t->chars[t->count++]=(uint16_t)(0xDC00+(c&1023));}
 }
 return true;
fail:free(t->chars);memset(t,0,sizeof *t);return false;
}
bool marvel_native_font_measure_line(MarvelNativePagedFont*o,MarvelCookedBytes line,bool next,bool baseline,MarvelNativeFontLineMeasure*out){
 if(!out||!marvel_native_paged_font_live(o))return false;
 Text t={0};if(!decode(line,&t))return false;
 MarvelNativeFontLineMeasure m={0};bool ok=true;
 for(size_t i=0;i<t.count;i++){
  int32_t c=t.chars[i];if(c==32||c==160){m.width+=o->source.space_size;continue;}
  MarvelOriginalFontGlyph value;if(!marvel_native_paged_font_glyph_read(o,c,&value)){ok=false;break;}
  const MarvelOriginalFontGlyph*g=&value;
  m.width+=g->zone[2]+((i+1<t.count||next)?o->source.spacing+g->kerning:0);
  float h=(float)(baseline?-g->offset_y:g->zone[3]);if(h>m.height)m.height=h;
 }
 free(t.chars);if(!ok)return false;*out=m;return true;
}
bool marvel_native_font_draw_line_continued(MarvelNativePagedFont*o,MarvelCookedBytes line,bool next,int32_t previous,bool has_previous,const MarvelNativeFontDrawStyle*style,float*advance){
 if(!advance||!style||!marvel_native_paged_font_live(o)||!o->frame_open)return false;
 Text t={0};if(!decode(line,&t))return false;
 MarvelNativeFontDrawStyle s=*style;bool ok=true;
 for(size_t i=0;i<t.count;i++){
  float w;
  if(!marvel_native_paged_font_draw_glyph(o,t.chars[i],i?t.chars[i-1]:previous,i!=0||has_previous,i+1<t.count||next,&s,&w)){ok=false;break;}
  s.x+=w;
 }
 free(t.chars);if(!ok)return false;*advance=s.x-style->x;return true;
}

bool marvel_native_font_draw_line(MarvelNativePagedFont*o,MarvelCookedBytes line,bool next,const MarvelNativeFontDrawStyle*s,float*advance){return marvel_native_font_draw_line_continued(o,line,next,0,false,s,advance);}

static bool aligned(MarvelNativePagedFont*o,MarvelCookedBytes line,bool next,const MarvelNativeFontAlignedLine*a,MarvelNativeFontDrawStyle s){
 if(a->alignment>2||!isfinite(s.x)||!isfinite(s.y)||!isfinite(s.scale)||s.scale<=0)return false;
 MarvelNativeFontLineMeasure m;
 if(!marvel_native_font_measure_line(o,line,next,false,&m))return false;
 if(a->alignment==2)s.x-=ceilf(m.width*.5f)*s.scale;
 else if(a->alignment==1)s.x-=m.width*s.scale;
 if(a->keep_safe_frame){
  if(!isfinite(a->game_width)||a->game_width<=0)return false;
  float margin=a->game_width*.05f;
  if(s.x<margin)s.x=margin;
  /* Original #15583 safe-frame comparison uses unscaled measured width,
   * unlike centered/right alignment which multiplies by source scale. */
  else if(s.x+m.width>a->game_width-margin)s.x=a->game_width-margin-m.width;
 }
 /* Original Renderer.DrawText #15578 Math.Round nearest-even. */
 s.x=nearbyintf(s.x);s.y=nearbyintf(s.y);
 float ignored;return marvel_native_font_draw_line(o,line,next,&s,&ignored);
}
bool marvel_native_font_draw_aligned_line(MarvelNativePagedFont*o,MarvelCookedBytes line,bool next,const MarvelNativeFontAlignedLine*a){
 if(!a)return false;
 MarvelNativeFontDrawStyle main=a->style;
 if(a->forced_color)main.color=a->actual_forced_color;
 if(a->shadow_enabled&&(a->shadow_x!=0||a->shadow_y!=0)){
  MarvelNativeFontDrawStyle shadow=main;shadow.x+=a->shadow_x;shadow.y+=a->shadow_y;
  shadow.color=a->shadow_color;shadow.outline=a->shadow_outline_matches_main&&(main.outline>>24)?a->shadow_color:0;
  shadow.gradient=0;
  if(!aligned(o,line,next,a,shadow))return false;
 }
 return aligned(o,line,next,a,main);
}

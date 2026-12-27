#include "marvel_native_dialog_ordinary.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
typedef MarvelDialogSourceMeasure BoundMeasure;
#else
typedef void *BoundMeasure;
#endif
static bool width(MarvelNativeDialogOrdinary*d,const uint8_t*b,size_t n,float*w,void*ctx,BoundMeasure route){
 MarvelNativeFontLineMeasure m;
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
 if(route){if(!route(ctx,d,(MarvelCookedBytes){b,n},&m)||!marvel_native_paged_font_live(d->font))return false;}
 else
#endif
 if(!marvel_native_font_measure_line(d->font,(MarvelCookedBytes){b,n},false,false,&m))return false;
 if(!isfinite(m.width)||(double)m.width>2147483647.0||(double)m.width<-2147483648.0)return false;
 *w=(float)(int)m.width;return true;
}
/* Original ordinary source walk indexes CLR Char (UTF16 unit), not
 * serialized UTF8 bytes. Current exact English title legal source
 * includes U+00A9 twice; this scalar is case-invariant. Other nonASCII
 * source case/break classes remain fail-closed, no guessed Japanese text. */
static size_t unit(const uint8_t*p,size_t n){
 if(!n)return 0;if(p[0]<128)return 1;
 return n>=2&&p[0]==0xc2&&p[1]==0xa9?2:0;
}
static size_t prior_unit(const uint8_t*p,size_t n){
 if(!n)return 0;return n>=2&&p[n-2]==0xc2&&p[n-1]==0xa9?2:(p[n-1]<128?1:0);
}
static bool emit(MarvelNativeDialogOrdinary*d,const uint8_t*b,size_t n,void*ctx,BoundMeasure route,bool add_first){
 if(d->count==MARVEL_DIALOG_ORDINARY_LINES||n>d->capacity-d->used)return false;
 MarvelNativeFontLineMeasure m,draw;float w;
 size_t units=0;for(size_t i=0;i<n;){size_t z=unit(b+i,n-i);if(!z)return false;i+=z;++units;}
 /* Actual #18171 source end-of-text branches append before measuring
    the newly appended line. Ordinary newline branch measures first.
    Legacy caller retains its old path. */
 size_t i=d->count;
 if(add_first){
  d->lines[d->count++]=(MarvelNativeDialogLine){.offset=d->used,.size=n,.code_units=units};
  memcpy(d->text+d->used,b,n);d->used+=n;
 }
 if(!width(d,b,n,&w,ctx,route)||!marvel_native_font_measure_line(d->font,(MarvelCookedBytes){b,n},false,true,&m)||!marvel_native_font_measure_line(d->font,(MarvelCookedBytes){b,n},false,false,&draw))return false;
 if(!add_first){d->lines[d->count++]=(MarvelNativeDialogLine){.offset=d->used,.size=n,.code_units=units};memcpy(d->text+d->used,b,n);d->used+=n;}
 d->lines[i].width=w;d->lines[i].baseline_height=m.height;d->lines[i].draw_height=draw.height;
 if(w>d->max_width)d->max_width=w;return true;
}
void marvel_native_dialog_ordinary_release(MarvelNativeDialogOrdinary*d){if(d){free(d->text);memset(d,0,sizeof*d);}}
static bool parse(MarvelNativeDialogOrdinary*d,MarvelNativePagedFont*f,MarvelCookedBytes text,float max,unsigned source_case,void*ctx,BoundMeasure route){
 if(!d||d->ready||(!route&&!marvel_native_paged_font_live(f))||(!text.data&&text.size)||text.size>65535||!isfinite(max)||max<=0||source_case>2)return false;
 uint8_t*line=malloc(text.size?text.size:1);d->text=malloc(text.size?text.size:1);if(!line||!d->text)goto fail;
 d->font=f;d->width=max;d->capacity=text.size;
 size_t i=0,len=0,last_space=0,last_space_source=0;bool pending_nl=false;
 while(i<text.size){
  size_t z=unit(text.data+i,text.size-i);if(!z)goto fail;
  uint8_t c=text.data[i];if(c=='['||c=='\r')goto fail;
  if(source_case==1&&c>='A'&&c<='Z')c=(uint8_t)(c+32);
  if(source_case==2&&c>='a'&&c<='z')c=(uint8_t)(c-32);
  float w;if(!width(d,line,len,&w,ctx,route))goto fail;
  if((c==' '||pending_nl)&&(w>max||pending_nl)){
   if(w>max&&last_space>0){
    /* #18171 rewinds to source break, omits trailing space. */
    len=last_space;i=last_space_source+1;
   }else if(w>max&&!pending_nl){
    if(len==0||i==0)goto fail;
    size_t back=prior_unit(line,len),src_back=prior_unit(text.data,i);if(!back||!src_back||back!=src_back)goto fail;len-=back;i-=src_back;
   }
   if(!emit(d,line,len,ctx,route,false))goto fail;
   len=last_space=0;pending_nl=false;continue;
  }
  if(c==' '){last_space=len;last_space_source=i;if(len)line[len++]=c;}
  else if(c=='\n')pending_nl=true;
  else if(z==1)line[len++]=c;
  else {memcpy(line+len,text.data+i,z);len+=z;}
  i+=z;
 }
 float w;if(!width(d,line,len,&w,ctx,route))goto fail;
 if(w>max&&last_space>0){if(!emit(d,line,last_space,ctx,route,route!=NULL))goto fail;memmove(line,line+last_space+1,len-last_space-1);len-=last_space+1;}
 if(len&&!emit(d,line,len,ctx,route,route!=NULL))goto fail;
 free(line);d->ready=true;return true;
fail:free(line);marvel_native_dialog_ordinary_release(d);return false;
}
bool marvel_native_dialog_ordinary_parse(MarvelNativeDialogOrdinary*d,MarvelNativePagedFont*f,MarvelCookedBytes text,float max,unsigned source_case){
 return parse(d,f,text,max,source_case,NULL,NULL);
}
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
bool marvel_native_dialog_ordinary_parse_bound(MarvelNativeDialogOrdinary*d,MarvelCookedBytes text,float max,unsigned source_case,void*ctx,MarvelDialogSourceMeasure route){
 return route&&parse(d,NULL,text,max,source_case,ctx,route);
}
#endif
static float advance(const MarvelNativeDialogLine*l,float step,bool pad){return step+(pad&&l->baseline_height+2>=step?l->baseline_height+2:0);}
bool marvel_native_dialog_ordinary_selection_height(const MarvelNativeDialogOrdinary*d,float step,bool pad,float*out){
 if(!d||!d->ready||!d->count||!out||!isfinite(step)||step<=0)return false;
 float h=0; /* #18179 subtracts first line baseline before render start/end
  * assignment; the difference therefore excludes first height term. */
 for(size_t i=0;i+1<d->count;i++)h+=advance(d->lines+i,step,pad);
 h+=d->lines[d->count-1].baseline_height;*out=(float)(int)h;return true;
}
bool marvel_native_dialog_ordinary_draw(const MarvelNativeDialogOrdinary*d,const MarvelNativeDialogOrdinaryStyle*s){
 if(!d||!d->ready||!s||s->line_offset_y<=0||s->box_width-2*s->text_offset_x!=d->width)return false;
 int rows=(int)((s->box_height-2*s->text_offset_y)/s->line_offset_y);if(rows<1)rows=1;
 if(d->count>(size_t)rows)return false;
 float x=s->x+s->offset_x+s->text_offset_x,y=s->y+s->offset_y+s->text_offset_y;
 if(s->center_vertical)y+=s->box_height*.5f-d->count*s->line_offset_y*.5f;
 for(size_t i=0;i<d->count;i++){
  const MarvelNativeDialogLine*l=d->lines+i;
  float lx=x+(i?0:s->first_line_offset_x)+(s->center?ceilf(d->width*.5f)-floorf(l->width*.5f):0);
  MarvelNativeFontAlignedLine a={.style={.x=lx,.y=y,.scale=1,.depth=s->depth,.color=s->color,.outline=s->outline,.source_original_alpha_blend=s->source_original_alpha_blend},.shadow_enabled=true,.shadow_x=s->shadow_x,.shadow_y=s->shadow_y,.shadow_color=s->shadow};
  if(!marvel_native_font_draw_aligned_line(d->font,(MarvelCookedBytes){d->text+l->offset,l->size},false,&a))return false;
  /* #18180 Render selects max visual-height+2 versus authored
   * line offset; #18179 measurement separately accumulates the pad. */
  if(s->auto_pad&&l->draw_height+2>=s->line_offset_y)y+=l->draw_height+2;
  else {y+=s->line_offset_y;if(!s->center)x+=s->line_offset_x;}
 }
 return true;
}

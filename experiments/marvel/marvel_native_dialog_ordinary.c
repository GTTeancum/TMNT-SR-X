#include "marvel_native_dialog_ordinary.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
static bool width(MarvelNativePagedFont*f,const uint8_t*b,size_t n,float*w){MarvelNativeFontLineMeasure m;if(!marvel_native_font_measure_line(f,(MarvelCookedBytes){b,n},false,false,&m))return false;*w=(float)(int)m.width;return true;}
static bool emit(MarvelNativeDialogOrdinary*d,const uint8_t*b,size_t n){
 if(d->count==MARVEL_DIALOG_ORDINARY_LINES||n>d->capacity-d->used)return false;
 MarvelNativeFontLineMeasure m,draw;float w;if(!width(d->font,b,n,&w)||!marvel_native_font_measure_line(d->font,(MarvelCookedBytes){b,n},false,true,&m)||!marvel_native_font_measure_line(d->font,(MarvelCookedBytes){b,n},false,false,&draw))return false;
 d->lines[d->count++]=(MarvelNativeDialogLine){d->used,n,w,m.height,draw.height};memcpy(d->text+d->used,b,n);d->used+=n;if(w>d->max_width)d->max_width=w;return true;
}
void marvel_native_dialog_ordinary_release(MarvelNativeDialogOrdinary*d){if(d){free(d->text);memset(d,0,sizeof*d);}}
bool marvel_native_dialog_ordinary_parse(MarvelNativeDialogOrdinary*d,MarvelNativePagedFont*f,MarvelCookedBytes text,float max,unsigned source_case){
 if(!d||d->ready||!marvel_native_paged_font_live(f)||(!text.data&&text.size)||text.size>65535||!isfinite(max)||max<=0||source_case>2)return false;
 uint8_t*line=malloc(text.size?text.size:1);d->text=malloc(text.size?text.size:1);if(!line||!d->text)goto fail;
 d->font=f;d->width=max;d->capacity=text.size;
 size_t i=0,len=0,last_space=0,last_space_source=0;bool pending_nl=false;
 while(i<text.size){
  uint8_t c=text.data[i];if(c>=128||c=='['||c=='\r')goto fail;
  if(source_case==1&&c>='A'&&c<='Z')c=(uint8_t)(c+32);
  if(source_case==2&&c>='a'&&c<='z')c=(uint8_t)(c-32);
  float w;if(!width(f,line,len,&w))goto fail;
  if((c==' '||pending_nl)&&(w>max||pending_nl)){
   if(w>max&&last_space>0){
    /* #18171 rewinds to source break, omits trailing space. */
    len=last_space;i=last_space_source+1;
   }else if(w>max&&!pending_nl){
    if(len==0||i==0)goto fail;
    --len;--i;
   }
   if(!emit(d,line,len))goto fail;
   len=last_space=0;pending_nl=false;continue;
  }
  if(c==' '){last_space=len;last_space_source=i;if(len)line[len++]=c;}
  else if(c=='\n')pending_nl=true;
  else line[len++]=c;
  i++;
 }
 float w;if(!width(f,line,len,&w))goto fail;
 if(w>max&&last_space>0){if(!emit(d,line,last_space))goto fail;memmove(line,line+last_space+1,len-last_space-1);len-=last_space+1;}
 if(len&&!emit(d,line,len))goto fail;
 free(line);d->ready=true;return true;
fail:free(line);marvel_native_dialog_ordinary_release(d);return false;
}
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

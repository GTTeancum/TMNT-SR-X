#include "marvel_native_frontend_text.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1u}
#define T(s) "ParisSerializer." s "ReadWriter"
static const MarvelFrontendField*field(const MarvelNativeMenuControl*n,const char*k){return n&&n->typed?marvel_cooked_frontend_field(n->typed,n->ordinal,k):NULL;}
static bool type(const MarvelNativeMenuControl*n,const char*k){return n&&n->source&&marvel_cooked_string_equals(n->source->base.reader_name,k);}
static bool fp(const MarvelNativeMenuControl*n,const char*k,float*out,unsigned count){const MarvelFrontendField*f=field(n,k);if(!f||f->kind!=MARVEL_FRONTEND_F32||f->count!=count)return false;for(unsigned i=0;i<count;i++){if(!isfinite(f->value.f[i]))return false;out[i]=f->value.f[i];}return true;}
static bool integer(const MarvelNativeMenuControl*n,const char*k,int32_t*out){const MarvelFrontendField*f=field(n,k);if(!f||f->kind!=MARVEL_FRONTEND_I32||f->count!=1)return false;*out=f->value.i[0];return true;}
static bool flag(const MarvelNativeMenuControl*n,const char*k,bool*out){const MarvelFrontendField*f=field(n,k);if(!f||f->kind!=MARVEL_FRONTEND_FLAG)return false;*out=f->value.flag;return true;}
static bool color(const MarvelNativeFrontendTextOps*o,const MarvelNativeMenuControl*n,const char*k,uint32_t*out){const MarvelFrontendField*f=field(n,k);if(!f||(f->kind!=MARVEL_FRONTEND_RGBA&&f->kind!=MARVEL_FRONTEND_OPTIONAL_COLOR))return false;if(f->kind==MARVEL_FRONTEND_OPTIONAL_COLOR&&f->value.color.id.size)return o->resolve_color&&o->resolve_color(o->ctx,f->value.color.id,out);*out=0;for(unsigned i=0;i<4;i++)*out|=(uint32_t)f->value.color.rgba[i]<<(8*i);return true;}
static bool case_text(MarvelCookedBytes raw,int mode,MarvelCookedBytes*out,uint8_t**owned){
 if((!raw.data&&raw.size)||raw.size>65535||mode<0||mode>2)return false;
 *owned=malloc(raw.size?raw.size:1);if(!*owned)return false;
 for(size_t i=0;i<raw.size;){uint8_t c=raw.data[i];if(c=='['){MarvelCookedBytes action;size_t n;if(!marvel_native_action_markup_token(raw,i,&action,&n))return false;memcpy(*owned+i,raw.data+i,n);i+=n;continue;}
  if(!c||c=='\r'||(c>=128&&mode))return false;
  if(mode==1&&c>='A'&&c<='Z')c=(uint8_t)(c+32);
  if(mode==2&&c>='a'&&c<='z')c=(uint8_t)(c-32);
  (*owned)[i++]=c;
 }
 *out=(MarvelCookedBytes){*owned,raw.size};return true;
}
static bool actual_text(const MarvelNativeFrontendTextOps*o,const MarvelNativeMenuControl*n,const MarvelNativeFrontendTextState*s,MarvelCookedBytes*out){
 if(s->has_text){*out=s->raw_text;return out->data||!out->size;}
 if(s->has_loc)return o->read_localized&&o->read_localized(o->ctx,s->loc_id,out);
 if(type(n,T("FloatTextControl")))return false; /* actual FloatString current value/format owner */
 const MarvelFrontendField*l=field(n,"Text"),*v=field(n,"OverrideString");
 if(!l||l->kind!=MARVEL_FRONTEND_STRING||!v||v->kind!=MARVEL_FRONTEND_STRING)return false;
 if(v->value.text.size){*out=v->value.text;return true;}
 if(!l->value.text.size){*out=(MarvelCookedBytes){0};return true;}
 return o->read_localized&&o->read_localized(o->ctx,l->value.text,out);
}
static bool action_measure(const MarvelNativeFrontendTextOps*o,MarvelNativePagedFont*f,MarvelCookedBytes id,uint64_t supplied,MarvelOriginalActionCombo*out){return o->action&&o->controller&&o->controller_source&&marvel_native_action_markup_measure(o->action,o->controller,o->controller_source,f,id,supplied,out);}
/* Source GameFont.MeasureString and Render walk actual raw source chars.
 * Previous raw ']' or '\\n' remains relevant for translucent outline. */
static bool line_walk(const MarvelNativeFrontendTextOps*o,MarvelNativePagedFont*f,MarvelCookedBytes s,bool next,bool prev,float scale,const MarvelNativeFontDrawStyle*style,bool skip_icons,MarvelNativeFontLineMeasure*out){
 MarvelNativeFontLineMeasure m={0};int32_t previous=prev?'\n':0;bool has_previous=prev;
 for(size_t i=0;i<s.size;){size_t end=i;while(end<s.size&&s.data[end]!='[')end++;
  if(end>i){MarvelCookedBytes part={s.data+i,end-i};MarvelNativeFontLineMeasure thism;bool more=end<s.size||next;
   if(!marvel_native_font_measure_line(f,part,more,false,&thism))return false;
   if(style){MarvelNativeFontDrawStyle d=*style;d.x+=m.width*scale;float advance;if(!marvel_native_font_draw_line_continued(f,part,more,previous,has_previous,&d,&advance))return false;}
   m.width+=thism.width;if(thism.height>m.height)m.height=thism.height;has_previous=true;i=end;
  }
  if(i<s.size){MarvelCookedBytes id;size_t n;MarvelOriginalActionCombo combo;
   if(scale!=1||!marvel_native_action_markup_token(s,i,&id,&n)||!action_measure(o,f,id,0,&combo))return false;
   if(style&&!skip_icons&&!marvel_native_action_markup_draw(o->action,o->controller,o->controller_source,f,&combo,style->x+m.width,style->y,style->depth,style->color))return false;
   /* Original GameFont.MeasureString action markup contributes only width;
    * native ButtonRender uses actual combo height separately at draw. */
   m.width+=combo.width;previous=']';has_previous=true;i+=n;
  }
 }
 *out=m;return true;
}
static bool measure_block(const MarvelNativeFrontendTextOps*o,MarvelNativePagedFont*f,MarvelCookedBytes text,float scale,int32_t break_size,MarvelNativeFontLineMeasure*out){
 MarvelNativeFontLineMeasure total={0},cap;
 if(!marvel_native_font_measure_line(f,B("A"),false,false,&cap))return false;
 for(size_t i=0,start=0;i<=text.size;i++)if(i==text.size||text.data[i]=='\n'){
  MarvelNativeFontLineMeasure m;MarvelCookedBytes line={text.data?text.data+start:NULL,i-start};
  if(!line_walk(o,f,line,i<text.size,start!=0,scale,NULL,false,&m))return false;
  if(m.width>total.width)total.width=m.width;
  if(m.height>total.height)total.height=m.height;
  if(i<text.size)total.height+=break_size?break_size:cap.height;
  start=i+1;
 }
 *out=total;return true;
}
static bool draw_block(const MarvelNativeFrontendTextOps*o,MarvelNativePagedFont*f,MarvelCookedBytes text,int32_t br,unsigned align,bool safe,const MarvelNativeFontDrawStyle*input,bool skip_icons){
 if(align>2)return false;
 MarvelNativeFontLineMeasure m;if(!measure_block(o,f,text,input->scale,br,&m))return false;
 MarvelNativeFontDrawStyle d=*input;if(align==1)d.x-=m.width*d.scale;else if(align==2)d.x-=ceilf(m.width*.5f)*d.scale;
 /* Original #15583 safe uses unscaled measured width. */
 if(safe){float margin=o->game_width*.05f;if(!(o->game_width>0))return false;if(d.x<margin)d.x=margin;else if(d.x+m.width>o->game_width-margin)d.x=o->game_width-margin-m.width;}
 d.x=nearbyintf(d.x);d.y=nearbyintf(d.y);
 for(size_t i=0,start=0;i<=text.size;i++)if(i==text.size||text.data[i]=='\n'){
  MarvelCookedBytes line={text.data?text.data+start:NULL,i-start};MarvelNativeFontLineMeasure ignored;
  if(!line_walk(o,f,line,i<text.size,start!=0,d.scale,&d,skip_icons,&ignored))return false;
  if(i<text.size)d.y+=br?br:m.height; /* #16177 default uses complete measured source text height */
  start=i+1;
 }
 return true;
}
static bool draw_dialog(const MarvelNativeFrontendTextOps*o,const MarvelNativeMenuControl*n,const MarvelNativeFrontendTextState*s,MarvelNativePagedFont*f,MarvelCookedBytes raw,int32_t mode,float x,float y,float z){
 if(!s->dialog_fully_disclosed)return false;
 MarvelNativeDialogOrdinaryStyle st={.x=x,.y=y,.depth=z,.source_original_alpha_blend=o->source_original_alpha_blend};float origin[2],off[2],line[2],shadow[2],box[2];
 if(!fp(n,"BoxSize",box,2)||!fp(n,"Offset",origin,2)||!fp(n,"TextOffset",off,2)||!fp(n,"LineOffset",line,2)||!fp(n,"DropShadowOffset",shadow,2)||!fp(n,"FirstLineOffsetX",&st.first_line_offset_x,1)||!flag(n,"CenterText",&st.center)||!flag(n,"CenterTextVertical",&st.center_vertical)||!flag(n,"AutoPadButtonLinesEnable",&st.auto_pad)||!color(o,n,"TextColor",&st.color)||!color(o,n,"OutlineColor",&st.outline)||!color(o,n,"DropShadowColor",&st.shadow))return false;
 st.box_width=s->has_box?s->box_width:box[0];st.box_height=s->has_box?s->box_height:box[1];st.offset_x=origin[0];st.offset_y=origin[1];st.text_offset_x=off[0];st.text_offset_y=off[1];st.line_offset_x=line[0];st.line_offset_y=line[1];st.shadow_x=shadow[0];st.shadow_y=shadow[1];
 if(s->has_color)st.color=s->color;
 if(s->has_outline)st.outline=s->outline;
 if(s->has_forced)st.color=s->forced_color;
 MarvelNativeDialogOrdinary plan={0};bool ok=marvel_native_dialog_ordinary_parse(&plan,f,raw,st.box_width-2*off[0],(unsigned)mode)&&marvel_native_dialog_ordinary_draw(&plan,&st);marvel_native_dialog_ordinary_release(&plan);return ok;
}
static bool button(const MarvelNativeFrontendTextOps*o,const MarvelNativeMenuControl*n,MarvelNativePagedFont*f,MarvelCookedBytes text,float x,float y,float z,MarvelNativeFontDrawStyle st,int32_t br,uint32_t shadow,float dx,float dy){
 int32_t action,alignment;if(!o->source_button_settings_ready||!o->read_menu_action||!integer(n,"Action",&action)||!integer(n,"Alignement",&alignment)||alignment<0||alignment>2)return false;
 MarvelCookedBytes id;uint64_t controller=0;MarvelOriginalActionCombo combo;
 if(!o->read_menu_action(o->ctx,n,action,&id,&controller)||!action_measure(o,f,id,controller,&combo))return false;
 MarvelNativeFontLineMeasure m;if(!measure_block(o,f,text,1,br,&m))return false;
 float width=m.width+combo.width+2;
 if(alignment==1)x-=width;else if(alignment==2)x-=(float)((int)width/2);
 float cx=x,cy=y+o->button_offset_y+(o->button_vertical_center?(float)(int)(combo.height/4.0f):0.f);
 st.x=x+combo.width+o->button_text_offset[0];st.y=y+o->button_text_offset[1];st.depth=z;
 if(dx||dy){MarvelNativeFontDrawStyle drop=st;drop.x+=dx;drop.y+=dy;drop.color=shadow;drop.gradient=0;if(!color(o,n,"DropShadowOutlineColor",&drop.outline)||!draw_block(o,f,text,br,0,false,&drop,true))return false;}
 return draw_block(o,f,text,br,0,false,&st,false)&&marvel_native_action_combo_draw_direct(o->action,o->controller,o->controller_source,f,&combo,cx,cy,z,st.color);
}
bool marvel_native_frontend_text_draw(void*v,const MarvelNativeMenuControl*n,float x,float y,float z){
 const MarvelNativeFrontendTextOps*o=v;if(!o||!o->owns_control||!o->owns_control(o->ctx,n)||!o->read_font||!isfinite(x)||!isfinite(y)||!isfinite(z))return false;
 MarvelNativeFrontendTextState s={0};if(o->read_state&&!o->read_state(o->ctx,n,&s))return false;
 MarvelCookedBytes raw;if(!actual_text(o,n,&s,&raw))return false;
 const MarvelFrontendField*field_font=field(n,"TextFont");int32_t mode;if(!field_font||field_font->kind!=MARVEL_FRONTEND_FONT||!integer(n,"Case",&mode))return false;
 MarvelNativePagedFont*f=o->read_font(o->ctx,field_font->value.text);if(!marvel_native_paged_font_live(f)||!f->frame_open)return false;
 if(type(n,T("DialogControl")))return raw.size?draw_dialog(o,n,&s,f,raw,mode,x,y,z):true;
 bool is_button=type(n,T("ButtonControl")),is_float=type(n,T("FloatTextControl")),is_menu=type(n,T("MenuTextControl"));if(!is_button&&!is_float&&!is_menu)return false;
 uint8_t*buf=NULL;MarvelCookedBytes text;if(!case_text(raw,mode,&text,&buf)){free(buf);return false;}
 MarvelNativeFontDrawStyle st={.x=x,.y=y,.depth=z,.scale=1,.source_original_alpha_blend=o->source_original_alpha_blend};uint32_t shadow;float offset[2];int32_t br=0,align=0;bool safe=false,ok=false;
 if(!color(o,n,"TextColor",&st.color)||!color(o,n,"OutlineColor",&st.outline)||!color(o,n,"TextGradientColor",&st.gradient)||!color(o,n,"DropShadowColor",&shadow)||!fp(n,"DropShadowOffset",offset,2))goto done;
 if(s.has_color)st.color=s.color;
 if(s.has_outline)st.outline=s.outline;
 if(s.has_forced){st.color=s.forced_color;if(is_menu)st.gradient=s.forced_color;}
 if(!is_float&&!integer(n,"LineBreakSize",&br))goto done;
 if(br<0)goto done;
 if(is_button){ok=button(o,n,f,text,x,y,z,st,br,shadow,offset[0],offset[1]);goto done;}
 if(!fp(n,"Scale",&st.scale,1)||st.scale<=0||!integer(n,"TextAlignement",&align)||align<0||align>2)goto done;
 if(is_float){float q[2];if(!fp(n,"TextOffset",q,2))goto done;st.x+=q[0];st.y+=q[1];}
 if(is_menu&&!flag(n,"KeepInSafeFrame",&safe))goto done;
 if(offset[0]||offset[1]){MarvelNativeFontDrawStyle drop=st;drop.x+=offset[0];drop.y+=offset[1];drop.color=shadow;drop.gradient=0;drop.outline=is_menu&&(st.outline>>24)?shadow:0;if(!draw_block(o,f,text,br,(unsigned)align,safe,&drop,false))goto done;}
 ok=draw_block(o,f,text,br,(unsigned)align,safe,&st,false);
done:free(buf);return ok;
}

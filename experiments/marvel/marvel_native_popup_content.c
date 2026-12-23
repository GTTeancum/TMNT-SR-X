#include "marvel_native_popup_content.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
static const MarvelFrontendField*field(const MarvelNativeMenuControl*c,const char*n){return c&&c->typed?marvel_cooked_frontend_field(c->typed,c->ordinal,n):NULL;}
static bool named(const MarvelNativeMenuControl*c,const char*n){return c&&c->source&&marvel_cooked_string_equals(c->source->base.name,n);}
static bool fp(const MarvelNativeMenuControl*c,const char*n,float*p,unsigned cnt){const MarvelFrontendField*f=field(c,n);if(!f||f->kind!=MARVEL_FRONTEND_F32||f->count!=cnt)return false;for(unsigned i=0;i<cnt;i++){if(!isfinite(f->value.f[i]))return false;p[i]=f->value.f[i];}return true;}
static bool flag(const MarvelNativeMenuControl*c,const char*n,bool*p){const MarvelFrontendField*f=field(c,n);if(!f||f->kind!=MARVEL_FRONTEND_FLAG)return false;*p=f->value.flag;return true;}
static bool color(const MarvelNativeMenuControl*c,const char*n,uint32_t*p){const MarvelFrontendField*f=field(c,n);if(!f||f->kind!=MARVEL_FRONTEND_RGBA)return false;*p=0;for(unsigned i=0;i<4;i++)*p|=(uint32_t)f->value.color.rgba[i]<<(8*i);return true;}
static MarvelCookedBytes str(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static MarvelNativePagedFont*get_font(MarvelNativePopupContent*p,MarvelCookedBytes id){
 MarvelNativePagedFont*f=p->read_live_font?p->read_live_font(p->font_ctx,id):marvel_native_font_manager_get(p->fonts,id);
 if(!marvel_native_paged_font_live(f))return NULL;
 if(p->scoped_visual_only){
  const char*base=f->font_key;for(const char*q=base;*q;q++)if(*q=='\\'||*q=='/')base=q+1;
  size_t n=strlen(base);if(n<8||strcmp(base+n-8,"Settings")||n-8!=id.size||memcmp(base,id.data,id.size))return NULL;
 }
 return f;
}
static MarvelNativePopupDialog*dialog(MarvelNativePopupContent*p,const MarvelNativeMenuControl*c){if(!p)return NULL;if(named(c,"TitleText"))return p->dialogs;if(named(c,"DialogControl"))return p->dialogs+1;return NULL;}
bool marvel_native_popup_measure_dialog(void*v,const MarvelNativeMenuControl*c,MarvelCookedBytes text,float requested,bool centered,MarvelSourcePopupDialogMeasure*out){
 MarvelNativePopupContent*p=v;MarvelNativePopupDialog*d=dialog(p,c);if(!d||!out||!isfinite(requested)||requested<=0)return false;
 const MarvelFrontendField*font=field(c,"TextFont"),*cs=field(c,"Case");
 if(!font||font->kind!=MARVEL_FRONTEND_FONT||!cs||cs->kind!=MARVEL_FRONTEND_I32||cs->value.i[0]<0||cs->value.i[0]>2)return false;
 MarvelNativePagedFont*f=get_font(p,font->value.text);if(!f)return false;
 MarvelNativeDialogOrdinaryStyle s={.box_width=requested,.center=centered,.source_original_alpha_blend=true};float origin[2],textoff[2],line[2],shadow[2],box[2];
 if(!fp(c,"BoxSize",box,2)||!fp(c,"Offset",origin,2)||!fp(c,"TextOffset",textoff,2)||!fp(c,"LineOffset",line,2)||!fp(c,"DropShadowOffset",shadow,2)||!fp(c,"FirstLineOffsetX",&s.first_line_offset_x,1)||!flag(c,"CenterTextVertical",&s.center_vertical)||!flag(c,"AutoPadButtonLinesEnable",&s.auto_pad)||!color(c,"TextColor",&s.color)||!color(c,"OutlineColor",&s.outline)||!color(c,"DropShadowColor",&s.shadow))return false;
 s.box_height=box[1];s.offset_x=origin[0];s.offset_y=origin[1];s.text_offset_x=textoff[0];s.text_offset_y=textoff[1];s.line_offset_x=line[0];s.line_offset_y=line[1];s.shadow_x=shadow[0];s.shadow_y=shadow[1];
 marvel_native_dialog_ordinary_release(&d->layout);
 if(!marvel_native_dialog_ordinary_parse(&d->layout,f,text,requested-2*s.text_offset_x,(unsigned)cs->value.i[0]))return false;
 float h;if(!marvel_native_dialog_ordinary_selection_height(&d->layout,s.line_offset_y,s.auto_pad,&h))return false;
 d->control=c;d->style=s;d->original_box_h=box[1];
 *out=(MarvelSourcePopupDialogMeasure){.actual_box_width=requested,.selection_height=h,.position_x=c->x,.text_offset_y=s.text_offset_y,.lines=d->layout.count};return true;
}
static bool uppercase(MarvelCookedBytes b,uint8_t out[256],MarvelCookedBytes*t){if(!b.data||!b.size||b.size>256)return false;for(size_t i=0;i<b.size;i++){uint8_t c=b.data[i];if(c>=128||c=='['||c=='\n')return false;out[i]=(c>='a'&&c<='z')?(uint8_t)(c-32):c;}*t=(MarvelCookedBytes){out,b.size};return true;}
bool marvel_native_popup_measure_selection(void*v,const MarvelNativeMenuControl*c,MarvelCookedBytes labels[2],float spacing,float*selection,float*child){
 MarvelNativePopupContent*p=v;if(!p||!named(c,"SelectionMenuControl")||!labels||!selection||!child||!isfinite(spacing)||spacing<=0)return false;
 MarvelNativePagedFont*f=get_font(p,str("Groundhog"));if(!f)return false;
 for(unsigned i=0;i<2;i++){uint8_t buf[256];MarvelCookedBytes upper;MarvelNativeFontLineMeasure m;if(!uppercase(labels[i],buf,&upper)||!marvel_native_font_measure_line(f,upper,false,false,&m)||m.height<=0)return false;}
 /* #15441 source horizontal two options: max(16,2*Offset.Y)=16;
  * #9828 reads existing source selection child zones before refresh. */
 if(!c->typed||c->ordinal>=c->typed->count)return false;
 size_t n=marvel_cooked_frontend_named_child(c->typed,c->ordinal,"Cursor");if(n>=c->typed->count)return false;
 const MarvelFrontendField*sz=marvel_cooked_frontend_field(c->typed,n,"Size");if(!sz||sz->kind!=MARVEL_FRONTEND_I32||sz->count!=4||sz->value.i[3]<=0)return false;
 *selection=16;*child=(float)sz->value.i[3];return true;
}
bool marvel_native_popup_eula_visual_scope(MarvelNativePopupContent*p,MarvelNativeMenuTree*t,void*fc,MarvelNativePagedFont*(*read)(void*,MarvelCookedBytes),MarvelNativeMenuTextureOwner*tex,const MarvelControllerOriginalContent*ts,float rx,float ry,bool centered,MarvelCookedBytes title,MarvelCookedBytes msg,MarvelCookedBytes opts[2]){
 if(!p||p->ready||!t||!t->live||!read||!tex||!ts||!opts)return false;
 p->font_ctx=fc;p->read_live_font=read;p->scoped_visual_only=true;p->textures=tex;p->texture_source=ts;
 const MarvelSourcePopupVisualOps ops={.ctx=p,.measure_dialog=marvel_native_popup_measure_dialog,.measure_selection=marvel_native_popup_measure_selection};
 if(!marvel_source_popup_visual_prepare(&p->visual,t,&ops,rx,ry,true,centered,title,msg,opts)){marvel_native_popup_content_release(p);return false;}
 p->ready=true;return true;
}
bool marvel_native_popup_eula_prepare(MarvelNativePopupContent*p,MarvelNativeMenuTree*t,MarvelNativeFontManager*f,MarvelNativeMenuTextureOwner*tex,const MarvelControllerOriginalContent*ts,const MarvelOriginalLocOwner*l,const MarvelOriginalLocRuntimeOps*lo,float rx,float ry,bool centered){
 if(!p||p->ready||!t||!t->live||!marvel_native_font_manager_live(f)||!tex||!ts||!marvel_original_loc_live(l,lo)||l->selected!=0)return false;
 p->fonts=f;p->textures=tex;p->texture_source=ts;
 MarvelCookedBytes title,msg,opts[2];char tmp[128];
 if(marvel_original_loc_index(l,str("eulaTitle"))<0||marvel_original_loc_index(l,str("eulaMessage"))<0||marvel_original_loc_index(l,str("mnuAccept"))<0||marvel_original_loc_index(l,str("mnuRefuse"))<0)goto fail;
 if(!marvel_original_loc_read(l,lo,str("eulaTitle"),tmp,sizeof tmp,&title)||!marvel_original_loc_read(l,lo,str("eulaMessage"),tmp,sizeof tmp,&msg)||!marvel_original_loc_read(l,lo,str("mnuAccept"),tmp,sizeof tmp,opts)||!marvel_original_loc_read(l,lo,str("mnuRefuse"),tmp,sizeof tmp,opts+1))goto fail;
 const MarvelSourcePopupVisualOps ops={.ctx=p,.measure_dialog=marvel_native_popup_measure_dialog,.measure_selection=marvel_native_popup_measure_selection};
 if(!marvel_source_popup_visual_prepare(&p->visual,t,&ops,rx,ry,true,centered,title,msg,opts))goto fail;
 p->ready=true;return true;
fail:marvel_native_popup_content_release(p);return false;
}
bool marvel_native_popup_draw_text(void*v,const MarvelNativeMenuControl*c,float x,float y,float depth){
 MarvelNativePopupContent*p=v;MarvelNativePopupDialog*d=dialog(p,c);if(!p||!p->ready||!d||d->control!=c)return false;
 MarvelNativeDialogOrdinaryStyle s=d->style;s.x=x;s.y=y;s.depth=depth;
 const MarvelSourceFrontendVisualOverride*o=marvel_source_popup_override(&p->visual,c->id);
 if(o&&o->has_box){s.box_width=o->box_width;s.box_height=o->box_height;}
 return marvel_native_dialog_ordinary_draw(&d->layout,&s);
}
bool marvel_native_popup_draw_ninepatch(void*v,const MarvelNativeMenuControl*c,float x,float y,float depth){
 MarvelNativePopupContent*p=v;if(!p||!p->ready||!c)return false;
 const MarvelFrontendField*k=field(c,"TexturePath"),*sz=field(c,"Size");if(!k||k->kind!=MARVEL_FRONTEND_STRING||!sz||sz->kind!=MARVEL_FRONTEND_I32||sz->count!=4)return false;
 MarvelNinePatchSource s={.x=x,.y=y};memcpy(s.size,sz->value.i,sizeof s.size);
 const char*names[]={"MarginLeft","MarginRight","MarginTop","MarginBottom"};uint32_t*values[]={&s.left,&s.right,&s.top,&s.bottom};
 for(unsigned i=0;i<4;i++){const MarvelFrontendField*f=field(c,names[i]);if(!f||f->kind!=MARVEL_FRONTEND_U32)return false;*values[i]=f->value.u;}
 if(!flag(c,"StretchMiddle",&s.stretch_middle))return false;
 const MarvelSourceFrontendVisualOverride*o=marvel_source_popup_override(&p->visual,c->id);if(o&&o->has_box){s.size[2]=(int32_t)o->box_width;s.size[3]=(int32_t)o->box_height;}
 const MarvelNativeControllerTexture*view=NULL;
 if(!marvel_native_menu_texture_load(p->textures,p->texture_source,k->value.text,&view))return false;
 return marvel_native_ninepatch_draw(p->textures,p->texture_source,view,&s,depth,0xffffffffu);
}
bool marvel_native_popup_draw_label(MarvelNativePopupContent*p,MarvelCookedBytes label,float x,float y,float depth,unsigned align,bool disabled){
 if(!p||!p->ready)return false;
 uint8_t buf[256];MarvelCookedBytes upper;if(!uppercase(label,buf,&upper))return false;
 MarvelNativePagedFont*f=get_font(p,str("Groundhog"));if(!f)return false;
 MarvelNativeFontAlignedLine a={.style={.x=x,.y=y,.scale=1,.depth=depth,.color=disabled?0xff939393u:0xff07d3f7u,.outline=0xff000000u,.source_original_alpha_blend=true},.alignment=align,.shadow_enabled=true,.shadow_outline_matches_main=true,.shadow_y=1,.shadow_color=0xff000000u};
 return marvel_native_font_draw_aligned_line(f,upper,false,&a);
}
void marvel_native_popup_content_release(MarvelNativePopupContent*p){if(p){for(unsigned i=0;i<2;i++)marvel_native_dialog_ordinary_release(&p->dialogs[i].layout);memset(p,0,sizeof*p);}}

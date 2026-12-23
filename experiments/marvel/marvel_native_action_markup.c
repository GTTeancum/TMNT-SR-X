#include "marvel_native_action_markup.h"
#include <string.h>
#include <math.h>
#define K(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static int32_t preswap(const MarvelCookedPlayerInputData*i,bool actual_swap){
 /* Original InputData.GetPreswappedInputID #11956 / InputManager
  * ApplySwapAcceptCancelSetting #12076. Only source IDs 0 and 1 swap. */
 if(i->swap_a_and_b&&actual_swap&&(i->input_id==0||i->input_id==1))return 1-i->input_id;
 return i->input_id;
}
bool marvel_native_action_combo_select(const MarvelOriginalEffectiveAction*a,MarvelOriginalActionCombo*out){
 if(!a||!out||!a->controller||!a->source_generation||!a->actual_is_controller||a->controller_type==13||
    a->button_family<0||a->button_family>=9||(!a->inputs&&a->input_count))return false;
 MarvelOriginalActionCombo c={.source=*a,.family=a->forced_button_family==10?a->button_family:a->forced_button_family};
 if(c.family<0||c.family>=9)return false;
 const MarvelCookedPlayerInputData*first=NULL;
 for(size_t i=0;i<a->input_count;i++)if(a->inputs[i].input_source==0||a->inputs[i].input_source==1){first=a->inputs+i;break;}
 /* Original source clears list and returns false if no eligible input;
  * GameFont ignores Boolean and measures the empty combo. */
 if(first){
  if(first->combo_group_index==-1)c.ids[c.count++]=preswap(first,a->actual_swap_accept_cancel);
  else for(size_t i=0;i<a->input_count;i++)if(a->inputs[i].combo_group_index==first->combo_group_index){
   if(c.count==MARVEL_ACTION_MARKUP_BUTTON_LIMIT)return false;
   c.ids[c.count++]=preswap(a->inputs+i,a->actual_swap_accept_cancel);
  }
 }
 *out=c;return true;
}
static bool button_dimensions(const MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c,int32_t id,int32_t family,float*w,float*h){
 *w=*h=0;
 if(id==-1)return true; /* original MeasureButton explicit empty */
 if(id<0||id>=28)return false; /* custom IDs are a separate original owner */
 const char*k=marvel_controller_source_key(id,family,false);
 if(!k)return false;
 if(!*k)return true; /* source intentional empty native texture */
 const MarvelNativeControllerTexture*t=marvel_native_controller_button(o,c,id,family,false);
 if(!t)return false;
 *w=(float)t->width;*h=(float)t->height;return true;
}
bool marvel_native_action_markup_measure(const MarvelOriginalActionMarkupOps*ops,const MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c,
 MarvelNativePagedFont*f,MarvelCookedBytes id,uint64_t controller,MarvelOriginalActionCombo*out){
 if(!ops||!ops->effective_action||!ops->owns_effective_action||!out||!id.data||!id.size||
    !marvel_native_controller_live(o,c)||!marvel_native_paged_font_live(f))return false;
 MarvelOriginalEffectiveAction a;MarvelOriginalActionCombo combo;
 if(!ops->effective_action(ops->ctx,id,controller,&a)||!eq(id,a.action_id)||!ops->owns_effective_action(ops->ctx,&a)||
    (controller&&a.controller!=controller)||!marvel_native_action_combo_select(&a,&combo))return false;
 for(size_t i=0;i<combo.count;i++){
  float w,h;if(!button_dimensions(o,c,combo.ids[i],combo.family,&w,&h))return false;
  combo.width+=w;if(h>combo.height)combo.height=h;
 }
 if(combo.count>1){
  MarvelNativeFontLineMeasure plus;if(!marvel_native_font_measure_line(f,K("+"),false,false,&plus))return false;
  combo.width+=plus.width*(combo.count-1u);if(plus.height>combo.height)combo.height=plus.height;
 }
 *out=combo;return true;
}
static bool combo_draw(const MarvelOriginalActionMarkupOps*ops,const MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c,
 MarvelNativePagedFont*f,const MarvelOriginalActionCombo*combo,float x,float y,float depth,uint32_t color,bool text_markup){
 if(!ops||!ops->owns_effective_action||!combo||!ops->owns_effective_action(ops->ctx,&combo->source)||
    !ops->button_flash||!ops->keep_in_view||!marvel_native_paged_font_live(f)||!f->frame_open||
    !isfinite(x)||!isfinite(y)||!isfinite(depth))return false;
 MarvelOriginalActionCombo check;
 if(!marvel_native_action_combo_select(&combo->source,&check)||check.count!=combo->count||check.family!=combo->family||
    memcmp(check.ids,combo->ids,combo->count*sizeof combo->ids[0]))return false;
 /* Source GameFont.Render #16177 suppresses the actual whole button combo
  * for exact opaque black text (drop shadow), yet advances measured width. */
 if(text_markup&&(color==0xff000000u||!(color>>24)))return true;
 if((color>>24)!=255)return false; /* native source premultiplied alpha not yet proved */
 if(text_markup){
  MarvelNativeFontLineMeasure cap;
  if(!marvel_native_font_measure_line(f,K("A"),false,false,&cap))return false;
  /* GameFont.Render action branch subtracts this vertical alignment offset
   * prior to original ButtonRender.RenderButtonCombo. */
  y-=(float)((int)((cap.height-combo->height)*.5f)-1);
 }
 bool keep;float gw,gh;if(!ops->keep_in_view(ops->ctx,&keep,&gw,&gh))return false;
 if(keep&&(!isfinite(gw)||!isfinite(gh)||gw<=0||gh<=0))return false;
 for(size_t i=0;i<combo->count;i++){
  x=floorf(x);y=floorf(y);
  if(i){
   MarvelNativeFontLineMeasure plus;
   if(!marvel_native_font_measure_line(f,K("+"),false,false,&plus))return false;
   MarvelNativeFontDrawStyle style={.x=nearbyintf(x),.y=nearbyintf(y-combo->height*.25f),.scale=1,.depth=depth,.color=color};
   float advance;if(!marvel_native_font_draw_line(f,K("+"),false,&style,&advance))return false;
   x+=plus.width;
  }
  int32_t id=combo->ids[i];float w,h;
  if(!button_dimensions(o,c,id,combo->family,&w,&h))return false;
  if(id!=-1&&w>0&&h>0){
   float timer;bool disable,force;
   if(!ops->button_flash(ops->ctx,combo->source.controller,id,&timer,&disable,&force)||!isfinite(timer))return false;
   bool flash=(timer>0&&!disable)||force;const char*key=marvel_controller_source_key(id,combo->family,flash);
   if(!key)return false;
   if(*key){
    const MarvelNativeControllerTexture*t=marvel_native_controller_button(o,c,id,combo->family,flash);
    if(!t)return false;
    /* GameFontInfo BaseLine and HeightFromBaseLine both return FontSize
     * (#16103/#16104); literal source ButtonRender offset = -height-1. */
    float dx=x,dy=y-(float)t->height-1.0f;
    if(keep){if(dx<0)dx=0;else if(dx+t->width>gw)dx=gw-t->width;
      if(dy<0)dy=0;else if(dy+t->height>gh)dy=gh-t->height;}
    if(!marvel_native_draw_controller_texture(t,nearbyintf(dx),nearbyintf(dy),depth,0xffffffffu))return false;
   }
  }
  x+=w;
 }
 return true;
}
bool marvel_native_action_markup_draw(const MarvelOriginalActionMarkupOps*ops,const MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c,
 MarvelNativePagedFont*f,const MarvelOriginalActionCombo*combo,float x,float y,float depth,uint32_t color){
 return combo_draw(ops,o,c,f,combo,x,y,depth,color,true);
}
bool marvel_native_action_combo_draw_direct(const MarvelOriginalActionMarkupOps*ops,const MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c,
 MarvelNativePagedFont*f,const MarvelOriginalActionCombo*combo,float x,float y,float depth,uint32_t color){
 return combo_draw(ops,o,c,f,combo,x,y,depth,color,false);
}
bool marvel_native_action_markup_token(MarvelCookedBytes source,size_t i,MarvelCookedBytes*out,size_t*n){
 static const char pre[]="[action=";
 if(!source.data||!out||!n||i>source.size||sizeof pre-1>source.size-i||memcmp(source.data+i,pre,sizeof pre-1))return false;
 size_t start=i+sizeof pre-1,end=start;
 while(end<source.size&&source.data[end]!=']'){
  if(source.data[end]=='['||source.data[end]=='\n'||!source.data[end])return false;
  end++;
 }
 if(end==source.size||end==start)return false;
 *out=(MarvelCookedBytes){source.data+start,end-start};*n=end-i+1;return true;
}

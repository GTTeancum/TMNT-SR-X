#include "marvel_frontend_display_content_owner.h"
#include <string.h>
#include <math.h>
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool source_scope(const MarvelFrontendRenderScope*s){
 return s&&s->ready&&!s->failed&&s->tree.live&&s->tree.typed&&s->ops&&s->ops->owns_source_menu&&
    s->ops->owns_source_menu(s->ops->ctx,s->tree.typed,s->tree.content_owner)&&
    (!s->source_save||(s->ops->owns_source_save&&s->ops->owns_source_save(s->ops->ctx,s->source_save)&&
      s->source_save->live&&!s->source_save->failed&&!s->source_save->save.accepted_eula&&
      s->source_save->save.save_disabled&&!s->source_save->save.used&&!s->source_save->save.request_save));
}
static bool language(MarvelFrontendDisplayContentOwner*o,int*out){
 if(!o||!o->ops||!o->loc||o->loc->generation!=o->generation||!marvel_original_loc_source_closure(o->loc)||
    !o->ops->read_scope_language||!o->ops->read_scope_language(o->ops->ctx,o->loc,out)||*out<0||*out>=MARVEL_ORIGINAL_LANGUAGE_COUNT)return false;
 if(o->loc->initialized&&o->loc->selected!=*out)return false;
 for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++)
  if(!o->ops->owns_cooked(o->ops->ctx,marvel_original_loc_languages[i].source_key,o->loc->languages[i].source,o->generation))return false;
 return true;
}
static bool engine(MarvelFrontendDisplayContentOwner*o){
 return o&&o->ops&&equal(o->engine,o->engine_ui.source)&&
     o->ops->owns_cooked(o->ops->ctx,"Global\\EngineSettings",o->engine,o->generation);
}
static bool priorities(void*u,MarvelCookedBytes b){
 MarvelFrontendDisplayContentOwner*o=u;
 return o&&o->ready&&!o->failed&&source_scope(o->scope)&&equal(o->priorities,b)&&
    o->ops->owns_cooked(o->ops->ctx,"Global\\RenderPriorities",b,o->generation);
}
static bool active(MarvelFrontendDisplayContentOwner*o){
 return o&&o->ready&&!o->failed&&source_scope(o->scope)&&engine(o);
}
static MarvelNativePagedFont*font(void*u,MarvelCookedBytes id){
 MarvelFrontendDisplayContentOwner*o=u;
 return active(o)&&o->font_stream&&o->font_stream->generation==o->generation?marvel_frontend_font_stream_read(o->font_stream,id):NULL;
}
static bool localized(void*u,MarvelCookedBytes id,MarvelCookedBytes*out){
 MarvelFrontendDisplayContentOwner*o=u;int index;
 if(!out||!active(o)||(!id.data&&id.size)||!language(o,&index)||index!=o->language)return false;
 if(!id.size){*out=(MarvelCookedBytes){0};return true;}
 int n=marvel_original_loc_index(o->loc,id);
 if(n>=0){*out=o->loc->languages[index].rows[n].value;return true;}
 const char prefix[]="INVALID STRING: ";
 if(id.size>sizeof o->missing_loc-sizeof prefix)return false;
 memcpy(o->missing_loc,prefix,sizeof prefix-1);memcpy(o->missing_loc+sizeof prefix-1,id.data,id.size);
 *out=(MarvelCookedBytes){(const uint8_t*)o->missing_loc,sizeof prefix-1+id.size};o->missing_loc[out->size]=0;return true;
}
static bool color(void*u,MarvelCookedBytes id,uint32_t*out){
 MarvelFrontendDisplayContentOwner*o=u;return active(o)&&marvel_cooked_boot_engine_ui_color(&o->engine_ui,id,out);
}
static bool keep(void*u,bool*on,float*w,float*h){
 MarvelFrontendDisplayContentOwner*o=u;
 return active(o)&&o->character&&on&&w&&h&&o->ops->read_button_keep_in_view&&
  o->ops->read_button_keep_in_view(o->ops->ctx,on,w,h)&&*w==o->engine_ui.resolution[0]&&*h==o->engine_ui.resolution[1];
}
static bool line(void*u,float x,float y,float bx,float by,unsigned width,uint32_t color,float z){
 MarvelFrontendDisplayContentOwner*o=u;bool blend;
 return active(o)&&!o->character&&isfinite(x)&&isfinite(y)&&isfinite(bx)&&isfinite(by)&&isfinite(z)&&width==2&&
  o->ops->read_original_alpha_blend(o->ops->ctx,&blend)&&blend==o->resources.source_original_alpha_blend&&
  o->ops->draw_actual_source_line&&o->ops->draw_actual_source_line(o->ops->ctx,x,y,bx,by,width,color,z);
}
bool marvel_frontend_display_content_prepare(MarvelFrontendDisplayContentOwner*o,const MarvelFrontendRenderScope*s,
 const MarvelFrontendDisplayContentOps*ops,uint64_t gen,MarvelCookedBytes engine_bytes,MarvelCookedBytes pri,
 const MarvelOriginalLocOwner*loc,MarvelFrontendFontStreamOwner*fonts,MarvelFrontendRetainedAnimOwner*anim,
 MarvelFrontendRawContentOwner*raw,MarvelNativeMenuTextureOwner*menu,const MarvelNativeControllerOwner*controllers){
 if(!o||o->ready||o->failed||!source_scope(s)||!ops||!ops->owns_cooked||!ops->read_original_alpha_blend||
    !gen||!loc||!fonts||fonts->generation!=gen||!marvel_frontend_font_stream_live(fonts)||
    !anim||!anim->ready||!anim->source||!anim->source->accepted_manifest||!pri.data||!pri.size||
    !ops->owns_cooked(ops->ctx,"Global\\EngineSettings",engine_bytes,gen)||
    !ops->owns_cooked(ops->ctx,"Global\\RenderPriorities",pri,gen))return false;
 const bool character=marvel_cooked_string_equals(s->tree.typed->key,"Menu\\Project\\CharacterSelect");
 if(!character&&!marvel_cooked_string_equals(s->tree.typed->key,"Menu\\Project\\MissionSelect"))return false;
 if(character&&(!raw||!raw->ready||raw->failed||raw->generation!=gen||!menu||!menu->prepared||menu->generation!=gen||
    !controllers||raw->controller!=controllers||raw->menu!=menu||!marvel_native_controller_live(controllers,&raw->content)||
    !ops->read_button_keep_in_view))return false;
 if(!character&&!ops->draw_actual_source_line)return false;
 o->ops=ops;o->scope=s;o->font_stream=fonts;o->raw=raw;o->loc=loc;o->engine=engine_bytes;o->priorities=pri;o->generation=gen;o->character=character;
 bool blend=false;
 if(!marvel_cooked_boot_engine_ui_settings(engine_bytes,o->colors,64,&o->engine_ui)||
    !language(o,&o->language)||!ops->read_original_alpha_blend(ops->ctx,&blend)){o->failed=true;return false;}
 o->resources=(MarvelFrontendScopeDisplayResources){.ctx=o,.animations=anim,.original_priorities=pri,.owns_original_priorities=priorities,
   .read_font=font,.read_localized=localized,.resolve_color=color,.menu_textures=menu,.texture_source=raw?&raw->content:NULL,
   .controller=controllers,.controller_source=raw?&raw->content:NULL,.keep_source_button_in_view=keep,
   .game_width=o->engine_ui.resolution[0],.game_height=o->engine_ui.resolution[1],
   .button_text_offset={o->engine_ui.button_text_offset[0],o->engine_ui.button_text_offset[1]},.button_offset_y=o->engine_ui.button_offset[1],
   .button_vertical_center=o->engine_ui.vertical_center,.source_button_settings_ready=true,.source_original_alpha_blend=blend,.draw_source_line=line};
 o->ready=true;return true;
}
const MarvelFrontendScopeDisplayResources*marvel_frontend_display_content_resources(MarvelFrontendDisplayContentOwner*o){
 int selected;
 return active(o)&&priorities(o,o->priorities)&&language(o,&selected)&&selected==o->language?&o->resources:NULL;
}

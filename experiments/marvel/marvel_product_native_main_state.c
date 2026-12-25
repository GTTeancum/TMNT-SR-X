#include "marvel_product_native_main_state.h"
#include <string.h>
#include <math.h>
static bool owns(void*u,uint64_t id,const MarvelNativeMenuTree*t){MarvelProductNativeMainState*n=u;return n&&n->prepared&&n->boot&&n->boot->context==id&&t==&n->boot->tree&&marvel_product_native_overlay_boot_main_owns(n->overlays,id,n->boot->content,&n->boot->typed);}
static bool initialized(void*u,uint64_t id,const MarvelNativeMenuTree*t){MarvelProductNativeMainState*n=u;return owns(u,id,t)&&n->boot->menu.initialized&&marvel_product_native_overlay_boot_main_presenter_owns(n->overlays,n->boot);}
static bool disable(void*u,uint64_t id,bool v){MarvelProductNativeMainState*n=u;return initialized(u,id,&n->boot->tree)&&v&&n->source->set_multidash_creation_disabled(n->source->ctx,id,v);}
static bool arrow(void*u,uint64_t id,const char*k,uint64_t*out){MarvelProductNativeMainState*n=u;return initialized(u,id,&n->boot->tree)&&n->source->load_actual_arrow(n->source->ctx,id,k,out);}
static bool arrow_owns(void*u,uint64_t id,const char*k,uint64_t a){MarvelProductNativeMainState*n=u;return initialized(u,id,&n->boot->tree)&&n->source->owns_actual_arrow(n->source->ctx,id,k,a);}
static bool option(void*u,MarvelProductMainMenuSettings*out){
 MarvelProductNativeMainState*n=u;MarvelProductFrontendContentOwner*f=n->overlays->globals->frontend;
 if(!initialized(u,n->boot->context,&n->boot->tree)||!f->loc_ready||!n->source->read_actual_options(n->source->ctx,out)||out->language!=(unsigned)f->loc.selected||out->language_count!=13)return false;return true;
}
static bool language(void*u,size_t i,const char**out){MarvelProductNativeMainState*n=u;if(!out||!n->overlays->globals->frontend->loc_ready||i>=13)return false;*out=marvel_original_loc_languages[i].name;return *out!=NULL;}
static bool style(void*u,const MarvelProductMainMenuStyle*s){MarvelProductNativeMainState*n=u;if(!s||n->style_set||!s->font||strcmp(s->font,"Groundhog")||s->selected!=0xff07d3f7u||s->unselected!=s->selected||s->disabled!=0xff939393u||s->outline!=0xff000000u||s->shadow_x||s->shadow_y!=1||s->source_case!=2)return false;n->style=*s;n->style_set=true;return true;}
static bool button(void*u,uint64_t id,const char*font,uint32_t text,uint32_t outline,uint32_t gradient,float x,float y,unsigned c){
 MarvelProductNativeMainState*n=u;MarvelProductMenuContext*m=&n->boot->menu;if(!initialized(u,id,&n->boot->tree)||!font)return false;
 /* Original MainMenu.Init repeats exact ButtonDisplay.SetupStyle values. */
 m->button.font=font;m->button.text=text;m->button.outline=outline;m->button.gradient=gradient;m->button.shadow=0xff000000u;m->button.shadow_offset[0]=x;m->button.shadow_offset[1]=y;m->button.text_case=c;return true;
}
static bool reset(void*u,uint64_t id,MarvelNativeMenuTree*t){MarvelProductNativeMainState*n=u;return marvel_product_native_overlay_boot_main_reset(n->overlays,id,t);}
static bool saved(void*u,unsigned*out){MarvelProductNativeMainState*n=u;return marvel_product_source_game_info_main_save_state(n->overlays->globals->source_singletons,out);}
static bool version(void*u,const char**out){MarvelProductNativeMainState*n=u;return n->source->read_actual_version(n->source->ctx,out);}
static bool text(void*u,uint64_t id,const char*s){MarvelProductNativeMainState*n=u;MarvelNativeMenuControl*q=marvel_native_menu_control(&n->boot->tree,id);return q&&marvel_cooked_string_equals(q->source->base.name,"VersionNumber")&&marvel_product_menu_controls_set_text(&n->overlays->registered_main.controls,q,s);}
static bool color(MarvelNativeMenuControl*q,const char*k,uint32_t*out){const MarvelFrontendField*f=marvel_cooked_frontend_field(q->typed,q->ordinal,k);if(!f||(f->kind!=MARVEL_FRONTEND_RGBA&&f->kind!=MARVEL_FRONTEND_OPTIONAL_COLOR))return false;*out=(uint32_t)f->value.color.rgba[0]|(uint32_t)f->value.color.rgba[1]<<8|(uint32_t)f->value.color.rgba[2]<<16|(uint32_t)f->value.color.rgba[3]<<24;return true;}
static bool fade(void*u,uint64_t id,uint32_t c){MarvelProductNativeMainState*n=u;MarvelNativeMenuControl*q=marvel_native_menu_control(&n->boot->tree,id);uint32_t old;if(!q||!marvel_cooked_string_equals(q->source->base.name,"Fade")||!color(q,"Color",&old))return false;return marvel_product_menu_controls_set_box(&n->overlays->registered_main.controls,q,(old&0xffffffu)|(c&0xff000000u));}
static bool press(void*u,uint64_t id,float a,float b){MarvelProductNativeMainState*n=u;MarvelNativeMenuControl*q=marvel_native_menu_control(&n->boot->tree,id);uint32_t c,o=0xff8c355bu; /* original PRESS_START_OUTLINE_COLOR */
 if(!q||!marvel_cooked_string_equals(q->source->base.name,"PressAnyButton")||!color(q,"TextColor",&c)||!isfinite(a)||!isfinite(b)||a<0||a>1||b<0||b>1)return false;
 if(!n->boot->main.title_entered){if(n->boot->menu.state!=255||!n->boot->main.reset)return false;n->boot->menu.state=1;}
 return marvel_product_menu_controls_set_colors(&n->overlays->registered_main.controls,q,(c&0xffffffu)|((uint32_t)(a*255.f)<<24),(o&0xffffffu)|((uint32_t)(b*255.f)<<24));
}
static bool id_source(void*u,uint64_t*out){MarvelProductNativeMainState*n=u;MarvelProductGlobalServices*g=n->overlays->globals;if(!out||*out||!initialized(n,n->boot->context,&n->boot->tree)||!marvel_product_global_services_identity_begin(g))return false;bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;return marvel_product_global_services_identity_end(g)&&ok;}
bool marvel_product_native_main_state_prepare(MarvelProductNativeMainState*n,const MarvelProductNativeMainSourceOps*o,MarvelProductNativeOverlayBoot*b,MarvelProductMainBootOwner*m){
 if(!n||n->prepared||!o||!b||!m||!o->set_multidash_creation_disabled||!o->load_actual_arrow||!o->owns_actual_arrow||!o->read_actual_options||!o->read_actual_version||!b->prepared||b->registered_main.main_owner!=m)return false;
 n->source=o;n->overlays=b;n->boot=m;n->ops=(MarvelProductMainMenuInitOps){n,owns,initialized,disable,arrow,arrow_owns,option,language,style,button,reset,saved,version,text,fade,press,id_source};n->prepared=true;return true;
}

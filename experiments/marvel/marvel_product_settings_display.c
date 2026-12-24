#include "marvel_product_settings_display.h"
#include <math.h>
bool marvel_product_settings_display_prepare(MarvelProductSettingsDisplay*d,MarvelStage01ProductGlobalData*g,const MarvelProductSettingsDisplayOps*o){
 if(!d||d->prepared||d->failed||!g||!g->prepared||g->failed||!g->settings_ready||!g->settings_identity||!o||
 !o->read_actual_startup_params||!o->owns_actual_startup_params||!g->ops||!g->ops->owns_fresh_settings(g->ops->ctx,g->settings_identity,g->generation))return false;
 bool forced=false;int mode=0;float scale=0;
 if(!o->read_actual_startup_params(o->ctx,&forced,&mode,&scale)||!o->owns_actual_startup_params(o->ctx,forced,mode,scale)||
 (forced&&(mode<0||mode>2))||!isfinite(scale)||scale<0)return false;
 /* Constants..cctor FULLSCREEN=true. SettingsSaveGame..cctor uses
  * StartDisplayMode=1, Renderer.DefaultScale=ForcedScale !=0 ? it :5.
  * Paris ctor applies actual ForceStartDisplayMode (if parsed), then
  * passes actual ForcedScale or saved source StartRendererScale.
  * Source fresh DisplayFilterType CLR 0, StaticVSync true. */
 *d=(MarvelProductSettingsDisplay){.ops=o,.globals=g,.settings=g->settings_identity,.generation=g->generation,
 .start_renderer_scale=scale==0.f?5.f:scale,.forced_scale=scale,.mode=forced?mode:1,.forced_mode=forced,.filter=0,.vsync=true,.prepared=true};
 return marvel_product_settings_display_owns(d);
}
bool marvel_product_settings_display_owns(const MarvelProductSettingsDisplay*d){
 if(!d||!d->prepared||d->failed||!d->globals||d->globals->failed||!d->globals->settings_ready||d->settings!=d->globals->settings_identity||
 d->generation!=d->globals->generation||!d->ops||!d->globals->ops->owns_fresh_settings(d->globals->ops->ctx,d->settings,d->generation))return false;
 bool forced=false;int mode=0;float scale=0;
 return d->ops->read_actual_startup_params(d->ops->ctx,&forced,&mode,&scale)&&d->ops->owns_actual_startup_params(d->ops->ctx,forced,mode,scale)&&
 forced==d->forced_mode&&(!forced||mode==d->mode)&&scale==d->forced_scale&&d->mode==(forced?mode:1)&&d->filter==0&&d->vsync&&
 d->start_renderer_scale==(scale==0.f?5.f:scale);
}
bool marvel_product_settings_display_mode(void*u,int*out){MarvelProductSettingsDisplay*d=u;if(!out||!marvel_product_settings_display_owns(d))return false;*out=d->mode;return true;}
bool marvel_product_settings_display_filter(void*u,int*out){MarvelProductSettingsDisplay*d=u;if(!out||!marvel_product_settings_display_owns(d))return false;*out=d->filter;return true;}
bool marvel_product_settings_display_controls(void*u,int*mode,int*filter,float*scale,bool*vsync){MarvelProductSettingsDisplay*d=u;
 if(!mode||!filter||!scale||!vsync||!marvel_product_settings_display_owns(d))return false;
 *mode=d->mode;*filter=d->filter;*scale=d->start_renderer_scale;*vsync=d->vsync;return true;}

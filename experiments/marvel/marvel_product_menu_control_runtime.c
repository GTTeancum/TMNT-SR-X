#include "marvel_product_menu_control_runtime.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static bool type(const MarvelNativeMenuControl*n,const char*t){return n&&n->source&&marvel_cooked_string_equals(n->source->base.reader_name,t);}
static bool fail(MarvelProductMenuControlRuntime*r){if(r)r->failed=true;return false;}
static const MarvelFrontendField*field(const MarvelNativeMenuControl*n,const char*k,MarvelFrontendFieldKind kind){
 const MarvelFrontendField*f=marvel_cooked_frontend_field(n->typed,n->ordinal,k);return f&&f->kind==kind?f:NULL;
}
static uint32_t rgba(const MarvelFrontendField*f){return (uint32_t)f->value.color.rgba[0]|(uint32_t)f->value.color.rgba[1]<<8|(uint32_t)f->value.color.rgba[2]<<16|(uint32_t)f->value.color.rgba[3]<<24;}
static MarvelProductMenuControlRuntimeRow*row(MarvelProductMenuControlRuntime*r,const MarvelNativeMenuControl*n){
 return r&&r->prepared&&!r->failed&&r->tree&&n&&n->live&&n->ordinal<r->capacity&&n->ordinal<r->tree->count&&n==r->tree->node+n->ordinal?r->row+n->ordinal:NULL;
}
bool marvel_product_menu_controls_prepare(MarvelProductMenuControlRuntime*r,MarvelProductGlobalServices*g,MarvelProductMenuPresenterOwner*p,MarvelProductMenuTextureContent*textures,MarvelProductMenuDefaultController*d,const MarvelProductMenuDialogOps*dlg,const MarvelProductMenuSelectionOps*sel,MarvelNativeMenuTree*t,size_t capacity){
 if(!r||r->prepared||!g||!p||!textures||!d||!dlg||!sel||!t||t->live||!capacity||capacity>MARVEL_NATIVE_MENU_NODES)return false;
 MarvelProductMenuControlRuntimeRow*q=calloc(capacity,sizeof*q);if(!q)return false;
 *r=(MarvelProductMenuControlRuntime){.globals=g,.presenter=p,.textures=textures,.default_controller=d,.dialog_ops=dlg,.selection_ops=sel,.tree=t,.row=q,.capacity=capacity,.prepared=true};return true;
}
static bool basic(const MarvelNativeMenuControl*n){
 return type(n,T(GroupControl))||type(n,T(AnimatedObjectControl))||type(n,T(ColoredBoxControl))||type(n,T(MenuTextControl))||type(n,T(FloatTextControl))||type(n,T(ButtonControl))||type(n,T(TextEditControl));
}
bool marvel_product_menu_controls_construct(void*u,MarvelNativeMenuTree*t,const MarvelNativeMenuControl*n){
 MarvelProductMenuControlRuntime*r=u;MarvelProductMenuControlRuntimeRow*q=row(r,n);
 if(!q||t!=r->tree||!t->constructing_source||t->live||t->source_constructed!=n->ordinal||q->constructed)return fail(r);
 q->node=n;q->tint=0xffffffff;q->max_lines=INT32_MAX;q->button_cache_empty=true;
 if(type(n,T(DialogControl))){
  q->dialog=calloc(1,sizeof*q->dialog);if(!q->dialog||!marvel_product_menu_dialog_construct(q->dialog,r->dialog_ops,r->default_controller,r->globals,t,n))return fail(r);
 }else if(type(n,T(GameSelectionMenuControl))){
  q->selection=calloc(1,sizeof*q->selection);if(!q->selection||!marvel_product_menu_selection_construct(q->selection,r->selection_ops,r->globals,t,n))return fail(r);
 }else if(type(n,T(NinePatchControl))){
  /* Original TexturePath setter during original cooked LoadContent,
   * source Serializing false, loads actual raw exact source texture. */
  const MarvelFrontendField *tex=field(n,"TexturePath",MARVEL_FRONTEND_STRING),*size=field(n,"Size",MARVEL_FRONTEND_I32),*left=field(n,"MarginLeft",MARVEL_FRONTEND_U32),*right=field(n,"MarginRight",MARVEL_FRONTEND_U32),*top=field(n,"MarginTop",MARVEL_FRONTEND_U32),*bottom=field(n,"MarginBottom",MARVEL_FRONTEND_U32),*stretch=field(n,"StretchMiddle",MARVEL_FRONTEND_FLAG);
  if(!tex||!tex->value.text.size||!size||size->count!=4||!left||!right||!top||!bottom||!stretch||!marvel_product_menu_texture_load(r->textures,tex->value.text,&q->nine)||!q->nine)return fail(r);
  q->nine_source=(MarvelNinePatchSource){.left=left->value.u,.right=right->value.u,.top=top->value.u,.bottom=bottom->value.u,.stretch_middle=stretch->value.flag};
  memcpy(q->nine_source.size,size->value.i,sizeof q->nine_source.size);
 }else if(!basic(n))return fail(r); /* unsupported source virtual class */
 q->constructed=true;return true;
}
bool marvel_product_menu_controls_init_base(void*u,const MarvelNativeMenuControl*n){
 MarvelProductMenuControlRuntime*r=u;MarvelProductMenuControlRuntimeRow*q=row(r,n);
 if(!q||!q->constructed||q->initialized||!r->tree->live||r->tree->source_initialized)return fail(r);
 /* Original MenuObject nonpooled GameObject2d.Init/ParisObject.Init:
  * actual source initialized/focus, original nonpool AddMessageLinks
  * has no ID18 link. Source tree holds the actual typed position. */
 q->initialized=q->has_focus=true;q->active=n->source->base.starts_active;return true;
}
bool marvel_product_menu_controls_owns_base(void*u,const MarvelNativeMenuControl*n){MarvelProductMenuControlRuntimeRow*q=row(u,n);return q&&q->node==n&&q->constructed&&q->initialized;}
bool marvel_product_menu_controls_init_subtype(void*u,const MarvelNativeMenuControl*n){
 MarvelProductMenuControlRuntime*r=u;MarvelProductMenuControlRuntimeRow*q=row(r,n);
 if(!q||!q->initialized||q->derived||!r->tree->live||r->tree->source_initialized)return fail(r);
 if(q->dialog&&!marvel_product_menu_dialog_init(q->dialog,r->dialog_ops,r->default_controller,n))return fail(r);
 if(q->selection&&!marvel_product_menu_selection_init(q->selection))return fail(r);
 q->derived=true;return true;
}
bool marvel_product_menu_controls_owns_subtype(void*u,const MarvelNativeMenuControl*n){
 MarvelProductMenuControlRuntimeRow*q=row(u,n);
 return q&&q->derived&&(!q->dialog||q->dialog->initialized)&&(!q->selection||marvel_product_menu_selection_owns(q->selection,false))&&(!q->nine||q->nine->live);
}
bool marvel_product_menu_controls_reset(void*u,const MarvelNativeMenuControl*n){
 MarvelProductMenuControlRuntime*r=u;MarvelProductMenuControlRuntimeRow*q=row(r,n);
 if(!q||!q->derived||!r->tree->source_initialized)return fail(r);
 q->has_focus=true;q->active=n->source->base.starts_active;
 if(q->dialog&&!marvel_product_menu_dialog_reset(q->dialog))return fail(r);
 if(q->selection&&!marvel_product_menu_selection_reset(q->selection))return fail(r);
 if(type(n,T(MenuTextControl)))q->max_lines=INT32_MAX;
 if(type(n,T(ColoredBoxControl)))q->box_overridden=false;
 if(type(n,T(NinePatchControl)))q->tint=0xffffffff;
 if(type(n,T(FloatTextControl))){
  const MarvelFrontendField*fmt=field(n,"FormatString",MARVEL_FRONTEND_STRING),*loc=field(n,"FormatLocID",MARVEL_FRONTEND_STRING);
  if(!fmt||!loc||fmt->value.text.size||loc->value.text.size)return fail(r); /* actual boot VersionNumber source default {0} */
 }
 if(type(n,T(TextEditControl))){
  const MarvelFrontendField*min=field(n,"MinCharacters",MARVEL_FRONTEND_I32);
  if(!min||min->value.i[0]<0||min->value.i[0]>=(int)sizeof q->text)return fail(r);
  /* Original TextEdit.Reset uses actual static source array[0]='A'. */
  memset(q->text,'A',(size_t)min->value.i[0]);q->text[min->value.i[0]]=0;q->raw_text=true;
 }
 ++q->resets;return true;
}
bool marvel_product_menu_controls_tick(void*u,const MarvelNativeMenuControl*n,float dt){
 MarvelProductMenuControlRuntime*r=u;MarvelProductMenuControlRuntimeRow*q=row(r,n);if(!q||!q->derived||!q->resets||!isfinite(dt)||dt<0)return fail(r);
 if(q->selection)return marvel_product_menu_selection_tick(q->selection,dt);
 if(q->dialog){
  const MarvelFrontendField*i=field(n,"IsInteractive",MARVEL_FRONTEND_FLAG),*a=field(n,"AutoAdvanceTimer",MARVEL_FRONTEND_F32);
  if(!i||!a||a->value.f[0]!=0)return fail(r);
  /* Actual original DialogControl Tick interactive source getter occurs
   * even when no actor joins. Original fully displayed block remains
   * waiting; unsupported typed character progression fails closed. */
  if(i->value.flag&&(!marvel_product_global_services_player_singleton(r->globals)||r->globals->data->players.count))return fail(r);
  return q->dialog->done||q->dialog->wait_for_next||!q->dialog->played;
 }
 /* Verified original concrete class inventory: these source subclasses
  * inherit MenuObject.Tick, already performed by native presenter. */
 return true;
}
bool marvel_product_menu_controls_ninepatch(void*u,const MarvelNativeMenuControl*n,float x,float y,float depth){
 MarvelProductMenuControlRuntime*r=u;MarvelProductMenuControlRuntimeRow*q=row(r,n);
 if(!q||!q->derived||!q->nine||!q->nine->live)return false;
 MarvelNinePatchSource source=q->nine_source;source.x=x;source.y=y;
 return marvel_native_ninepatch_draw(&r->textures->textures,&r->textures->raw.content,q->nine,&source,depth,q->tint);
}
bool marvel_product_menu_controls_box(void*u,const MarvelNativeMenuControl*n,uint32_t*fill,uint32_t*outline){
 MarvelProductMenuControlRuntimeRow*q=row(u,n);if(!q||!fill||!outline||!q->derived||!type(n,T(ColoredBoxControl)))return false;
 const MarvelFrontendField*a=field(n,"Color",MARVEL_FRONTEND_RGBA),*b=field(n,"OutlineColor",MARVEL_FRONTEND_RGBA);
 if(!a||!b)return false;*fill=q->box_overridden?q->box_override:rgba(a);*outline=rgba(b);return true;
}
bool marvel_product_menu_controls_text_state(void*u,const MarvelNativeMenuControl*n,MarvelNativeFrontendTextState*out){
 MarvelProductMenuControlRuntimeRow*q=row(u,n);if(!q||!q->derived||!out)return false;
 *out=(MarvelNativeFrontendTextState){0};if(q->dialog&&!marvel_product_menu_dialog_read_state(q->dialog,out))return false;
 if(q->raw_text){out->has_text=true;out->raw_text=(MarvelCookedBytes){(const uint8_t*)q->text,strlen(q->text)};}
 if(q->color_override){out->has_color=true;out->color=q->text_color;}if(q->outline_override){out->has_outline=true;out->outline=q->text_outline;}
 return true;
}
bool marvel_product_menu_controls_language(MarvelProductMenuControlRuntime*r,const MarvelNativeMenuControl*n,bool dialog){
 MarvelProductMenuControlRuntimeRow*q=row(r,n);if(!q||!q->derived)return false;
 if(dialog)return q->dialog&&marvel_product_menu_dialog_reset(q->dialog);
 if(!type(n,T(ButtonControl)))return false;q->button_cache_empty=true;return true;
}
bool marvel_product_menu_controls_set_text(MarvelProductMenuControlRuntime*r,const MarvelNativeMenuControl*n,const char*s){
 MarvelProductMenuControlRuntimeRow*q=row(r,n);if(!q||!q->derived||!s||strlen(s)>=sizeof q->text||q->dialog)return false;
 strcpy(q->text,s);q->raw_text=true;return true;
}
bool marvel_product_menu_controls_set_box(MarvelProductMenuControlRuntime*r,const MarvelNativeMenuControl*n,uint32_t color){
 MarvelProductMenuControlRuntimeRow*q=row(r,n);if(!q||!q->derived||!type(n,T(ColoredBoxControl)))return false;
 q->box_overridden=true;q->box_override=color;return true;
}
bool marvel_product_menu_controls_set_colors(MarvelProductMenuControlRuntime*r,const MarvelNativeMenuControl*n,uint32_t color,uint32_t outline){
 MarvelProductMenuControlRuntimeRow*q=row(r,n);if(!q||!q->derived||!type(n,T(MenuTextControl)))return false;
 q->color_override=q->outline_override=true;q->text_color=color;q->text_outline=outline;return true;
}

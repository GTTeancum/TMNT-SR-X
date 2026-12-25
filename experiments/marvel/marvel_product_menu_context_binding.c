#include "marvel_product_menu_context_binding.h"
#include <string.h>
static bool live(const MarvelProductMenuContextBinding*b,const MarvelProductMenuContext*m){return b&&b->prepared&&!b->failed&&m==b->menu&&b->globals==m->globals&&b->source->owns_actual_context(b->source->ctx,m);}
static bool own(void*u,const MarvelProductMenuContext*m){return live(u,m);}
static bool ctor(void*u,const MarvelProductMenuContext*m){MarvelProductMenuContextBinding*b=u;return live(b,m)&&m->constructor_live&&b->source->owns_ctor(b->source->ctx,m);}
static bool init(void*u,const MarvelProductMenuContext*m){MarvelProductMenuContextBinding*b=u;return live(b,m)&&b->source->owns_init(b->source->ctx,m);}
static bool scene(void*u,bool*out){MarvelProductMenuContextBinding*b=u;return b&&b->prepared&&b->source->read_noneditor_no_scene(b->source->ctx,out);}
static bool shared(void*u,uint64_t context,uint64_t*out){MarvelProductMenuContextBinding*b=u;return live(b,b->menu)&&b->menu->context==context&&marvel_product_boot_render_registration_menu_shared(b->render,context,out);}
static bool shared_owns(void*u,uint64_t id){MarvelProductMenuContextBinding*b=u;return b&&b->prepared&&marvel_product_boot_render_registration_owns_menu_shared(b->render,id);}
static bool base_init(void*u,const MarvelProductMenuContext*m){MarvelProductMenuContextBinding*b=u;return live(b,m)&&b->source->base_init(b->source->ctx,m);}
static bool base_reset(void*u,const MarvelProductMenuContext*m){MarvelProductMenuContextBinding*b=u;return live(b,m)&&b->source->base_reset(b->source->ctx,m);}
static bool button(void*u,uint64_t*out){MarvelProductMenuContextBinding*b=u;return b&&b->prepared&&b->source->read_actual_button_controller(b->source->ctx,out);}
static bool active_player(void*u,const MarvelSourcePlayer*p){(void)u;(void)p;return false;} /* actual selected player is outside this source no-join owner */
static bool layout(void*u,MarvelProductMenuContext*m){MarvelProductMenuContextBinding*b=u;if(!live(b,m))return false;
 /* Original RefreshLayout with grounded controller and zero active buttons
  * loops no visible text/button runs, resets actual screen origin/start. */
 if(!m->button.active){m->button.start[0]=m->button.origin[0];m->button.start[1]=m->button.origin[1];m->button.size[0]=m->button.size[1]=0;m->button.layout_dirty=false;return true;}
 return b->source->layout_actual_active_buttons(b->source->ctx,m);
}
static bool state(void*u,MarvelProductMenuContext*m,unsigned i,const char*name,uint64_t*out){
 MarvelProductMenuContextBinding*b=u;if(!live(b,m)||!out||!name||i>=13||b->delegates[i]||!b->source->owns_actual_state_delegate(b->source->ctx,m,i,name)||!marvel_product_global_services_identity_begin(b->globals))return false;
 bool ok=*b->globals->serial!=UINT64_MAX;if(ok){b->delegates[i]=++*b->globals->serial;b->delegate_name[i]=name;*out=b->delegates[i];}
 return marvel_product_global_services_identity_end(b->globals)&&ok;
}
static bool state_owns(void*u,const MarvelProductMenuContext*m,unsigned i,const char*name,uint64_t id){
 MarvelProductMenuContextBinding*b=u;return live(b,m)&&i<13&&id&&b->delegates[i]==id&&b->delegate_name[i]&&name&&!strcmp(name,b->delegate_name[i])&&b->source->owns_actual_state_delegate(b->source->ctx,m,i,name);
}
static bool reset(void*u,MarvelProductMenuContext*m,MarvelNativeMenuControl*n){
 MarvelProductMenuContextBinding*b=u;return live(b,m)&&m->tree==b->presenter->tree&&marvel_product_menu_presenter_reset_control(b->presenter,n);
}
static bool focus(void*u,MarvelProductMenuContext*m){MarvelProductMenuContextBinding*b=u;return live(b,m)&&marvel_source_input_registry_menu_set_reset(&b->globals->data->input);}
static bool notice(void*u,const MarvelProductMenuContext*m){MarvelProductMenuContextBinding*b=u;return live(b,m)&&b->source->owns_actual_language_notice(b->source->ctx,m);}
static bool language(void*u,MarvelProductMenuContext*m,const MarvelNativeMenuControl*n,bool dialog){MarvelProductMenuContextBinding*b=u;return live(b,m)&&marvel_product_menu_controls_language(b->controls,n,dialog);}
static bool tick_state(void*u,MarvelProductMenuContext*m,float dt){MarvelProductMenuContextBinding*b=u;return live(b,m)&&m->state<m->state_count&&state_owns(b,m,m->state,b->delegate_name[m->state],m->states[m->state])&&b->source->tick_actual_state(b->source->ctx,m,dt);}
static bool tick_menu(void*u,MarvelProductMenuContext*m,float dt){MarvelProductMenuContextBinding*b=u;return live(b,m)&&m->tree==b->presenter->tree&&marvel_product_menu_presenter_tick(b->presenter,dt);}
bool marvel_product_menu_context_binding_prepare(MarvelProductMenuContextBinding*b,const MarvelProductMenuContextBindingOps*o,MarvelProductMenuContext*m,MarvelProductGlobalServices*g,MarvelProductBootRenderRegistration*r,MarvelProductMenuPresenterOwner*p,MarvelProductMenuControlRuntime*c){
 if(!b||b->prepared||!o||!m||!g||!r||!p||!c||!o->owns_actual_context||!o->owns_ctor||!o->owns_init||!o->read_noneditor_no_scene||!o->base_init||!o->base_reset||!o->read_actual_button_controller||!o->layout_actual_active_buttons||!o->owns_actual_state_delegate||!o->tick_actual_state||!o->owns_actual_language_notice)return false;
 *b=(MarvelProductMenuContextBinding){.source=o,.menu=m,.globals=g,.render=r,.presenter=p,.controls=c,.prepared=true};
 b->ops=(MarvelProductMenuContextOps){.ctx=b,.owns_actual_context=own,.owns_actual_constructor=ctor,.owns_actual_init=init,.read_actual_noneditor_no_scene=scene,.shared_menu_native=shared,.owns_shared_menu_native=shared_owns,.context_base_init=base_init,.context_base_reset=base_reset,.read_button_renderer_controller=button,.source_set_player_active_menu=active_player,.source_button_layout=layout,.source_register_state=state,.source_owns_state=state_owns,.reset_control_subtype=reset,.source_regain_focus_reset_menu_actions=focus,.owns_actual_language_notice=notice,.source_language_control=language,.source_tick_actual_state=tick_state,.source_tick_actual_menu=tick_menu};
 return true;
}
bool marvel_product_menu_context_binding_finish(MarvelProductMenuContextBinding*b){
 return live(b,b->menu)&&b->menu->initialized&&b->menu->tree==b->presenter->tree&&b->controls->tree==b->menu->tree&&marvel_product_menu_presenter_finish(b->presenter);
}

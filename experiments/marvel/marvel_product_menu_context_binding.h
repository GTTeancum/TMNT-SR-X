#ifndef MARVEL_PRODUCT_MENU_CONTEXT_BINDING_H
#define MARVEL_PRODUCT_MENU_CONTEXT_BINDING_H
#include "marvel_product_menu_control_runtime.h"
#include "marvel_product_boot_render_registration.h"
/* Same actual source MenuContext and original native source presenter.
 * Root keeps real native context registry and source derived FSM owners. */
typedef struct MarvelProductMenuContextBindingOps{
 void *ctx;
 bool (*owns_actual_context)(void*,const MarvelProductMenuContext*);
 bool (*owns_ctor)(void*,const MarvelProductMenuContext*);
 bool (*owns_init)(void*,const MarvelProductMenuContext*);
 bool (*read_noneditor_no_scene)(void*,bool*);
 bool (*base_init)(void*,const MarvelProductMenuContext*);
 bool (*base_reset)(void*,const MarvelProductMenuContext*);
 bool (*read_actual_button_controller)(void*,uint64_t*);
 bool (*layout_actual_active_buttons)(void*,MarvelProductMenuContext*);
 bool (*owns_actual_state_delegate)(void*,const MarvelProductMenuContext*,unsigned,const char*);
 bool (*tick_actual_state)(void*,MarvelProductMenuContext*,float);
 bool (*owns_actual_language_notice)(void*,const MarvelProductMenuContext*);
} MarvelProductMenuContextBindingOps;
typedef struct MarvelProductMenuContextBinding{
 const MarvelProductMenuContextBindingOps *source;
 MarvelProductMenuContext *menu;
 MarvelProductGlobalServices *globals;
 MarvelProductBootRenderRegistration *render;
 MarvelProductMenuPresenterOwner *presenter;
 MarvelProductMenuControlRuntime *controls;
 MarvelProductMenuContextOps ops;
 uint64_t delegates[13];
 const char *delegate_name[13];
 bool prepared,failed;
} MarvelProductMenuContextBinding;
bool marvel_product_menu_context_binding_prepare(MarvelProductMenuContextBinding*,const MarvelProductMenuContextBindingOps*,MarvelProductMenuContext*,MarvelProductGlobalServices*,MarvelProductBootRenderRegistration*,MarvelProductMenuPresenterOwner*,MarvelProductMenuControlRuntime*);
bool marvel_product_menu_context_binding_finish(MarvelProductMenuContextBinding*);
#endif

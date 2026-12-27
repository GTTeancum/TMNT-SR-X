#include "marvel_product_menu_context.h"
#include <math.h>
#include <string.h>
#include <limits.h>
static const char*const main_states[]={"StateFadeToSection","StateTitleScreen","StateWaitForSaveToValidateEULA","StateMainMenu","StateStorySelect","StateExtras","StateOptions","StateButtonConfig","StateWaitForPopup","StateSlideRightPanel"};
static const char*const dash_states[]={"StateHidden","StateShow","StateMain","StateSelectMode","StateOnline","StateJoinGame","StateJoining","StateCreating","StateInvite","StateLobbyCodeInput","StateInviteNotificationList","StateHide","StateGameShareMode"};
static const char*const dlc_states[]={"StateIdle","StateMissingDLC","StateInstalling"};
static bool fail(MarvelProductMenuContext*m){if(m)m->failed=true;return false;}
static bool live(const MarvelProductMenuContext*m){return m&&m->prepared&&!m->failed&&m->globals&&m->globals->constructed&&!m->globals->failed&&m->context&&m->ops&&m->ops->owns_actual_context(m->ops->ctx,m);}
static const char*const*state_names(MarvelProductMenuContextKind k,unsigned*out){
 switch(k){case MARVEL_PRODUCT_MENU_MAIN:*out=10;return main_states;case MARVEL_PRODUCT_MENU_MULTIDASH:*out=13;return dash_states;
 case MARVEL_PRODUCT_MENU_DLC:*out=3;return dlc_states;case MARVEL_PRODUCT_MENU_POPUP:*out=0;return NULL;default:*out=0;return NULL;}
}
static bool exact_tree(MarvelProductMenuContextKind k,const MarvelNativeMenuTree*t){
 if(!t||!t->live||t->failed||!t->typed||k>MARVEL_PRODUCT_MENU_MAIN)return false;
 const char*key=k==MARVEL_PRODUCT_MENU_MAIN?"Menu\\Project\\MainMenu":k==MARVEL_PRODUCT_MENU_MULTIDASH?"Menu\\Project\\MultiplayerDash":
 k==MARVEL_PRODUCT_MENU_POPUP?"Menu\\Project\\Popup":"Menu\\Project\\DLC";
 const size_t count[]={0,1,41,38};
 return marvel_cooked_string_equals(t->typed->key,key)&&(!count[k]||count[k]==t->count);
}
static bool layout(MarvelProductMenuContext*m){
 uint64_t actual=0;if(!live(m)||!m->ops->read_button_renderer_controller(m->ops->ctx,&actual))return false;
 m->button.start[0]=m->button.origin[0];m->button.start[1]=m->button.origin[1];
 if(!actual){m->button.layout_dirty=true;return true;} /* actual source early return before fonts/Loc */
 return m->ops->source_button_layout(m->ops->ctx,m)&&!m->button.layout_dirty;
}
bool marvel_product_menu_context_construct(MarvelProductMenuContext*m,const MarvelProductMenuContextOps*o,MarvelProductGlobalServices*g,MarvelProductMenuContextKind k,uint64_t id,MarvelNativeMenuTree*t,const MarvelNativeMenuArtOps*a){
 if(!m||m->prepared||m->failed||!o||!g||!g->constructed||!g->data||!id||k>MARVEL_PRODUCT_MENU_MAIN||
 (k==MARVEL_PRODUCT_MENU_DLC?(t||a):(!t||!a||!exact_tree(k,t)||t->source_initialized))||
 !o->owns_actual_context||!o->owns_actual_constructor||!o->owns_actual_init||!o->read_actual_noneditor_no_scene||
 !o->shared_menu_native||!o->owns_shared_menu_native||!o->context_base_init||!o->context_base_reset||!o->read_button_renderer_controller||
 !o->source_set_player_active_menu||!o->source_button_layout||!o->source_register_state||!o->source_owns_state||
 !o->reset_control_subtype||!o->source_regain_focus_reset_menu_actions)return false;
 *m=(MarvelProductMenuContext){.ops=o,.globals=g,.kind=k,.context=id,.tree=t,.art=a,.prepared=true,.constructor_live=true,.state=255};
 float w=g->data->engine.logical_resolution[0],h=g->data->engine.logical_resolution[1];
 if(!isfinite(w)||!isfinite(h)||w<=9||h<=9||!live(m)||!o->owns_actual_constructor(o->ctx,m)||
 !o->shared_menu_native(o->ctx,id,&m->shared_receipt)||!m->shared_receipt||!o->owns_shared_menu_native(o->ctx,m->shared_receipt))return fail(m);
 m->button.origin[0]=w-9.f;m->button.origin[1]=h-9.f;m->button.active=k==MARVEL_PRODUCT_MENU_MULTIDASH?33:0;
 m->constructor_live=false;return true;
}
bool marvel_product_menu_context_init_prefix(MarvelProductMenuContext*m){
 bool allowed=false;
 if(!live(m)||m->prefix||m->initialized||!m->ops->owns_actual_init(m->ops->ctx,m)||!m->ops->read_actual_noneditor_no_scene(m->ops->ctx,&allowed)||!allowed||
 !m->ops->context_base_init(m->ops->ctx,m))return fail(m);
 /* Original MenuHelper.GetButtonDisplayStyle PommeTilt, white/black,
  * transparent gradient, shadow black, offset (0,1), uppercase. */
 m->button.font="PommeTilt";m->button.text=0xffffffffU;m->button.outline=0xff000000U;m->button.gradient=0;
 m->button.shadow=0xff000000U;m->button.shadow_offset[1]=1;m->button.text_case=2;
 /* Exact source ResetController: first getter tests Count, conditional
  * second getter reads first controller, final getter visits all players. */
 if(!marvel_product_menu_context_reset_controller_actual(m))return fail(m);
 m->prefix=true;return true;
}
static bool controls_initialized(MarvelProductMenuContext*m){
 if(!exact_tree(m->kind,m->tree)||!m->tree->source_initialized)return false;
 for(size_t i=0;i<m->tree->count;++i){MarvelNativeMenuControl*n=m->tree->node+i;if(!n->live||!m->art->owns_control(m->art->ctx,n))return false;
 m->controls[i]=(MarvelProductMenuControlState){.control=n,.visible=n->visible,.active=n->source->base.starts_active,.initialized=true};}
 return true;
}
bool marvel_product_menu_context_init_finish(MarvelProductMenuContext*m){
 if(!live(m)||!m->prefix||m->initialized||!m->ops->owns_actual_init(m->ops->ctx,m))return fail(m);
 if(m->tree&&!m->tree->source_initialized&&!marvel_native_menu_tree_source_init(m->tree,m->art))return fail(m);
 if(m->tree&&!controls_initialized(m))return fail(m);
 m->button.loc[0]="mnuConfirm";m->button.loc[5]="mnuBack";m->button.loc[3]="mnuHelp";
 if(!layout(m))return fail(m);
 /* Source UpdateActiveShader simply gets Renderer.Singleton, pops result. */
 unsigned count=0;const char*const*names=state_names(m->kind,&count);
 for(unsigned i=0;i<count;++i){if(!m->ops->source_register_state(m->ops->ctx,m,i,names[i],m->states+i)||!m->states[i]||
 !m->ops->source_owns_state(m->ops->ctx,m,i,names[i],m->states[i]))return fail(m);++m->state_count;}
 m->initialized=true;return true;
}
bool marvel_product_menu_context_attach_dlc_menu(MarvelProductMenuContext*m,MarvelNativeMenuTree*t,const MarvelNativeMenuArtOps*a){
 if(!live(m)||m->kind!=MARVEL_PRODUCT_MENU_DLC||!m->initialized||m->tree||!a||!exact_tree(m->kind,t)||t->source_initialized)return fail(m);
 m->tree=t;m->art=a;return (marvel_native_menu_tree_source_init(t,a)&&controls_initialized(m))||fail(m);
}
static bool reset_node(MarvelProductMenuContext*m,size_t i){
 MarvelNativeMenuControl*n=m->tree->node+i;MarvelProductMenuControlState*s=m->controls+i;
 if(!s->initialized||s->control!=n||!m->art->owns_control(m->art->ctx,n))return false;
 /* Source MenuObject.Reset does not set _visible. Source active and initial
  * position, hasFocus, renderer overrides reset before children. */
 s->active=n->source->base.starts_active;s->has_focus=true;s->render_offset[0]=s->render_offset[1]=0;s->disable_flash=s->forced_color=false;
 n->x=n->source->base.x;n->y=n->source->base.y;n->z=n->source->base.z;
 for(size_t j=i+1;j<m->tree->count;++j)if(m->tree->node[j].parent==n->id&&!reset_node(m,j))return false;
 if(!m->ops->reset_control_subtype(m->ops->ctx,m,n))return false;++s->resets;return true;
}
bool marvel_product_menu_context_reset_controls(MarvelProductMenuContext*m){
 if(!live(m)||!m->initialized||!m->tree)return fail(m);
 for(size_t i=0;i<m->tree->count;++i)if(!m->tree->node[i].parent&&!reset_node(m,i))return fail(m);
 return true;
}
bool marvel_product_menu_context_reset(MarvelProductMenuContext*m){
 bool allowed=false;if(!live(m)||!m->initialized||!m->tree||!m->ops->read_actual_noneditor_no_scene(m->ops->ctx,&allowed)||!allowed||
 !m->ops->context_base_reset(m->ops->ctx,m)||!layout(m))return fail(m);
 if(!marvel_product_menu_context_reset_controls(m))return fail(m);
 m->disable_input=false;++m->reset_visits;return true;
}
bool marvel_product_menu_context_tick_no_controller(MarvelProductMenuContext*m,float dt){
 if(!live(m)||!m->initialized||!m->reset_visits||!m->tree||
    !isfinite(dt)||dt<0||!m->ops->source_tick_actual_menu||!m->ops->source_tick_actual_state||
    m->globals->data->engine.menu_allow_mouse)return fail(m);
 /* Original FSM.PreTick then Context.Tick literal ret, actual State.Tick.
  * State255 (not entered) has no delegate. No synthetic state/input. */
 if(m->state!=255&&!m->ops->source_tick_actual_state(m->ops->ctx,m,dt))return fail(m);
 bool keyboard=m->controller&&m->ops->source_owns_logical_keyboard_idle&&m->ops->source_owns_logical_keyboard_idle(m->ops->ctx,m->controller);
 if(m->controller&&!keyboard)return fail(m);
 if(keyboard){if(m->button.active)return fail(m);m->game_menu_controller=m->disable_input?0:m->controller;}else if(m->game_menu_controller)return fail(m);
 /* Original ButtonDisplay.Tick visits menu button order and clears
  * held timer for inactive or null controller; source MenuAllowMouse
  * false returns before mouse hit tests/layout. */
 for(unsigned i=0;i<28;i++)m->button.held_button_timer[i]=0.f;
 if(!m->ops->source_tick_actual_menu(m->ops->ctx,m,dt))return fail(m);
 /* Exact final null/disabled/HasChanged source ResetController branch;
  * logical keyboard has no native keyboard backend. */
 if(keyboard&&!m->disable_input&&!m->fsm_has_changed)return true;
 return marvel_product_menu_context_reset_controller_actual(m)||fail(m);
}
bool marvel_product_menu_context_regain_focus(MarvelProductMenuContext*m){
 if(!live(m)||!m->reset_visits||m->regained_focus||!m->ops->source_regain_focus_reset_menu_actions(m->ops->ctx,m))return fail(m);
 m->regained_focus=true;return true;
}
bool marvel_product_menu_context_owns(const MarvelProductMenuContext*m,bool reset){
 if(!live(m)||!m->initialized||!m->prefix||!m->ops->owns_shared_menu_native(m->ops->ctx,m->shared_receipt)||!m->tree||!m->tree->source_initialized||
 (reset&&!m->reset_visits))return false;
 unsigned count=0;const char*const*names=state_names(m->kind,&count);if(m->state_count!=count)return false;
 for(unsigned i=0;i<count;++i)if(!m->ops->source_owns_state(m->ops->ctx,m,i,names[i],m->states[i]))return false;
 for(size_t i=0;i<m->tree->count;++i)if(m->controls[i].control!=m->tree->node+i||!m->art->owns_control(m->art->ctx,m->tree->node+i)||
 (reset&&!m->controls[i].resets))return false;
 return true;
}
static bool language_node(MarvelProductMenuContext*m,size_t i){
 MarvelNativeMenuControl*n=m->tree->node+i;
 if(!m->art->owns_control(m->art->ctx,n)||!n->live)return false;
 /* Original GameMenu.RecursiveObjectList SelectMany roots. Actual
  * GameObject2d.RecursiveChildren = children.SelectMany(...).Concat(self),
  * therefore forward child-first DFS, not typed preorder. */
 for(size_t j=i+1;j<m->tree->count;++j)if(m->tree->node[j].parent==n->id&&!language_node(m,j))return false;
 bool button=marvel_cooked_string_equals(n->source->base.reader_name,"ParisSerializer.ButtonControlReadWriter");
 bool dialog=marvel_cooked_string_equals(n->source->base.reader_name,"ParisSerializer.DialogControlReadWriter");
 if((button||dialog)&&(!m->ops->source_language_control||!m->ops->source_language_control(m->ops->ctx,m,n,dialog)))return false;
 ++m->language_controls;return true;
}
bool marvel_product_menu_context_language_changed(MarvelProductMenuContext*m){
 if(!live(m)||!m->initialized||!m->ops->owns_actual_language_notice||!m->ops->owns_actual_language_notice(m->ops->ctx,m))return fail(m);
 /* Original MenuContext.ProcessMessage(0): GameMenu nullable -> exact
  * virtual language visits, then nullable ButtonDisplay.RefreshLayout. */
 if(m->tree){
    if(!m->tree->source_initialized)return fail(m);
    unsigned prior=m->language_controls;
    for(size_t i=0;i<m->tree->count;++i)if(!m->tree->node[i].parent&&!language_node(m,i))return fail(m);
    if(m->language_controls-prior!=m->tree->count)return fail(m);
 }
 if(!layout(m)||m->language_notices==UINT_MAX)return fail(m);++m->language_notices;return true;
}
bool marvel_product_menu_context_set_visible(MarvelProductMenuContext*m,MarvelNativeMenuControl*n,bool b){
 if(!live(m)||!m->initialized||!m->tree||!n||n->ordinal>=m->tree->count||n!=m->tree->node+n->ordinal||!m->art->owns_control(m->art->ctx,n))return false;
 n->visible=b;m->controls[n->ordinal].visible=b;return true;
}
bool marvel_product_menu_context_set_controller(MarvelProductMenuContext*m,uint64_t c){
 if(!live(m)||!m->initialized)return false;
 if(c){bool found=false;MarvelSourcePlayerManager*p=&m->globals->data->players;
 for(size_t i=0;i<p->count;++i)if(p->rows[i].live&&p->rows[i].controller==c)found=true;if(!found)return false;}
 /* Original MenuContext.set_Controller is only the backing-field write.
  * ButtonDisplay.CurrentController is a separate source setter. */
 m->controller=c;return true;
}
bool marvel_product_menu_context_set_button_controller(MarvelProductMenuContext*m,uint64_t c){
 if(!live(m))return false;
 /* Source ButtonDisplay.set_CurrentController marks LayoutDirty only
  * when the actual Controller reference changes. */
 if(m->button.controller!=c){m->button.layout_dirty=true;m->button.controller=c;}return true;
}
bool marvel_product_menu_context_refresh_button_layout(MarvelProductMenuContext*m){return layout(m);}
bool marvel_product_menu_context_render_empty_buttons(MarvelProductMenuContext*m){
 if(!live(m)||!m->initialized||m->button.active)return false;
 /* Actual original ButtonDisplay.Render checks _layoutDirty before any
  * active-flag loop. Zero active flags produce no button/text draw. */
 return !m->button.layout_dirty||layout(m);
}
bool marvel_product_menu_context_reset_controller_actual(MarvelProductMenuContext*m){
 if(!live(m)||m->reset_controller_live||m->reset_controller_phase||m->reset_controller_player)return false;
 m->reset_controller_live=true;m->reset_controller_getters=0;MarvelStage01ProductGlobalData*d=m->globals->data;
 m->reset_controller_phase=MARVEL_MENU_RESET_GET_COUNT;
 bool ok=marvel_product_global_services_player_singleton(m->globals)&&d->players_constructed&&marvel_source_players_owns_constructor(&d->players,d->player_manager,false);
 m->reset_controller_phase=0;if(ok)++m->reset_controller_getters;
 if(ok&&d->players.count){
    m->reset_controller_phase=MARVEL_MENU_RESET_GET_CONTROLLER;
    ok=marvel_product_global_services_player_singleton(m->globals)&&d->players.rows[0].live&&d->players.rows[0].controller;
    m->reset_controller_phase=0;if(ok)++m->reset_controller_getters;
    if(ok){m->controller=d->players.rows[0].controller;ok=marvel_product_menu_context_set_button_controller(m,m->controller);}
 }
 if(ok){
    m->reset_controller_phase=MARVEL_MENU_RESET_GET_ENUM;
    ok=marvel_product_global_services_player_singleton(m->globals);
    m->reset_controller_phase=0;if(ok)++m->reset_controller_getters;
 }
 for(size_t i=0;ok&&i<d->players.count;++i){
    m->reset_controller_phase=MARVEL_MENU_RESET_SET_ACTIVE;m->reset_controller_player=d->players.rows+i;
    ok=d->players.rows[i].live&&m->ops->source_set_player_active_menu(m->ops->ctx,d->players.rows+i);
    m->reset_controller_player=NULL;m->reset_controller_phase=0;
 }
 m->reset_controller_live=false;return ok;
}
bool marvel_product_menu_context_set_focus(MarvelProductMenuContext*m,uint64_t c){
 if(!live(m)||!m->initialized||!m->tree||(c&&!marvel_native_menu_control(m->tree,c)))return false;
 m->focus=c;return true;
}

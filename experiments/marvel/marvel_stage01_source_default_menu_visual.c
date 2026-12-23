#include "marvel_stage01_source_default_menu_visual.h"
#include <string.h>
static bool fail(MarvelSourceDefaultMenuVisual*o){if(o)o->failed=true;return false;}
static bool absent(uint64_t*epoch)
{
 TmnxOriginalPadSample s={0};
 /* Real native scan; cannot turn API failure into absence. Source actual
  * FNA SDL GenStringArray #1542 & RemoveGamePad both String.Empty for
  * disconnected seat, and GetGamePadGUID #1536 reads that array. */
 if(!epoch||!tmnxOriginalPadRead(0,&s)||!s.scan_epoch||s.attached)return false;
 *epoch=s.scan_epoch;return true;
}
static bool live(MarvelSourceDefaultMenuVisual*o){
 uint64_t epoch=0;if(!o||!o->ready||o->failed||!o->id||!o->registry||
  !marvel_source_input_owns_menu(o->registry,&o->registry->menu)||!absent(&epoch)||epoch<o->scan_epoch)return false;
 o->scan_epoch=epoch;return true;
}
bool marvel_source_default_menu_visual_prepare(MarvelSourceDefaultMenuVisual*o,MarvelSourceInputRegistry*r,uint64_t*serial)
{
 uint64_t epoch=0;if(!o||o->ready||o->failed||!r||!serial||*serial==UINT64_MAX||
  !marvel_source_input_owns_menu(r,&r->menu)||!absent(&epoch))return fail(o);
 /* #19906 new singleton object + virtual MenuController.Reset #19937.
  * Source BaseController ctor #19893 does not set InputType: CLR type0
  * Controller1. #12061 empty FNA GUID => Windows family0. This is
  * original display fallback, physically no controller, no input query. */
 *o=(MarvelSourceDefaultMenuVisual){.registry=r,.id=++*serial,.scan_epoch=epoch,.ready=true};return true;
}
bool marvel_source_default_menu_visual_panel(MarvelSourceDefaultMenuVisual*o,const MarvelFrontendRenderScope*s)
{
 if(!live(o)||!s||!s->ready||s->failed||s->panel_index>=4||o->panel[s->panel_index]||
  !marvel_cooked_string_equals(s->tree.typed->key,"Menu\\Project\\CharacterSelectPanel")||
  s->panel_index>=s->source_max_players)return fail(o);
 o->panel[s->panel_index]=s;return true;
}
static bool owns_press(MarvelSourceDefaultMenuVisual*o,const MarvelNativeMenuControl*n)
{
 if(!live(o)||!n||!n->source||!n->visible||!n->live||!marvel_cooked_string_equals(n->source->base.name,"PressToJoinButton")||
   !marvel_cooked_string_equals(n->source->base.reader_name,"ParisSerializer.ButtonControlReadWriter"))return false;
 for(unsigned i=0;i<4;++i){const MarvelFrontendRenderScope*s=o->panel[i];
  if(s&&s->ready&&!s->failed&&n->typed==s->tree.typed&&n->ordinal<s->tree.count&&n==s->tree.node+n->ordinal&&n->menu==s->tree.id){
   size_t parent=n->source->parent;
   return parent<s->tree.count&&s->tree.node[parent].visible&&n->parent==s->tree.node[parent].id&&
     marvel_cooked_string_equals(s->tree.node[parent].source->base.name,"PressToJoin");
  }
 }
 return false;
}
bool marvel_source_default_menu_visual_action(void*ctx,const MarvelNativeMenuControl*n,int32_t action,MarvelCookedBytes*name,uint64_t*controller)
{
 MarvelSourceDefaultMenuVisual*o=ctx;
 if(!owns_press(o,n)||!name||!controller||action!=3)return false;
 const MarvelFrontendField*f=marvel_cooked_frontend_field(n->typed,n->ordinal,"Action");
 if(!f||f->kind!=MARVEL_FRONTEND_I32||f->value.i[0]!=3)return false;
 /* #1716 ReturnCurrentControlWhenControllerNotSet=false. #14560 then
  * #14565 fallback real #19906, #19939 Action3 -> MenuStart. */
 const MarvelSourceMenuAction*a=marvel_source_menu_action(&o->registry->menu,"MenuStart");if(!a)return false;
 *controller=o->id;*name=a->base.name;return true;
}
bool marvel_source_default_menu_visual_effective(void*ctx,MarvelCookedBytes name,uint64_t controller,MarvelOriginalEffectiveAction*out)
{
 MarvelSourceDefaultMenuVisual*o=ctx;if(!live(o)||!out||controller!=o->id||!marvel_cooked_string_equals(name,"MenuStart"))return false;
 const MarvelSourceMenuCatalog*m=&o->registry->menu;const MarvelSourceMenuAction*a=marvel_source_menu_action(m,"MenuStart");
 if(!a||a->base.first_input>m->input_count||a->base.input_count>m->input_count-a->base.first_input)return false;
 const MarvelSourceInputRecord*r=NULL;
 for(size_t i=0;i<o->registry->record_count;++i)if(o->registry->record[i].action==&a->base){if(r)return false;r=o->registry->record+i;}
 if(!r||r->menu_action!=a||r->override_present||r->priority_present||r->custom_count[0])return false;
 /* Original #11868 actual GetInputs; default normal family0 scope only.
  * Source MenuStart is not accept/cancel. No source remap/suppressed row
  * may be inferred, and no source live action is dispatched. */
 const MarvelCookedPlayerInputData*rows=m->inputs+a->base.first_input;
 for(size_t i=0;i<a->base.input_count;++i)if(rows[i].swap_a_and_b)return false;
 *out=(MarvelOriginalEffectiveAction){.action_id=a->base.name,.inputs=rows,.input_count=a->base.input_count,.controller=o->id,
  .source_generation=o->registry->generation,.controller_type=0,.button_family=0,.forced_button_family=10,.actual_is_controller=true,.actual_swap_accept_cancel=false};
 return true;
}
bool marvel_source_default_menu_visual_owns(void*ctx,const MarvelOriginalEffectiveAction*a)
{
 MarvelOriginalEffectiveAction v={0};return a&&marvel_source_default_menu_visual_effective(ctx,a->action_id,a->controller,&v)&&
  v.inputs==a->inputs&&v.input_count==a->input_count&&v.source_generation==a->source_generation&&
  v.controller_type==a->controller_type&&v.button_family==a->button_family&&v.forced_button_family==a->forced_button_family&&
  v.actual_is_controller==a->actual_is_controller&&v.actual_swap_accept_cancel==a->actual_swap_accept_cancel;
}
bool marvel_source_default_menu_visual_flash(void*ctx,uint64_t controller,int32_t button,float*t,bool*disabled,bool*forced)
{
 MarvelSourceDefaultMenuVisual*o=ctx;if(!live(o)||controller!=o->id||!t||!disabled||!forced||button<0)return false;
 /* Only source StatePressToJoin #1752 inherited DisableButtonFlashing
  * rendering scope. Source flashing not read in this branch. */
 *disabled=true;*forced=false;*t=0;return true;
}

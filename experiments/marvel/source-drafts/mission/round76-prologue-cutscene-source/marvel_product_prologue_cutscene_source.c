#include "marvel_product_prologue_cutscene_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <math.h>
static const char prologue_type[]="Paris.Engine.Cutscenes.CutsceneContext, ParisEngine, Version=1.0.0.0, Culture=neutral, PublicKeyToken=null";
static const char stage_type[]="Paris.Engine.Stages.Stage, ParisEngine, Version=1.0.0.0, Culture=neutral, PublicKeyToken=null";
static const char intro[]="Cutscenes\\PrologueIllustration\\Intro";
static bool fail(MarvelProductPrologueCutsceneSource*o){if(o)o->failed=true;return false;}
static bool root(const MarvelProductPrologueCutsceneSource*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->registry&&o->registry->prepared&&!o->registry->main_only&&
   o->info&&o->info->kind==MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE&&o->info->context&&o->info->ticket&&
   marvel_cooked_string_equals(o->info->path,prologue_type);
}
static bool phase(MarvelProductPrologueCutsceneSource*o,MarvelPrologueCutscenePhase p,uint64_t visit,float dt){
 if(!root(o)||o->phase||o->uninitialized||!isfinite(dt)||dt<0)return false;
 o->phase=p;
 if(!o->ops->owns_actual_phase(o->ops->ctx,o,p,visit,dt)){o->phase=0;return false;}
 return true;
}
static bool finish(MarvelProductPrologueCutsceneSource*o,bool ok){o->phase=0;return ok||fail(o);}
static bool statics(MarvelProductPrologueCutsceneSource*o,MarvelPrologueCutsceneStatics*out){
 if(!root(o)||!out||!o->phase||!o->ops->read_actual_statics(o->ops->ctx,o,out)||
    !out->actual_owner||!out->actual_list||out->count!=1||out->index>1||
    !marvel_cooked_string_equals(out->actual_list[0],intro)||
    !marvel_cooked_string_equals(out->next_context,stage_type))return false;
 if(!o->static_owner){o->static_owner=out->actual_owner;o->source_list=out->actual_list;}
 return o->static_owner==out->actual_owner&&o->source_list==out->actual_list;
}
#define OP(x) o->ops->x
#define U o->ops->ctx
bool marvel_product_prologue_cutscene_construct(MarvelProductPrologueCutsceneSource*o,const MarvelProductPostbootRegistry*r,
 const MarvelProductPostbootInfo*i,const MarvelProductPrologueCutsceneOps*p){
 if(!o||o->prepared||!p||!p->ctx||!r||!i||
    !marvel_product_postboot_registry_owns_info(r,i,2)||i->kind!=MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE||
    !marvel_cooked_string_equals(i->path,prologue_type)||
    !p->owns_actual_phase||!p->read_actual_statics||!p->ctor_player||!p->ctor_hold||!p->ctor_dialog||!p->ctor_base_menu||
    !p->base_init||!p->dialog_init||!p->player_network_synched||!p->player_path||!p->player_start_on_reset||
    !p->player_can_start_without_authority||!p->player_init||!p->hold_init||!p->base_reset||!p->dialog_reset||
    !p->player_reset||!p->player_active||!p->set_index||!p->hold_reset||!p->base_tick||!p->dialog_tick||
    !p->set_disconnect_on_start||!p->network_disconnect||!p->player_tick||!p->hold_tick||!p->read_player_done||
    !p->read_player_active||!p->read_hold_triggered||!p->send_original_message20||!p->set_allow_any_button||
    !p->read_on_switch_delegate||!p->invoke_on_switch_delegate||!p->read_actual_is_host||!p->send_actual_end_packet14||
    !p->request_actual_next_stage||!p->player_render||!p->base_render_transparent||!p->base_render_over_drapes||
    !p->read_actual_loading||!p->hold_render||!p->base_uninit||!p->player_uninit||!p->owns_next_stage_type||
    !p->clear_actual_cutscene_list_and_next)return false;
 *o=(MarvelProductPrologueCutsceneSource){.ops=p,.registry=r,.info=i,.prepared=true};
 if(!phase(o,MARVEL_PROLOGUE_CTOR,0,0))return fail(o);
 MarvelPrologueCutsceneStatics s={0};
 if(!statics(o,&s)||!OP(ctor_player)(U,&o->player)||!o->player||
    !OP(ctor_hold)(U,&o->hold)||!o->hold||o->hold==o->player||
    !OP(ctor_dialog)(U,&o->dialog)||!o->dialog||o->dialog==o->hold||o->dialog==o->player||
    !OP(ctor_base_menu)(U,false,"Menu\\Project\\Cutscene",&o->menu)||!o->menu||
    o->menu==o->player||o->menu==o->hold||o->menu==o->dialog)return finish(o,false);
 o->constructed=true;return finish(o,true);
}
bool marvel_product_prologue_cutscene_init(MarvelProductPrologueCutsceneSource*o){
 if(!root(o)||!o->constructed||o->initialized||!phase(o,MARVEL_PROLOGUE_INIT,0,0))return fail(o);
 MarvelPrologueCutsceneStatics s={0};
 /* Original #19694 base.Init, dialog.Init(menu), player flags/path,
  * player.Init and HoldToSkip.Init. All real native providers mandatory. */
 bool ok=statics(o,&s)&&OP(base_init)(U,o->menu)&&OP(dialog_init)(U,o->dialog,o->menu)&&
  OP(player_network_synched)(U,o->player,false)&&OP(player_path)(U,o->player,s.actual_list[0])&&
  OP(player_start_on_reset)(U,o->player,false)&&OP(player_can_start_without_authority)(U,o->player,true)&&
  OP(player_init)(U,o->player)&&OP(hold_init)(U,o->hold);
 if(ok)o->initialized=true;return finish(o,ok);
}
bool marvel_product_prologue_cutscene_reset(MarvelProductPrologueCutsceneSource*o){
 if(!root(o)||!o->initialized||o->reset||!phase(o,MARVEL_PROLOGUE_RESET,0,0))return fail(o);
 MarvelPrologueCutsceneStatics s={0};
 bool ok=OP(base_reset)(U,o->menu)&&OP(dialog_reset)(U,o->dialog)&&OP(player_reset)(U,o->player)&&
  OP(player_active)(U,o->player,true)&&OP(set_index)(U,0)&&OP(hold_reset)(U,o->hold)&&statics(o,&s)&&s.index==0;
 if(ok){o->end_called=false;o->reset=true;}return finish(o,ok);
}
static bool end(MarvelProductPrologueCutsceneSource*o,uint64_t v,float dt){
 if(o->end_called)return true;
 /* Original #19702 in the reached Tick, not a second source Tick.
  * Same actual one-entry source list; after natural done index==1 so no
  * duplicate Message20. An actual genuine HoldToSkip may End at index0. */
 o->phase=MARVEL_PROLOGUE_END;
 if(!OP(owns_actual_phase)(U,o,MARVEL_PROLOGUE_END,v,dt))return false;
 o->end_called=true;
 MarvelPrologueCutsceneStatics s={0};bool delegate=false,host=false;
 if(!OP(set_allow_any_button)(U,false)||!statics(o,&s)||s.allow_any_button)return false;
 for(size_t j=s.index;j<s.count;j++)if(!OP(send_original_message20)(U,s.actual_list[j]))return false;
 if(!OP(read_on_switch_delegate)(U,&delegate)||(delegate&&!OP(invoke_on_switch_delegate)(U))||
    !OP(read_actual_is_host)(U,&host)||(host&&!OP(send_actual_end_packet14)(U,o->info->context))||
    !statics(o,&s))return false;
 const uint8_t black[4]={0,0,0,255};
 return OP(request_actual_next_stage)(U,s.next_context,1.f,black,false,s.fade_out_music_end);
}
bool marvel_product_prologue_cutscene_tick(MarvelProductPrologueCutsceneSource*o,uint64_t visit,float dt){
 if(!root(o)||!o->reset||!visit||visit<=o->last_tick||!phase(o,MARVEL_PROLOGUE_TICK,visit,dt))return fail(o);
 MarvelPrologueCutsceneStatics s={0};bool done=false,active=false,hold=false;
 o->last_tick=visit;
 if(!OP(base_tick)(U,o->menu,dt)||!OP(dialog_tick)(U,o->dialog,dt)||!statics(o,&s))return finish(o,false);
 if(s.disconnect_on_start&&(!OP(set_disconnect_on_start)(U,false)||!OP(network_disconnect)(U,false)))return finish(o,false);
 if(!OP(player_tick)(U,o->player,dt)||!OP(hold_tick)(U,o->hold,dt)||!OP(read_player_done)(U,o->player,&done))return finish(o,false);
 if(!done&&!OP(read_player_active)(U,o->player,&active))return finish(o,false);
 if(done||!active){
    if(!statics(o,&s)||s.index!=0||!OP(send_original_message20)(U,s.actual_list[0])||
       !OP(set_index)(U,1)||!statics(o,&s)||s.index!=1)return finish(o,false);
    return finish(o,end(o,visit,dt));
 }
 if(!OP(read_hold_triggered)(U,o->hold,&hold))return finish(o,false);
 return finish(o,!hold||end(o,visit,dt));
}
bool marvel_product_prologue_cutscene_render(MarvelProductPrologueCutsceneSource*o,uint64_t v){
 if(!root(o)||!o->reset||!v||!phase(o,MARVEL_PROLOGUE_RENDER,v,0))return fail(o);
 /* #19693 ClearColor.Transparent and #19703 player.Render before actual
  * base MenuContext.Render. Do not inject a source black clear. */
 return finish(o,OP(player_render)(U,o->player)&&OP(base_render_transparent)(U,o->menu));
}
bool marvel_product_prologue_cutscene_render_over_drapes(MarvelProductPrologueCutsceneSource*o,uint64_t v){
 if(!root(o)||!o->reset||!v||!phase(o,MARVEL_PROLOGUE_OVER_DRAPES,v,0))return fail(o);
 bool loading=true;
 return finish(o,OP(base_render_over_drapes)(U,o->menu)&&OP(read_actual_loading)(U,&loading)&&
    (loading||OP(hold_render)(U,o->hold)));
}
bool marvel_product_prologue_cutscene_uninit(MarvelProductPrologueCutsceneSource*o){
 if(!root(o)||!o->initialized||!o->end_called||!phase(o,MARVEL_PROLOGUE_UNINIT,0,0))return fail(o);
 MarvelPrologueCutsceneStatics s={0},after={0};
 /* #19705 actual base.Uninit then player.Uninit; source Type.GetType
  * actual NextContext is distinct Stage so clear static list/Next. */
 bool ok=OP(base_uninit)(U,o->menu)&&OP(player_uninit)(U,o->player)&&statics(o,&s)&&
    OP(owns_next_stage_type)(U,s.next_context)&&OP(clear_actual_cutscene_list_and_next)(U)&&
    OP(read_actual_statics)(U,o,&after)&&after.actual_owner==o->static_owner&&
    after.count==0&&!after.next_context.size;
 if(ok)o->uninitialized=true;return finish(o,ok);
}
#undef OP
#undef U
#endif

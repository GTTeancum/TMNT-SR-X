#include "marvel_product_character_panel_source.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static bool fail(MarvelProductCharacterPanelSource*r){if(r){r->failed=true;if(r->group)r->group->failed=true;}return false;}
static bool group_live(const MarvelProductCharacterPanelSources*g)
{return g&&g->prepared&&!g->failed&&g->container&&g->ops&&g->ops->owns_actual_group(g->ops->ctx,g);}
static bool live(const MarvelProductCharacterPanelSource*r)
{return r&&group_live(r->group)&&!r->failed&&r->index<4&&r==r->group->panel+r->index&&r->nested&&
    r->nested==r->group->container->init->panels->panel+r->index&&r->group->ops->owns_actual_panel(r->group->ops->ctx,r);}
static MarvelProductGlobalServices*globals(const MarvelProductCharacterPanelSource*r)
{return r->group->container->init->frontend->menu.globals;}
static bool in_parent(const MarvelProductCharacterPanelSource*r,MarvelCharacterContainerPhase p)
{return live(r)&&r->group->active==r&&r->group->container->panel_ordinal==r->index&&
    marvel_product_character_container_owns_phase(r->group->container,p);}
bool marvel_product_character_panel_source_owns_occurrence(const MarvelProductCharacterPanelSource*r,MarvelCharacterPanelOccurrence p)
{
 if(!r||!p||r->occurrence!=p)return false;
 if(p==MARVEL_CHARACTER_PANEL_DELEGATE)return in_parent(r,MARVEL_CHARACTER_CONTAINER_PANEL_DELEGATE)&&r->constructed&&!r->initialized;
 if(p>=MARVEL_CHARACTER_PANEL_FSM_STATE)return in_parent(r,MARVEL_CHARACTER_CONTAINER_PANEL_INIT)&&r->constructed&&!r->initialized;
 return in_parent(r,MARVEL_CHARACTER_CONTAINER_PANEL_CTOR)&&!r->constructed;
}
static bool next(MarvelProductCharacterPanelSource*r,uint64_t*out)
{
 MarvelProductGlobalServices*g=globals(r);
 if(!out||*out||!g||!g->serial||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial!=UINT64_MAX;if(ok)*out=++*g->serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
static MarvelCookedBytes str(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
bool marvel_product_character_panel_sources_prepare(MarvelProductCharacterPanelSources*g,MarvelProductCharacterContainerOwner*c,const MarvelProductCharacterPanelSourceOps*h)
{
 if(!g||g->prepared||!c||!h||!h->ctx||!h->owns_actual_group||!h->owns_actual_panel||!h->read_actual_editor_mode||!h->lookup_actual||
    !h->set_actual_visible||!h->set_actual_button_return||!h->read_actual_anim_path||!h->set_actual_anim_path||!h->set_actual_dot||
    !h->read_actual_first_child||!h->read_actual_position||!h->clear_actual_children||!h->new_actual_icon||!h->set_actual_icon_name||
    !h->set_actual_icon_position||!h->set_actual_icon_path||!h->set_actual_icon_start||!h->play_actual_icon||!h->append_actual_icon||
    !h->owns_actual_icon_row||!h->set_actual_keep_safe||!h->set_actual_initial_selection||!h->read_actual_initial_selection||
    !h->read_actual_palette_list||!h->read_actual_palette_name||!h->set_actual_name_override||!h->set_actual_name_text||
    !h->set_actual_icon_visible||!h->read_actual_icon_visible||!h->set_actual_icon_palette||!h->read_actual_cheat52||!h->bind_actual_delegate||!h->owns_actual_delegate||!h->register_actual_state||!h->owns_actual_state||
    !h->read_actual_has_indexed_shader||!h->new_actual_tinted_flash||!h->init_actual_tinted_flash||!h->create_actual_smooth_flash||!h->owns_actual_flash)return false;
 *g=(MarvelProductCharacterPanelSources){.ops=h,.container=c,.prepared=true};return group_live(g);
}
#define STEP(n,call) do{r->occurrence=MARVEL_CHARACTER_PANEL_##n;bool source_ok=(call);r->occurrence=0;if(!source_ok)return false;}while(0)
static bool lookup(MarvelProductCharacterPanelSource*r,MarvelNativeMenuControl*p,const char*name,const char*type,MarvelNativeMenuControl*expected,MarvelNativeMenuControl**out)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;MarvelNativeMenuControl*a=NULL;
 r->lookup_parent=p;r->lookup_name=name;r->occurrence=MARVEL_CHARACTER_PANEL_LOOKUP;
 bool ok=h->lookup_actual(h->ctx,r,p,name,&a)&&a==expected;
 r->lookup_parent=NULL;r->lookup_name=NULL;r->occurrence=0;
 if(!ok||(a&&(!marvel_cooked_string_equals(a->source->base.name,name)||!marvel_cooked_string_equals(a->source->base.reader_name,type))))return false;
 *out=a;return true;
}
static bool visible(MarvelProductCharacterPanelSource*r,MarvelNativeMenuControl*c,bool v)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;
 if(!c)return false;r->pending_control=c;
 STEP(VISIBLE,h->set_actual_visible(h->ctx,r,c,v));
 r->pending_control=NULL;return true;
}
bool marvel_product_character_panel_source_owns_asset(const MarvelProductCharacterPanelSource*r,const void*v,MarvelCookedBytes key,bool animation)
{
 if(!r||!v||!key.data||!key.size)return false;
 if(animation)return v==r->pending_icon&&eq(key,r->pending_animation)&&
    (marvel_product_character_panel_source_owns_occurrence(r,MARVEL_CHARACTER_PANEL_HUD_START)||marvel_product_character_panel_source_owns_occurrence(r,MARVEL_CHARACTER_PANEL_DISPLAY_PLAY));
 if(!eq(key,r->pending_path))return false;
 return (v==r->pending_control&&marvel_product_character_panel_source_owns_occurrence(r,MARVEL_CHARACTER_PANEL_CAPSULE_SET))||
    (v==r->pending_icon&&(marvel_product_character_panel_source_owns_occurrence(r,MARVEL_CHARACTER_PANEL_HUD_PATH)||
      marvel_product_character_panel_source_owns_occurrence(r,MARVEL_CHARACTER_PANEL_DISPLAY_PATH)));
}
static bool capsule(MarvelProductCharacterPanelSource*r,uint64_t parent)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;const MarvelNativeMenuTree*t=&r->nested->tree;
 static const char base[]="Animations\\Menu\\CharacterSelect\\PlayerCapsule\\PlayerCapsule";
 /* Actual #1722 visits source children before testing self Animated.
    SubMenu nested tree has no additional dynamic children at this time. */
 for(size_t i=0;i<t->count;i++){
    const MarvelNativeMenuControl*n=t->node+i;if(n->parent!=parent)continue;
    if(!capsule(r,n->id))return false;
    if(!marvel_cooked_string_equals(n->source->base.reader_name,T(AnimatedObjectControl)))continue;
    MarvelCookedBytes a={0},b={0};r->pending_control=n;
    STEP(CAPSULE_READ,h->read_actual_anim_path(h->ctx,r,n,&a));
    if(marvel_cooked_string_equals(a,base)){
       /* Original second actual AnimationPath getter before Concat. */
       STEP(CAPSULE_READ,h->read_actual_anim_path(h->ctx,r,n,&b)&&marvel_cooked_string_equals(b,base));
       char path[128];int len=snprintf(path,sizeof path,"%sP%u",base,r->index+1);
       if(len<=0||(size_t)len>=sizeof path)return false;
       r->pending_path=str(path);r->occurrence=MARVEL_CHARACTER_PANEL_CAPSULE_SET;
       bool ok=h->set_actual_anim_path(h->ctx,r,n,r->pending_path);r->occurrence=0;r->pending_path=(MarvelCookedBytes){0};
       if(!ok)return false;r->capsule_swaps++;
    }
    r->pending_control=NULL;
 }
 return true;
}
static bool capture(MarvelProductCharacterPanelSource*r,MarvelNativeMenuControl*g,MarvelNativeMenuControl*expected,MarvelNativeMenuControl**out,float pos[3])
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;r->pending_control=g;
 STEP(FIRST_CHILD,h->read_actual_first_child(h->ctx,r,g,out)&&*out==expected&&h->read_actual_position(h->ctx,r,*out,pos)&&
    isfinite(pos[0])&&isfinite(pos[1])&&isfinite(pos[2]));
 r->pending_control=NULL;return true;
}
static bool clear(MarvelProductCharacterPanelSource*r,MarvelNativeMenuControl*g)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;r->pending_control=g;
 STEP(CLEAR,h->clear_actual_children(h->ctx,r,g));
 r->pending_control=NULL;return true;
}
static bool characters(MarvelProductCharacterPanelSource*r,MarvelCharacterPanelOccurrence p,MarvelStage01ProductGlobalData**out)
{
 MarvelProductGlobalServices*g=globals(r);r->occurrence=p;
 bool ok=g&&marvel_product_global_services_character_singleton(g);r->occurrence=0;
 if(!ok||!g->data||g->data->character_count!=15||!marvel_stage01_product_global_owns_catalog(g->data,&g->data->catalog))return false;
 *out=g->data;return true;
}
static bool unique(const MarvelProductCharacterPanelSource*r,const void*v)
{
 if(!v||v==r||v==r->group||v==r->panel)return false;
 const MarvelProductCharacterInitOwner*a=r->group->container->init;
 for(size_t j=0;j<a->frontend->tree.count;j++)if(v==a->frontend->tree.node+j)return false;
 for(unsigned i=0;i<4;i++){
    const MarvelNativeMenuTree*t=&a->panels->panel[i].tree;
    for(size_t j=0;j<t->count;j++)if(v==t->node+j)return false;
    const MarvelProductCharacterPanelSource*p=r->group->panel+i;
    if(v==p||v==p->main_template||v==p->secondary_template||v==p->display_template||v==p->tinted_flash||v==p->smooth_flash)return false;
    for(size_t j=0;j<=p->icon_count&&j<15;j++){const MarvelCharacterPanelIconRow*q=p->icons+j;
       if(v==q->main_icon||v==q->secondary_icon||v==q->display)return false;}
 }
 return true;
}
static bool make(MarvelProductCharacterPanelSource*r,MarvelCharacterPanelOccurrence phase,const void**out)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;const void*v=NULL;r->occurrence=phase;
 bool ok=h->new_actual_icon(h->ctx,r,&v)&&unique(r,v);r->occurrence=0;if(ok)*out=v;return ok;
}
static bool icon_path(MarvelProductCharacterPanelSource*r,MarvelCharacterPanelOccurrence p,const void*v,MarvelCookedBytes key)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;r->pending_icon=v;r->pending_path=key;r->occurrence=p;
 bool ok=h->set_actual_icon_path(h->ctx,r,v,key);
 r->occurrence=0;r->pending_icon=NULL;r->pending_path=(MarvelCookedBytes){0};return ok;
}
static bool icon_anim(MarvelProductCharacterPanelSource*r,MarvelCharacterPanelOccurrence p,const void*v,const char*key)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;r->pending_icon=v;r->pending_animation=str(key);r->occurrence=p;
 bool ok=p==MARVEL_CHARACTER_PANEL_HUD_START?h->set_actual_icon_start(h->ctx,r,v,key):h->play_actual_icon(h->ctx,r,v,key);
 r->occurrence=0;r->pending_icon=NULL;r->pending_animation=(MarvelCookedBytes){0};return ok;
}
static bool icon(MarvelProductCharacterPanelSource*r,const MarvelStage01CharacterInfo*c)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;
 if(r->icon_count>=15||r->pending||!c||!c->internal_name.data||!c->internal_name.size||c->internal_name.size>=48||!c->animator.size)return false;
 MarvelCharacterPanelIconRow*q=r->icons+r->icon_count;r->pending=q;q->character=c;
 if(!make(r,MARVEL_CHARACTER_PANEL_ICON_MAIN_NEW,&q->main_icon)||!make(r,MARVEL_CHARACTER_PANEL_ICON_SECONDARY_NEW,&q->secondary_icon))return false;
 STEP(ICON_NAME,h->set_actual_icon_name(h->ctx,r,q->main_icon,c->internal_name));
 /* #1716 actual mode0 branch (NOT preceding mode2 carousel paths). */
 STEP(ICON_POSITION,h->set_actual_icon_position(h->ctx,r,q->main_icon,r->main_pos));
 STEP(ICON_POSITION,h->set_actual_icon_position(h->ctx,r,q->secondary_icon,r->secondary_pos));
 char path[192];int len=snprintf(path,sizeof path,"Animations\\HUD\\Players\\%.*s\\%.*s",(int)c->internal_name.size,c->internal_name.data,
    (int)c->internal_name.size,c->internal_name.data);
 if(len<=0||(size_t)len>=sizeof path)return false;
 if(!icon_path(r,MARVEL_CHARACTER_PANEL_HUD_PATH,q->main_icon,str(path))||
    !icon_anim(r,MARVEL_CHARACTER_PANEL_HUD_START,q->main_icon,"Heroidsmall")||
    !icon_path(r,MARVEL_CHARACTER_PANEL_HUD_PATH,q->secondary_icon,str(path))||
    !icon_anim(r,MARVEL_CHARACTER_PANEL_HUD_START,q->secondary_icon,"Heroidsmall"))return false;
 if(!make(r,MARVEL_CHARACTER_PANEL_ICON_DISPLAY_NEW,&q->display))return false;
 if(!icon_path(r,MARVEL_CHARACTER_PANEL_DISPLAY_PATH,q->display,c->animator)||
    !icon_anim(r,MARVEL_CHARACTER_PANEL_DISPLAY_PLAY,q->display,"Selectscreenstart"))return false;
 /* Original direct Children.Add, not AddChild or explicit control.Init. */
 STEP(ICON_APPEND,h->append_actual_icon(h->ctx,r,r->display_group,q->display));
 STEP(ICON_POSITION,h->set_actual_icon_position(h->ctx,r,q->display,r->display_pos));
 STEP(ICON_NAME,h->set_actual_icon_name(h->ctx,r,q->secondary_icon,c->internal_name));
 STEP(ICON_APPEND,h->append_actual_icon(h->ctx,r,r->main_icons,q->main_icon));
 STEP(ICON_APPEND,h->append_actual_icon(h->ctx,r,r->secondary_icons,q->secondary_icon));
 if(!h->owns_actual_icon_row(h->ctx,r,q,r->icon_count))return false;
 r->icon_count++;r->pending=NULL;return true;
}
static bool static_controls(MarvelProductCharacterPanelSource*r)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;
 MarvelNativeMenuTree*outer=&r->group->container->init->frontend->tree;MarvelNativeMenuControl*n=(MarvelNativeMenuControl*)r->nested->tree.node;
 char name[12];int len=snprintf(name,sizeof name,"Panel%u",r->index);
 if(len<=0||(size_t)len>=sizeof name||!lookup(r,NULL,name,T(SubMenuControl),outer->node+3+4*r->index,&r->panel)||
    r->panel!=r->nested->parent)return false;
#define GET(dst,p,name,cls,ord) if(!lookup(r,p,name,T(cls),n+ord,&r->dst))return false
#define NULL_GET(dst,p,name,cls) if(!lookup(r,p,name,T(cls),NULL,&r->dst))return false
 GET(press_to_join,r->panel,"PressToJoin",AnimatedObjectControl,16);
 GET(select_group,r->panel,"CharacterSelectGroup",GroupControl,0);if(!visible(r,r->select_group,false))return false;
 GET(main_icons,r->panel,"HeroMainIcon",GroupControl,6);GET(secondary_icons,r->panel,"HeroSecondaryIcon",GroupControl,8);
 NULL_GET(panel_bg,r->panel,"Panel",AnimatedObjectControl);
 GET(join_button,r->panel,"PressToJoinButton",ButtonControl,17);
 STEP(BUTTON_RETURN,h->set_actual_button_return(h->ctx,r,r->join_button,false));
 if(r->index&&(!capsule(r,0)||r->capsule_swaps!=5))return false;
 GET(ok,r->select_group,"Ok",AnimatedObjectControl,14);if(!visible(r,r->ok,false))return false;
 NULL_GET(palette,r->select_group,"Palette",AnimatedObjectControl);
 NULL_GET(palette_arrows,r->select_group,"PaletteArrows",AnimatedObjectControl);
 if(!lookup(r,r->panel,"Selection",T(MultiDirectionSelectionMenuControl),outer->node+4+4*r->index,&r->selection)||
    !visible(r,r->selection,false))return false;
 STEP(DOT,h->set_actual_dot(h->ctx,r,r->selection,0.01f));
 GET(main_selection,r->select_group,"MainSelection",AnimatedObjectControl,10);if(!visible(r,r->main_selection,false))return false;
 GET(secondary_selection,r->select_group,"SecondarySelection",AnimatedObjectControl,12);
 /* Original IL0x23e repeats main-selection hide, not secondary. */
 if(!visible(r,r->main_selection,false))return false;
 GET(level,r->main_selection,"Level",FloatTextControl,11);GET(level_secondary,r->secondary_selection,"Level",FloatTextControl,13);
 GET(display_group,r->panel,"HeroIcon",GroupControl,1);
 GET(hero_name,r->panel,"CharacterName",MenuTextControl,4);
 GET(online_name,r->select_group,"OnlineName",MenuTextControl,3);if(!visible(r,r->online_name,false))return false;
#undef GET
#undef NULL_GET
 return capture(r,r->main_icons,n+7,&r->main_template,r->main_pos)&&
    capture(r,r->secondary_icons,n+9,&r->secondary_template,r->secondary_pos)&&
    capture(r,r->display_group,n+2,&r->display_template,r->display_pos)&&
    clear(r,r->main_icons)&&clear(r,r->secondary_icons)&&clear(r,r->display_group);
}
static bool initial_palette_names(MarvelProductCharacterPanelSource*r,const MarvelStage01CharacterInfo*c)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;const void*list=NULL;size_t count=0;
 r->available_count=0;
 if(!next(r,&r->temp_palette_list))return false;
 STEP(PALETTES,h->read_actual_palette_list(h->ctx,r,c,&list,&count)&&list&&count<=128);
 MarvelCookedBytes names[128];size_t n=0;
 for(size_t i=0;i<count;i++){
    MarvelCookedBytes v={0};STEP(PALETTES,h->read_actual_palette_name(h->ctx,r,list,i,&v)&&v.data);
    if(!marvel_cooked_string_equals(v,"Default")&&!marvel_cooked_string_equals(v,"Silhouette"))names[n++]=v;
 }
 for(size_t i=0;i<n;i++){
    /* #1745 original repeated CharacterInfo.Palettes getter + IndexOf. */
    const void*again=NULL;size_t extent=0;
    STEP(PALETTE_INDEX,h->read_actual_palette_list(h->ctx,r,c,&again,&extent)&&again==list&&extent==count);
    for(size_t j=0;j<extent;j++){
       MarvelCookedBytes v={0};STEP(PALETTE_INDEX,h->read_actual_palette_name(h->ctx,r,again,j,&v)&&v.data);
       if(eq(v,names[i])){r->available[r->available_count++]=(unsigned)j;break;}
    }
 }
 return true;
}
static bool read_cursor(MarvelProductCharacterPanelSource*r)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;size_t count=0;const void*item=NULL;
 STEP(SELECTION_READ,h->read_actual_initial_selection(h->ctx,r,r->selection,&r->cursor,&r->has_changed,&count,&item)&&
    r->cursor==0&&!r->has_changed&&!count&&!item);
 return true;
}
static bool initial_info(MarvelProductCharacterPanelSource*r)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;MarvelStage01ProductGlobalData*d=NULL;
 /* #1746 reads actual CurrentSelection for the argument before #1745. */
 if(!read_cursor(r)||!characters(r,MARVEL_CHARACTER_PANEL_INFO_CHARACTER,&d)||d->catalog.rows[r->cursor]!=r->selected_character)return false;
 const MarvelStage01CharacterInfo*c=d->catalog.rows[r->cursor];
 if(!initial_palette_names(r,c))return false;
 const MarvelCookedRoleField*name=marvel_stage01_character_info_field(c,"FullName");
 if(!name||name->kind!=MARVEL_ROLE_STRING||name->width!=1)return false;
 STEP(NAME_TEXT,h->set_actual_name_override(h->ctx,r,r->hero_name,str("")));
 STEP(NAME_TEXT,h->set_actual_name_text(h->ctx,r,r->hero_name,name->value.text[0]));
 /* #1691 Save null (PlayerInfo still null); SelectingMainHero true. */
 return visible(r,r->level,false);
}
static bool initial_icons(MarvelProductCharacterPanelSource*r)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;MarvelStage01ProductGlobalData*d=NULL;
 /* #1730 null nullable player indices -> -1; actual FSM initial255.
    Each condition performs its independent CharacterManager getter. */
 size_t i=0;
 for(;;i++){
    if(!characters(r,MARVEL_CHARACTER_PANEL_ICON_COUNT,&d))return false;
    if(i>=d->catalog.count)break;
    if(i>=r->icon_count||r->icons[i].character!=d->catalog.rows[i])return false;
    const MarvelCharacterPanelIconRow*q=r->icons+i;
    STEP(ICON_VISIBLE,h->set_actual_icon_visible(h->ctx,r,q->main_icon,false));
    STEP(ICON_VISIBLE,h->set_actual_icon_visible(h->ctx,r,q->secondary_icon,false));
    STEP(ICON_PALETTE,h->set_actual_icon_palette(h->ctx,r,q->main_icon,1));
    STEP(ICON_PALETTE,h->set_actual_icon_palette(h->ctx,r,q->secondary_icon,1));
    STEP(ICON_VISIBLE,h->set_actual_icon_visible(h->ctx,r,q->display,false));
    bool shown=true;STEP(ICON_VISIBLE_READ,h->read_actual_icon_visible(h->ctx,r,q->display,&shown)&&!shown);
 }
 if(i!=15||!characters(r,MARVEL_CHARACTER_PANEL_LOCK_CHARACTER,&d)||!read_cursor(r)||d->catalog.rows[r->cursor]!=r->selected_character)return false;
 bool cheat=false;STEP(LOCK_CHEAT,h->read_actual_cheat52(h->ctx,r,&cheat));
 if(!cheat){
    const MarvelCookedRoleField*dlc=marvel_stage01_character_info_field(r->selected_character,"DLCRequirement");
    if(!dlc||dlc->kind!=MARVEL_ROLE_STRING||dlc->width!=1||dlc->value.text[0].size)return false;
 }
 /* IsLocked(null) false, actual no Save; FSM not state1 means no name
    color or selected-hero effect. Canonical first icon exists only UI. */
 r->current_selection_locked=false;return read_cursor(r)&&r->icons[r->cursor].main_icon!=NULL&&r->fsm_state==255;
}
static bool initial_selection(MarvelProductCharacterPanelSource*r)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;MarvelStage01ProductGlobalData*d=NULL;
 if(r->player||r->fsm_state!=255||r->showing_selection_animation||!characters(r,MARVEL_CHARACTER_PANEL_INITIAL_COUNT,&d))return false;
 /* Actual CurrentSelection=0 % original count before grid Items.Add. */
 STEP(INITIAL_SELECTION,h->set_actual_initial_selection(h->ctx,r,r->selection,0));
 if(!read_cursor(r)||!characters(r,MARVEL_CHARACTER_PANEL_SELECTED_CHARACTER,&d)||!read_cursor(r))return false;
 r->selected_character=d->catalog.rows[r->cursor]; /* UI-only source field */
 return r->selected_character&&initial_info(r)&&initial_icons(r)&&!r->player;
}
static bool construct(MarvelProductCharacterPanelSource*r)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;
 if(!in_parent(r,MARVEL_CHARACTER_CONTAINER_PANEL_CTOR)||!r->nested->constructed||!r->nested->initialized||
    !r->nested->tree.live||r->nested->tree.failed||r->nested->tree.count!=18||r->nested->typed.field_count!=150||
    r->nested->tree.typed!=&r->nested->typed||r->identity)return false;
 /* #1716 source new FSM, palette list before Object.ctor. */
 if(!next(r,&r->identity)||!next(r,&r->fsm)||!next(r,&r->palettes))return false;
 r->fsm_state=r->fsm_next=r->fsm_previous=255;r->last_update_score=-1;r->dlc_check_timer=-1.0f;r->mode=0;
 bool editor=true;STEP(EDITOR_CTOR,h->read_actual_editor_mode(h->ctx,r,&editor)&&!editor);
 if(!static_controls(r))return false;
 MarvelStage01ProductGlobalData*d=NULL;
 if(!characters(r,MARVEL_CHARACTER_PANEL_CHARACTERS,&d))return false;
 for(size_t i=0;i<d->catalog.count;i++)if(!icon(r,d->catalog.rows[i]))return false;
 if(r->icon_count!=15)return false;
 STEP(KEEP_SAFE,h->set_actual_keep_safe(h->ctx,r,r->online_name,true));
 if(!initial_selection(r))return false;
 r->constructed=true;return true;
}
bool marvel_product_character_panel_source_construct(void*u,const MarvelProductCharacterContainerOwner*c,unsigned i,const MarvelProductCharacterPanelMenu*m,const void**out)
{
 MarvelProductCharacterPanelSources*g=u;
 if(!group_live(g)||c!=g->container||i>=4||i!=g->constructed||g->active||!out||m!=c->init->panels->panel+i)return false;
 MarvelProductCharacterPanelSource*r=g->panel+i;
 *r=(MarvelProductCharacterPanelSource){.group=g,.nested=m,.index=i};
 g->active=r;bool ok=construct(r);g->active=NULL;
 if(!ok)return fail(r);
 g->constructed++;*out=r;return true;
}
bool marvel_product_character_panel_source_owns_ctor(void*u,const MarvelProductCharacterContainerOwner*c,unsigned i,const void*v)
{
 const MarvelProductCharacterPanelSources*g=u;
 if(!group_live(g)||c!=g->container||i>=g->constructed||i>=4||v!=g->panel+i)return false;
 const MarvelProductCharacterPanelSource*r=v;
 if(!live(r)||!r->constructed||!r->identity||!r->fsm||!r->palettes||!r->temp_palette_list||r->icon_count!=15||r->pending||
    r->occurrence||r->pending_control||r->pending_icon||r->pending_path.data||r->pending_animation.data||r->mode||r->capsule_swaps!=(i?5u:0u))return false;
 for(size_t j=0;j<r->icon_count;j++)if(!g->ops->owns_actual_icon_row(g->ops->ctx,r,r->icons+j,j))return false;
 return true;
}
bool marvel_product_character_panel_source_delegate(void*u,const MarvelProductCharacterContainerOwner*c,const void*v,unsigned method)
{
 MarvelProductCharacterPanelSources*g=u;
 if(!group_live(g)||c!=g->container||g->active||c->panel_ordinal>=4||v!=g->panel+c->panel_ordinal)return false;
 MarvelProductCharacterPanelSource*r=g->panel+c->panel_ordinal;
 static const unsigned source[]={2107,2108,2109,2120,2121,2122};
 if(!r->constructed||r->initialized||r->delegate_count>=6||method!=source[r->delegate_count])return fail(r);
 g->active=r;r->occurrence=MARVEL_CHARACTER_PANEL_DELEGATE;uint64_t id=0;
 bool ok=marvel_product_character_panel_source_owns_occurrence(r,MARVEL_CHARACTER_PANEL_DELEGATE)&&
    g->ops->bind_actual_delegate(g->ops->ctx,r,c,method,&id)&&id&&g->ops->owns_actual_delegate(g->ops->ctx,r,c,method,id);
 r->occurrence=0;g->active=NULL;
 for(unsigned i=0;i<4;i++){
    for(unsigned j=0;j<g->panel[i].delegate_count;j++)if(g->panel[i].delegates[j]==id)ok=false;
    for(unsigned j=0;j<g->panel[i].state_count;j++)if(g->panel[i].states[j]==id)ok=false;
 }
 if(!ok)return fail(r);r->delegates[r->delegate_count++]=id;return true;
}
static bool init(MarvelProductCharacterPanelSource*r)
{
 const MarvelProductCharacterPanelSourceOps*h=r->group->ops;
 if(!in_parent(r,MARVEL_CHARACTER_CONTAINER_PANEL_INIT)||!r->constructed||r->initialized||r->delegate_count!=6||r->state_count)return false;
 /* #1737 original eight registrations, exact method order. */
 for(unsigned i=0;i<8;i++){
    uint64_t id=0;STEP(FSM_STATE,h->register_actual_state(h->ctx,r,i,1752+i,&id)&&id&&h->owns_actual_state(h->ctx,r,i,1752+i,id));
    for(unsigned p=0;p<4;p++){
       const MarvelProductCharacterPanelSource*q=r->group->panel+p;
       for(unsigned j=0;j<q->state_count;j++)if(q->states[j]==id)return false;
       for(unsigned j=0;j<q->delegate_count;j++)if(q->delegates[j]==id)return false;
    }
    r->states[i]=id;r->state_count++;
 }
 bool editor=true,indexed=false;
 STEP(EDITOR_INIT,h->read_actual_editor_mode(h->ctx,r,&editor)&&!editor);
 r->is_in_boss_intro=false;
 /* #1717 actual first HUD main icon AnimatorData.HasIndexedShader. */
 STEP(FLASH_INDEXED,h->read_actual_has_indexed_shader(h->ctx,r,r->main_icons,r->icons[0].main_icon,&indexed));
 const void*v=NULL;
 STEP(FLASH_NEW,h->new_actual_tinted_flash(h->ctx,r,indexed,&v)&&unique(r,v));
 r->tinted_flash=v;
 STEP(FLASH_INIT,h->init_actual_tinted_flash(h->ctx,r,v));
 v=NULL;
 /* Original CreateSmoothFlash signature has integer flags/amplitudes,
    exact enum0, four colors, .1,10,0,0,0,.3,10,0. */
 STEP(FLASH_SMOOTH,h->create_actual_smooth_flash(h->ctx,r,0,0xffffffffu,0xffffffffu,0u,0u,0.1f,10,0.0f,0,0.0f,0.3f,10,0,&v)&&unique(r,v));
 r->smooth_flash=v;
 if(!h->owns_actual_flash(h->ctx,r,r->tinted_flash,r->smooth_flash))return false;
 r->initialized=true;return true;
}
#undef STEP
bool marvel_product_character_panel_source_init(void*u,const MarvelProductCharacterContainerOwner*c,const void*v)
{
 MarvelProductCharacterPanelSources*g=u;
 if(!group_live(g)||c!=g->container||g->active||c->panel_ordinal>=4||c->panel_ordinal!=g->initialized||v!=g->panel+c->panel_ordinal)return false;
 MarvelProductCharacterPanelSource*r=g->panel+c->panel_ordinal;g->active=r;
 bool ok=init(r);g->active=NULL;if(!ok)return fail(r);g->initialized++;return true;
}
bool marvel_product_character_panel_source_owns_init(void*u,const MarvelProductCharacterContainerOwner*c,unsigned i,const void*v)
{
 const MarvelProductCharacterPanelSources*g=u;
 if(!marvel_product_character_panel_source_owns_ctor(u,c,i,v)||i>=g->initialized)return false;
 const MarvelProductCharacterPanelSource*r=v;
 if(!r->initialized||r->delegate_count!=6||r->state_count!=8||!r->tinted_flash||!r->smooth_flash||
    !g->ops->owns_actual_flash(g->ops->ctx,r,r->tinted_flash,r->smooth_flash))return false;
 static const unsigned source[]={2107,2108,2109,2120,2121,2122};
 for(unsigned j=0;j<6;j++)if(!g->ops->owns_actual_delegate(g->ops->ctx,r,c,source[j],r->delegates[j]))return false;
 for(unsigned j=0;j<8;j++)if(!g->ops->owns_actual_state(g->ops->ctx,r,j,1752+j,r->states[j]))return false;
 return true;
}

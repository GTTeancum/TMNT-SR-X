#include "marvel_product_character_panel_reset.h"
static bool fail(MarvelProductCharacterPanelReset*r){if(r)r->failed=true;return false;}
static MarvelProductGlobalServices*globals(const MarvelProductCharacterPanelReset*r){return r->reset->init->frontend->menu.globals;}
static bool live(const MarvelProductCharacterPanelReset*r)
{return r&&r->prepared&&!r->failed&&r->ops&&r->reset&&r->container&&r->panels&&r->panels->container==r->container&&
    r->container->init==r->reset->init&&marvel_product_character_container_owns(r->container,r->reset->init,r->container)&&r->ops->owns_actual_owner(r->ops->ctx,r);}
static bool source_scope(const MarvelProductCharacterPanelReset*r)
{return live(r)&&!r->reset_complete&&(marvel_product_character_reset_owns_occurrence(r->reset,MARVEL_CHARACTER_RESET_CONTAINER_MAX)||
    marvel_product_character_reset_owns_occurrence(r->reset,MARVEL_CHARACTER_RESET_CONTAINER_RESET));}
bool marvel_product_character_panel_reset_owns_occurrence(const MarvelProductCharacterPanelReset*r,MarvelCharacterPanelResetOccurrence o)
{return source_scope(r)&&o&&r->occurrence==o;}
bool marvel_product_character_panel_reset_prepare(MarvelProductCharacterPanelReset*r,MarvelProductCharacterResetOwner*z,MarvelProductCharacterContainerOwner*c,
 MarvelProductCharacterPanelSources*p,const MarvelProductCharacterPanelResetOps*h)
{
 if(!r||r->prepared||!z||!c||!p||!h||!h->ctx||!h->owns_actual_owner||!h->read_actual_editor||!h->reset_actual_flash||
    !h->owns_actual_fsm_enter||!h->set_actual_disable_button_flash||!h->set_actual_visible||!h->read_actual_item_count||!h->set_actual_item_disabled||
    !h->read_actual_cursor||!h->update_actual_local_info||!h->owns_actual_persisted_host||!h->set_actual_icon_visible||
    !h->read_actual_icon_visible||!h->set_actual_icon_palette||!h->read_actual_locked||!h->apply_actual_selection_color)return false;
 *r=(MarvelProductCharacterPanelReset){.ops=h,.reset=z,.container=c,.panels=p,.prepared=true};return live(r)||fail(r);
}
#define STEP(n,call) do{r->occurrence=MARVEL_CHARACTER_PANEL_RESET_##n;bool source_ok=(call);r->occurrence=0;if(!source_ok)return false;}while(0)
static bool visible(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p,MarvelNativeMenuControl*v,bool b)
{
 const MarvelProductCharacterPanelResetOps*h=r->ops;if(!v)return false;
 STEP(VISIBLE,h->set_actual_visible(h->ctx,r,p,v,b));return true;
}
static bool enabled(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p,bool b)
{
 if(!p||!p->initialized)return false;
 /* #1720 SetEnabled only source FSM state0 and non-null PressToJoin. */
 if(p->fsm_state==0&&p->press_to_join){const MarvelProductCharacterPanelResetOps*h=r->ops;
    STEP(ENABLED,h->set_actual_visible(h->ctx,r,p,p->press_to_join,b));}
 return true;
}
static bool adjust(MarvelProductCharacterPanelReset*r)
{
 MarvelProductGlobalServices*g=globals(r);const MarvelProductMissionCharacterReceipt*c=r->reset->init->receipt;
 size_t count=0;STEP(ADJUST_GETTER,marvel_product_global_services_player_singleton(g));
 if(!c->manager||c->manager!=&g->data->players||!c->manager->source_player_lock||SDL_LockMutex(c->manager->source_player_lock))return false;
 count=c->manager->count;bool ok=marvel_product_native_title_input_owns_process_row(c->title,c->manager,c->player);
 if(SDL_UnlockMutex(c->manager->source_player_lock))ok=false;if(!ok)return false;
 /* #2102 signed IL arithmetic, actual live Panel.PlayerInfo, then
    independent actual EngineSettings.MaxPlayers loop count. */
 int j=0;
 for(unsigned i=0;;i++){
    if(!g->data->settings_ready||g->data->engine.max_players!=4)return false;
    if(i>=(unsigned)g->data->engine.max_players)break;
    MarvelProductCharacterPanelSource*p=r->panels->panel+i;
    bool present=p->player!=NULL;
    if(present&&(p->player!=c->player||p->player->player_id!=i))return false;
    r->adjusting=p;
    if(!enabled(r,p,present||((int)i-j-1<=(int)r->container->max_player_allowed-(int)count)))return false;
    r->adjusting=NULL;if(present)j++;
 }
 r->adjust_count++;return true;
}
bool marvel_product_character_panel_reset_set_max(void*u,const MarvelProductCharacterResetOwner*z,const void*object,unsigned n)
{
 MarvelProductCharacterPanelReset*r=u;
 if(!source_scope(r)||z!=r->reset||object!=r->container||r->max_set||r->active||r->occurrence||n!=4||
    !marvel_product_character_reset_owns_occurrence(z,MARVEL_CHARACTER_RESET_CONTAINER_MAX))return fail(r);
 /* #2093 writes backing first, calls real AdjustPanelsEnabled. */
 r->container->max_player_allowed=n;r->max_set=true;
 return adjust(r)||fail(r);
}
static bool player(MarvelProductCharacterPanelReset*r,MarvelCharacterPanelResetOccurrence p,unsigned index,MarvelSourcePlayer**out)
{
 const MarvelProductMissionCharacterReceipt*c=r->reset->init->receipt;MarvelProductGlobalServices*g=globals(r);
 r->occurrence=p;bool ok=marvel_product_global_services_player_singleton(g);r->occurrence=0;
 if(!ok||!c->manager||c->manager!=&g->data->players||!c->manager->source_player_lock||SDL_LockMutex(c->manager->source_player_lock))return false;
 MarvelSourcePlayer*v=NULL;
 for(size_t i=0;i<c->manager->count;i++)if(c->manager->rows[i].player_id==index){v=c->manager->rows+i;break;}
 ok=marvel_product_native_title_input_owns_process_row(c->title,c->manager,c->player)&&(!v||v==c->player);
 if(SDL_UnlockMutex(c->manager->source_player_lock))ok=false;
 if(ok)*out=v;return ok;
}
static bool character(MarvelProductCharacterPanelReset*r,MarvelCharacterPanelResetOccurrence o,MarvelStage01ProductGlobalData**out)
{
 MarvelProductGlobalServices*g=globals(r);r->occurrence=o;bool ok=marvel_product_global_services_character_singleton(g);r->occurrence=0;
 if(!ok||!g->data||g->data->catalog.count!=15||!marvel_stage01_product_global_owns_catalog(g->data,&g->data->catalog))return false;
 *out=g->data;return true;
}
static bool cursor(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p,int*out)
{
 const MarvelProductCharacterPanelResetOps*h=r->ops;size_t count=0;const void*item=NULL;int n=-1;
 /* Actual populated MultiDirection selector after #14149 Reset(0),
    use current real item identity and never synthesize a user choice. */
 STEP(CURSOR,h->read_actual_cursor(h->ctx,r,p,&n,&count,&item)&&count==r->container->grid_count&&n>=0&&
    (size_t)n<count&&item==r->container->rows[n].item);
 *out=n;p->cursor=n;return true;
}
static bool read_host(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p)
{
 const MarvelProductMissionCharacterReceipt*c=r->reset->init->receipt;MarvelProductGlobalServices*g=globals(r);
 if(!p->player||p->player!=c->player)return false;
 r->host=p->player;r->profile=marvel_product_player_saves_find(g->data->player_saves,r->host->save);
 STEP(SAVE_READ,r->profile&&r->profile==&g->data->save&&r->ops->owns_actual_persisted_host(r->ops->ctx,r,r->host,r->profile));
 return true;
}
static bool palette_one(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p)
{
 const MarvelProductMissionCharacterReceipt*c=r->reset->init->receipt;
 if(!p->player||p->player!=c->player||!c->manager->source_player_lock||SDL_LockMutex(c->manager->source_player_lock))return false;
 bool ok=marvel_product_native_title_input_owns_process_row(c->title,c->manager,c->player)&&c->player->heroes[0].character_index==-1&&
    c->player->heroes[0].owner==c->player->id&&c->player->heroes[0].id;
 /* Original #1746 selects primary slot because SlotUsed false, actual
    HeroInfo.#98 setter only writes PaletteIndex1, NOT CharacterIndex. */
 if(ok)c->player->heroes[0].palette_index=1;
 return SDL_UnlockMutex(c->manager->source_player_lock)==0&&ok;
}
static bool read_palette(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p,unsigned slot,int32_t*out)
{
 const MarvelProductMissionCharacterReceipt*c=r->reset->init->receipt;
 if(slot>=2||!out||!c->manager->source_player_lock||SDL_LockMutex(c->manager->source_player_lock))return false;
 bool ok=p->player==c->player&&marvel_product_native_title_input_owns_process_row(c->title,c->manager,c->player);
 if(ok)*out=p->player->heroes[slot].palette_index;
 return SDL_UnlockMutex(c->manager->source_player_lock)==0&&ok;
}
static bool icons(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p)
{
 const MarvelProductCharacterPanelResetOps*h=r->ops;MarvelStage01ProductGlobalData*d=NULL;int current=-1;
 const MarvelProductMissionCharacterReceipt*c=r->reset->init->receipt;
 if(!c->manager->source_player_lock||SDL_LockMutex(c->manager->source_player_lock))return false;
 bool ok=p->player==c->player&&marvel_product_native_title_input_owns_process_row(c->title,c->manager,c->player)&&
    p->player->heroes[0].character_index==-1&&p->player->heroes[1].character_index==-1;
 if(SDL_UnlockMutex(c->manager->source_player_lock))ok=false;
 if(!ok||p->fsm_state!=1||p->showing_selection_animation||!cursor(r,p,&current))return false;
 /* #1730 state1 and actual primary SlotUsed=false: display primary UI
    highlight, no assigned HeroInfo index. Actual independent loop
    CharacterManager.Count and actual icon visibility/palette each row. */
 size_t i=0;
 for(;;i++){
    if(!character(r,MARVEL_CHARACTER_PANEL_RESET_ICON_COUNT,&d))return false;
    if(i>=d->catalog.count)break;
    if(i>=p->icon_count||p->icons[i].character!=d->catalog.rows[i])return false;
    const MarvelCharacterPanelIconRow*q=p->icons+i;bool show=i==(size_t)current;
    STEP(ICON_VISIBLE,h->set_actual_icon_visible(h->ctx,r,p,q->main_icon,show));
    STEP(ICON_VISIBLE,h->set_actual_icon_visible(h->ctx,r,p,q->secondary_icon,false));
    int32_t primary=0,secondary=0;
    STEP(ICON_PALETTE,read_palette(r,p,0,&primary)&&h->set_actual_icon_palette(h->ctx,r,p,q->main_icon,primary));
    STEP(ICON_PALETTE,read_palette(r,p,1,&secondary)&&h->set_actual_icon_palette(h->ctx,r,p,q->secondary_icon,secondary));
    if(!read_palette(r,p,0,&primary))return false;
    STEP(ICON_VISIBLE,h->set_actual_icon_visible(h->ctx,r,p,q->display,show));
    bool actual=false;STEP(ICON_VISIBLE,h->read_actual_icon_visible(h->ctx,r,p,q->display,&actual)&&actual==show);
    if(actual)STEP(ICON_PALETTE,h->set_actual_icon_palette(h->ctx,r,p,q->display,primary));
 }
 if(i!=15||!character(r,MARVEL_CHARACTER_PANEL_RESET_LOCK_CHARACTER,&d)||!cursor(r,p,&current))return false;
 STEP(LOCK,h->read_actual_locked(h->ctx,r,p,r->profile,d->catalog.rows[current],&p->current_selection_locked));
 if(!cursor(r,p,&current))return false;
 STEP(NAME_COLOR,h->apply_actual_selection_color(h->ctx,r,p,p->icons[current].main_icon,p->current_selection_locked));
 return true;
}
static bool update(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p)
{
 MarvelStage01ProductGlobalData*d=NULL;int n=-1;
 if(!read_host(r,p)||!character(r,MARVEL_CHARACTER_PANEL_RESET_UPDATE_CHARACTER,&d)||!cursor(r,p,&n))return false;
 p->selected_character=d->catalog.rows[n]; /* actual UI field only */
 if(!palette_one(r,p)||!cursor(r,p,&n)||!character(r,MARVEL_CHARACTER_PANEL_RESET_UPDATE_INFO_GETTER,&d)||
    d->catalog.rows[n]!=p->selected_character)return false;
 /* Actual source #1745 reads genuine same Save's available palettes
    and rank. Provider cannot claim a successful read absent exact #412. */
 const MarvelProductCharacterPanelResetOps*h=r->ops;
 STEP(UPDATE_INFO,h->update_actual_local_info(h->ctx,r,p,r->profile,p->selected_character,n));
 return icons(r,p);
}
static bool selecting_main(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p,bool*out)
{
 const MarvelProductMissionCharacterReceipt*c=r->reset->init->receipt;
 if(!out||!p->player||p->player!=c->player||!c->manager->source_player_lock||SDL_LockMutex(c->manager->source_player_lock))return false;
 bool ok=marvel_product_native_title_input_owns_process_row(c->title,c->manager,c->player)&&p->player->heroes[0].character_index==-1;
 /* Actual #1687 SlotUsed (#94) short-circuits negative CharacterIndex. */
 if(ok)*out=true;
 return SDL_UnlockMutex(c->manager->source_player_lock)==0&&ok;
}
static bool enter(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p,unsigned state)
{
 const MarvelProductCharacterPanelResetOps*h=r->ops;
 if(p->fsm_previous!=255||p->fsm_state!=state||state>1||!p->states[state])return false;
 STEP(FSM_ENTER,h->owns_actual_fsm_enter(h->ctx,r,p,p->states[state],state,0,0.0f));
 if(state==0){
    STEP(BUTTON_FLASH,h->set_actual_disable_button_flash(h->ctx,r,p,true));
    if(!visible(r,p,p->press_to_join,true)||!visible(r,p,p->select_group,false)||!visible(r,p,p->ok,false)||
       p->palette||p->panel_bg)return false;
    return adjust(r);
 }
 if(!p->player||!adjust(r)||!visible(r,p,p->press_to_join,false)||!visible(r,p,p->select_group,true))return false;
 /* #1751 original sets every actual shared SelectionItem.Disabled false;
    actual initial HeroInfo indices -1, no selected-item disable branch.
    The locked source animation and actual Save are not modified. */
 for(size_t i=0;;i++){
    size_t count=0;STEP(ITEM_COUNT,h->read_actual_item_count(h->ctx,r,p,&count)&&count==r->container->grid_count);
    if(i>=count)break;
    STEP(ITEM_ENABLED,h->set_actual_item_disabled(h->ctx,r,p,r->container->rows[i].item,false));
 }
 MarvelStage01ProductGlobalData*d=NULL;int current=-1;
 if(!character(r,MARVEL_CHARACTER_PANEL_RESET_ENTER_CHARACTER,&d)||!cursor(r,p,&current)||!d->catalog.rows[current]||
    !visible(r,p,p->selection,true)||!visible(r,p,p->ok,false)||!visible(r,p,p->hero_name,true))return false;
 bool main=false;
 if(!selecting_main(r,p,&main)||!visible(r,p,p->main_selection,main)||
    !selecting_main(r,p,&main)||!visible(r,p,p->secondary_selection,!main))return false;
 return update(r,p);
}
static bool reset_panel(MarvelProductCharacterPanelReset*r,MarvelProductCharacterPanelSource*p)
{
 const MarvelProductCharacterPanelResetOps*h=r->ops;
 if(!p||!p->initialized||p->mode||p->fsm_state!=255||p->player||p->state_count!=8||!p->tinted_flash)return false;
 p->current_selection_locked=false;p->last_update_score=-1;p->used_continue=false;p->is_in_boss_intro=false;
 STEP(FLASH,h->reset_actual_flash(h->ctx,r,p,p->tinted_flash));
 p->last_hero_update_bar=NULL;p->how_to_play_active=false;
 MarvelSourcePlayer*v=NULL,*in_game=NULL;
 if(!player(r,MARVEL_CHARACTER_PANEL_RESET_PLAYER_FIRST,p->index,&v))return false;
 p->player=v;
 if(!player(r,MARVEL_CHARACTER_PANEL_RESET_PLAYER_IN_GAME,p->index,&in_game)||v!=in_game)return false;
 unsigned next=0;
 if(in_game){
    if(!player(r,MARVEL_CHARACTER_PANEL_RESET_PLAYER_AGAIN,p->index,&v)||v!=in_game)return false;
    /* Actual #606 GetReadyHeroCount>=HeroLimit; real initial two
       CharacterIndex -1 so SlotUsed false independently for both. */
    if(!v||v->hero_limit!=2||v->heroes[0].character_index!=-1||v->heroes[1].character_index!=-1)return false;
    p->player=v;next=1;
 }
 /* Original #9757 SetState: previous255, current, Enter event0 dt0,
    then HasChanged; no Exit callback (not #9758 ChangeState). */
 p->fsm_previous=255;p->fsm_state=next;
 if(!enter(r,p,next))return false;
 p->fsm_has_changed=true;return true;
}
bool marvel_product_character_panel_reset_container(void*u,const MarvelProductCharacterResetOwner*z,const void*object)
{
 MarvelProductCharacterPanelReset*r=u;
 if(!source_scope(r)||z!=r->reset||object!=r->container||!r->max_set||r->active||r->occurrence||r->reset_count||
    !marvel_product_character_reset_owns_occurrence(z,MARVEL_CHARACTER_RESET_CONTAINER_RESET))return fail(r);
 const MarvelProductCharacterPanelResetOps*h=r->ops;r->container->how_to_play_active=false;
 r->occurrence=MARVEL_CHARACTER_PANEL_RESET_EDITOR;bool editor=true;bool ok=h->read_actual_editor(h->ctx,r,&editor)&&!editor;r->occurrence=0;
 if(!ok)return fail(r);
 for(unsigned i=0;i<4;i++){
    MarvelProductCharacterPanelSource*p=r->panels->panel+i;r->active=p;
    if(!reset_panel(r,p))return fail(r);
    p->disabled=false;r->adjusting=p;
    if(!enabled(r,p,i<r->container->max_player_allowed))return fail(r);
    r->adjusting=NULL;r->active=NULL;r->reset_count++;
 }
 r->reset_complete=true;return marvel_product_character_panel_reset_owns_container(r,z,object)||fail(r);
}
#undef STEP
bool marvel_product_character_panel_reset_owns_container(void*u,const MarvelProductCharacterResetOwner*z,const void*object)
{
 const MarvelProductCharacterPanelReset*r=u;
 return live(r)&&z==r->reset&&object==r->container&&r->max_set&&r->reset_complete&&!r->occurrence&&!r->active&&!r->adjusting&&
    r->reset_count==4&&r->adjust_count==5&&r->profile&&r->host==r->reset->init->receipt->player;
}

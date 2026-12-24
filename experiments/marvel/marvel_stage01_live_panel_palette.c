#include "marvel_stage01_live_panel_palette.h"
#include <string.h>
static bool fail(MarvelLivePanelPalette*p){if(p)p->failed=true;return false;}
static MarvelSourcePlayer *player(MarvelLivePanelPalette*p)
{
    if(!p||p->failed||!p->panel||p->panel->failed||!p->panel->players||
       !p->save||!p->save->live||p->save->failed||!p->panel->ops||!p->ops)return NULL;
    MarvelSourcePlayer *pl=marvel_source_player(p->panel->players,p->panel->participant);
    return pl&&pl->local&&pl->save==p->save->save.id&&pl->hero_limit==2&&!pl->started&&
       p->panel->players->catalog==p->palettes->catalog&&p->list_ops->owns_actual_save(p->list_ops->ctx,p->save)?pl:NULL;
}
static bool actual(MarvelLivePanelPalette*p,const MarvelSourcePanelRead*r,MarvelSourcePlayer**out)
{
    MarvelSourcePlayer*pl=player(p);MarvelSourcePanelRead a={0};MarvelSourceSelectionPanel*panel=p?p->panel:NULL;
    if(!pl||!r||!out||!panel->ops->read_actual_panel(panel->ops->ctx,panel->panel,&a)||
       a.panel!=panel->panel||a.container!=panel->container||a.participant!=pl->id||a.panel_index!=panel->panel_index||
       a.panel!=r->panel||a.container!=r->container||a.participant!=r->participant||a.panel_index!=r->panel_index||
       a.mode!=0||r->mode!=0||a.tick_visit!=r->tick_visit||a.cursor!=r->cursor||a.selection_control!=r->selection_control||
       a.state!=r->state||a.visible!=r->visible||a.scene_paused!=r->scene_paused||a.disable_input!=r->disable_input||
       a.multidash_focus!=r->multidash_focus||a.dlc_focus!=r->dlc_focus||a.popup_visible!=r->popup_visible)return false;
    *out=pl;return true;
}
bool marvel_live_panel_palette_prepare(MarvelLivePanelPalette*p,MarvelSourceSelectionPanel*panel,
    MarvelSourceSaveOwner*save,const MarvelSourcePaletteSettings*settings,const MarvelCharacterPaletteOwner*palettes,
    const MarvelSourcePaletteListOps*list,const MarvelLivePanelPaletteOps*ops)
{
    if(!p||p->ready||p->failed||!panel||!save||!settings||!settings->ready||!palettes||!list||!list->owns_actual_save||
       !list->read_vault_unlocked||!ops||!ops->owns_update_character_info||!ops->owns_change_palette||
       !ops->play_original_palette_sound||!ops->clear_showing_selection_animation||!ops->update_original_hero_icons||
       !ops->invoke_original_selection_change)return fail(p);
    p->panel=panel;p->save=save;p->settings=settings;p->palettes=palettes;p->list_ops=list;p->ops=ops;
    if(!player(p)||!marvel_character_palette_owner_complete(palettes))return fail(p);
    p->available_character=-1;p->ready=true;return true;
}
bool marvel_live_panel_palette_update(MarvelLivePanelPalette*p,const MarvelSourcePanelRead*r,unsigned slot,int32_t ci)
{
    MarvelSourcePlayer*pl;
    if(!p||!p->ready||slot>=2||!actual(p,r,&pl)||ci<0||(size_t)ci>=p->palettes->catalog->count||
       !p->ops->owns_update_character_info(p->ops->ctx,r,slot,ci))return fail(p);
    /* Real source clears existing list before querying Save. Sticky on
     * failed original visit, don't replay or use previous character list. */
    p->available=(MarvelSourcePaletteList){0};p->available_character=-1;
    if(!marvel_source_palette_get(p->settings,p->palettes,p->save,p->list_ops,ci,&p->available))return fail(p);
    p->available_slot=slot;p->available_character=ci;return true;
}
bool marvel_live_panel_palette_reset_candidate(MarvelLivePanelPalette*p,const MarvelSourcePanelRead*r,unsigned slot)
{
    MarvelSourcePlayer*pl;
    if(!p||!p->ready||slot>=2||!actual(p,r,&pl)||r->cursor<0||(size_t)r->cursor>=p->palettes->catalog->count||
       slot!=(marvel_source_player_character(p->panel->players,pl,0)?1u:0u)||
       !p->ops->owns_update_character_info(p->ops->ctx,r,slot,r->cursor))return fail(p);
    if(marvel_source_player_character(p->panel->players,pl,slot))return true; /* original valid selected slot early return */
    pl->heroes[slot].palette_index=1; /* original local candidate source field */
    return marvel_live_panel_palette_update(p,r,slot,r->cursor);
}
bool marvel_live_panel_palette_change(MarvelLivePanelPalette*p,const MarvelSourcePanelRead*r,unsigned slot,int delta)
{
    MarvelSourcePlayer*pl;
    if(!p||!p->ready||slot>=2||!actual(p,r,&pl)||!r->tick_visit||r->tick_visit<=p->last_change||
       r->state!=1||!r->visible||r->scene_paused||r->disable_input||r->multidash_focus||r->dlc_focus||r->popup_visible||
       slot!=(marvel_source_player_character(p->panel->players,pl,0)?1u:0u)||
       slot!=p->available_slot||r->cursor<0||(size_t)r->cursor>=p->palettes->catalog->count||r->cursor!=p->available_character||
       !p->available.character||p->available.character!=p->palettes->catalog->rows[r->cursor]||
       !p->ops->owns_change_palette(p->ops->ctx,r,slot,delta))return fail(p);
    p->last_change=r->tick_visit;
    int32_t next;bool changed;
    if(!marvel_source_palette_next(&p->available,pl->heroes[slot].palette_index,delta,&next,&changed))return fail(p);
    if(!changed)return true;
    if(!p->ops->play_original_palette_sound(p->ops->ctx,r))return fail(p);
    pl->heroes[slot].palette_index=next;
    if(!p->ops->clear_showing_selection_animation(p->ops->ctx,r)||
       !p->ops->update_original_hero_icons(p->ops->ctx,r)||
       !p->ops->invoke_original_selection_change(p->ops->ctx,r,r->panel_index))return fail(p);
    return true;
}

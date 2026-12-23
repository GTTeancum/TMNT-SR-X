#include "marvel_stage01_source_selection_panel.h"
#include <limits.h>
#include <math.h>
#include <string.h>
static bool fail(MarvelSourceSelectionPanel *p){if(p)p->failed=true;return false;}
static bool read(MarvelSourceSelectionPanel *p,MarvelSourcePanelRead *r)
{
    return p&&p->ops->read_actual_panel(p->ops->ctx,p->panel,r)&&r->panel==p->panel&&
        r->container==p->container&&r->participant==p->participant&&r->panel_index==p->panel_index&&
        r->selection_control&&r->mode==0;
}
static MarvelSourcePlayer *player(MarvelSourceSelectionPanel *p)
{return marvel_source_player(p->players,p->participant);}
static bool effect(MarvelSourceSelectionPanel *p,const MarvelSourcePanelRead *r,MarvelSourcePanelEffect e,int32_t arg,unsigned slot)
{return p->ops->effect(p->ops->ctx,r,e,arg,slot);}
static bool owns(void *v,const MarvelStage01SelectionPanelVisit *r)
{
    MarvelSourceSelectionPanel *p=v;MarvelSourcePlayer *pl=player(p);
    return p->confirming&&pl&&r->input_visit==p->active_visit&&r->panel==p->panel&&r->container==p->container&&
        r->participant==p->participant&&r->controller==pl->controller&&r->panel_index==p->panel_index&&
        r->cursor_character_index==p->active.cursor&&r->confirm_callback_present==p->active.confirm_callback&&
        r->confirm_blocked==p->active.confirm_blocked;
}
static bool char_read(void *v,int32_t index,MarvelSceneIdentity *id,bool *available)
{
    MarvelSourceSelectionPanel *p=v;
    if(!p->confirming||index<0||(size_t)index>=p->players->catalog->count||
        !p->ops->read_available(p->ops->ctx,p->active.selection_control,index,available))return false;
    *id=p->players->catalog->rows[index]->character_info;return true;
}
static bool select_character(MarvelSourceSelectionPanel *p,unsigned slot,int32_t index)
{
    MarvelSourcePlayer *pl=player(p);MarvelSourcePanelRead r=p->active;
    if(!pl||slot>1||index<0||(size_t)index>=p->players->catalog->count||
        !marvel_source_hero_set_character(p->players,pl,slot,index)||
        !effect(p,&r,MARVEL_PANEL_RUMBLE_SELECTION,index,slot)||
        !effect(p,&r,MARVEL_PANEL_UPDATE_HERO_ICONS,index,slot)||
        !effect(p,&r,MARVEL_PANEL_PLAY_SELECT_ANIM,index,slot)||
        !effect(p,&r,MARVEL_PANEL_UPDATE_CHARACTER_INFO,index,slot)||
        !effect(p,&r,MARVEL_PANEL_PLAY_SELECT_SOUND,index,slot))return false;
    if(slot==0){
        bool changed;
        if(!p->ops->move(p->ops->ctx,r.selection_control,1,0,false,&changed)||!read(p,&r))return false;
        if(r.cursor==index&&(!p->ops->move(p->ops->ctx,r.selection_control,0,1,false,&changed)||!read(p,&r)))return false;
        if(!effect(p,&r,MARVEL_PANEL_UPDATE_CHARACTER_SELECTION,r.cursor,slot)||
            !p->ops->change_state(p->ops->ctx,p->panel,1))return false;
    }else{
        if(!(pl->started?marvel_source_player_start_level(p->players,pl):marvel_source_player_start_game(p->players,pl))||
            !p->ops->change_state(p->ops->ctx,p->panel,3))return false;
    }
    return true;
}
static bool confirm(void *v,uint64_t container,unsigned panel,unsigned slot)
{
    MarvelSourceSelectionPanel *p=v;MarvelSourcePanelRead r=p->active;MarvelSourcePlayer *pl=player(p);
    int32_t selected=r.cursor;
    if(!p->confirming||!pl||container!=p->container||panel!=p->panel_index||slot>1||selected<0||selected>UINT8_MAX||panel>UINT8_MAX||
        !p->ops->begin_packet14(p->ops->ctx,container,(uint8_t)panel,(uint8_t)selected,(uint8_t)slot)||
        !select_character(p,slot,selected)||!read(p,&r))return false;
    /* #2118: only restore selected cursor if it differs and current
     * SelectingMainHero equals (slot==0); otherwise preserve the movement. */
    bool selecting_main=marvel_source_player_character(p->players,pl,0)==NULL;
    if(r.cursor!=selected&&selecting_main==(slot==0)&&
        (!p->ops->set_cursor(p->ops->ctx,r.selection_control,selected)||!effect(p,&r,MARVEL_PANEL_QUEUE_CHANGED,selected,slot)||!read(p,&r)))return false;
    if(!p->ops->finish_packet14(p->ops->ctx,container,(uint8_t)r.cursor)||
        !effect(p,&r,MARVEL_PANEL_PLAY_CONFIRM_SOUND,selected,slot))return false;
    return true;
}
static bool started(void *v,uint64_t id,bool *out)
{
    MarvelSourceSelectionPanel *p=v;MarvelSourcePlayer *pl=player(p);
    if(!pl||pl->id!=id||!out)return false;
    *out=pl->started;return true;
}
bool marvel_source_panel_bind(MarvelSourceSelectionPanel *p,MarvelSourcePlayerManager *m,const MarvelSourceMenuCatalog *menu,
    const MarvelSourceMenuInputOps *input,const MarvelSourcePanelOps *ops,uint64_t panel,uint64_t container,unsigned index,uint64_t participant)
{
    if(!p||p->panel||!m||!menu||!menu->source.size||!input||!ops||!ops->read_actual_panel||!ops->read_available||
        !ops->effect||!ops->read_menu_move||!ops->move||!ops->set_cursor||!ops->change_state||
        !ops->begin_packet14||!ops->finish_packet14||!panel||!container||index>=4)return false;
    MarvelSourcePlayer *pl=marvel_source_player(m,participant);
    if(!pl||!pl->local||pl->player_id!=index)return false;
    *p=(MarvelSourceSelectionPanel){.players=m,.menu=menu,.input=input,.ops=ops,.panel=panel,.container=container,.participant=participant,.panel_index=index};
    MarvelSourcePanelRead r;
    if(!read(p,&r)||r.state!=1)return fail(p);
    p->gates=(MarvelStage01SourceSelectionOps){p,owns,char_read,confirm,started};
    p->gate=(MarvelStage01SourceSelectionGate){.roster=&m->selected,.ops=&p->gates};return true;
}
static bool input(MarvelSourceSelectionPanel *p,uint64_t controller,const char *name,uint64_t visit,bool *hit)
{
    MarvelSourceMenuButtonSample s;
    return marvel_source_menu_just_triggered(p->menu,p->input,controller,name,&s,hit)&&s.visit==visit;
}
bool marvel_source_panel_tick(MarvelSourceSelectionPanel *p,uint64_t visit)
{
    MarvelSourcePanelRead r;MarvelSourcePlayer *pl=p?player(p):NULL;
    if(!pl||p->failed||!visit||visit<=p->last_tick||!read(p,&r)||r.tick_visit!=visit)return fail(p);
    p->last_tick=visit;
    if(r.state!=1||r.scene_paused||r.multidash_focus||r.disable_input||r.dlc_focus||r.popup_visible||!r.visible)return true;
    bool hit;
    const unsigned slot=marvel_source_player_character(p->players,pl,0)?1:0;
    if(!input(p,pl->controller,"MenuActionLB",visit,&hit))return fail(p);
    if(hit){if(!effect(p,&r,MARVEL_PANEL_CHANGE_PALETTE,-1,slot))return fail(p);}
    else{
        if(!input(p,pl->controller,"MenuActionRB",visit,&hit))return fail(p);
        if(hit&&!effect(p,&r,MARVEL_PANEL_CHANGE_PALETTE,1,slot))return fail(p);
    }
    float x,y;
    if(!p->ops->read_menu_move(p->ops->ctx,pl->controller,visit,&x,&y)||!isfinite(x)||!isfinite(y))return fail(p);
    bool changed=false;
    if(x>0||x<0||y>0||y<0){
        /* PressedRight > Left > Up > Down, sign only, exact source order. */
        if(!p->ops->move(p->ops->ctx,r.selection_control,x>0?1:x<0?-1:0,x?0:y>0?-1:1,true,&changed)||!read(p,&r))return fail(p);
    }
    if(changed){
        if(!effect(p,&r,MARVEL_PANEL_UPDATE_CHARACTER_SELECTION,r.cursor,slot))return fail(p);
        if(r.selection_change_callback&&(!effect(p,&r,MARVEL_PANEL_CURSOR_CHANGED_CALLBACK,r.cursor,slot)||
            !effect(p,&r,MARVEL_PANEL_PLAY_CURSOR_SOUND,r.cursor,slot)))return fail(p);
    }
    if(!input(p,pl->controller,"MenuAccept",visit,&hit))return fail(p);
    if(hit){
        if(!r.confirm_callback||r.confirm_blocked)return true;
        p->active=r;p->active_visit=visit;p->confirming=true;
        MarvelStage01SelectionPanelVisit v={visit,p->panel,p->container,pl->controller,p->participant,
            p->panel_index,slot,r.cursor,pl->local,slot==0,r.confirm_callback,r.confirm_blocked,true,true};
        bool ok=marvel_stage01_source_selection_confirm(&p->gate,&v);
        p->confirming=false;
        if(!ok||!read(p,&r)||!effect(p,&r,MARVEL_PANEL_UPDATE_ENABLED,r.cursor,slot))return fail(p);
        return true;
    }
    if(!input(p,pl->controller,"MenuCancel",visit,&hit))return fail(p);
    if(hit&&!effect(p,&r,MARVEL_PANEL_CANCEL,r.cursor,slot))return fail(p);
    return true;
}
bool marvel_source_panel_ready(const MarvelSourceSelectionPanel *p)
{
    MarvelSourcePlayer *pl=p?marvel_source_player(p->players,p->participant):NULL;
    return pl&&!p->failed&&marvel_stage01_source_selection_ready(&p->gate,p->participant,pl->controller);
}

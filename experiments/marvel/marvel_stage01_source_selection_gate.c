#include "marvel_stage01_source_selection_gate.h"
static bool fail(MarvelStage01SourceSelectionGate *g){if(g)g->failed=true;return false;}
static bool retained_slot(const MarvelStage01SourceSelectionGate *g,const MarvelStage01RosterShape *shape,
    unsigned slot,MarvelSceneIdentity *hero,MarvelSceneIdentity *character,int32_t *index,int32_t *palette)
{
    MarvelStage01RosterSlot r;
    MarvelStage01SelectedCharacter c;
    if(!marvel_stage01_read_retained_hero_slot(g->roster,shape,slot,&r)||!r.slot_used||
        r.character_index<0||r.palette_index<0||
        !g->roster->read_fixed_character_info(g->roster->ctx,&r,&c)||
        c.hero_info!=r.hero_info||c.character_index!=r.character_index||!c.character_info||
        !g->roster->retains_roster(g->roster->ctx,shape))return false;
    *hero=r.hero_info;*character=c.character_info;*index=r.character_index;*palette=r.palette_index;return true;
}
bool marvel_stage01_source_selection_confirm(MarvelStage01SourceSelectionGate *g,const MarvelStage01SelectionPanelVisit *v)
{
    if(!g||!g->roster||!g->ops||!v||g->failed||g->ready||!v->input_visit||v->input_visit<=g->last_input_visit||
        !v->panel||!v->container||!v->controller||!v->participant||v->hero_slot>1||
        v->selecting_main!=(v->hero_slot==0)||!v->local_player||!v->confirm_callback_present||v->confirm_blocked||
        !v->menu_accept_reached||!v->menu_accept_just_triggered||v->cursor_character_index<0||
        !g->ops->owns_actual_confirm_visit||!g->ops->read_character||!g->ops->visit_confirm_character||
        !g->ops->read_panel_started_game||!g->roster->read_roster_shape||!g->roster->read_fixed_character_info||
        !g->roster->retains_roster||!g->ops->owns_actual_confirm_visit(g->ops->ctx,v))return fail(g);
    if(g->participant&&(g->participant!=v->participant||g->controller!=v->controller))return fail(g);
    MarvelSceneIdentity expected;bool available;
    if(!g->ops->read_character(g->ops->ctx,v->cursor_character_index,&expected,&available)||!available||!expected)return fail(g);
    MarvelStage01RosterShape before;
    if(!g->roster->read_roster_shape(g->roster->ctx,v->participant,&before)||
        before.participant!=v->participant||before.hero_count!=2||before.hero_limit!=2||
        !g->roster->retains_roster(g->roster->ctx,&before))return fail(g);
    /* The normal source first slot establishes the current hero before
     * second slot selects. No fixed recommended/default character. */
    if(v->hero_slot==1&&!g->confirmed[0])return fail(g);
    g->last_input_visit=v->input_visit;g->participant=v->participant;g->controller=v->controller;
    if(!g->ops->visit_confirm_character(g->ops->ctx,v->container,v->panel_index,v->hero_slot)||
        !g->roster->retains_roster(g->roster->ctx,&before))return fail(g);
    const unsigned i=v->hero_slot;
    if(!retained_slot(g,&before,i,g->hero+i,g->character+i,g->selection+i,g->palette+i)||
        g->character[i]!=expected||g->selection[i]!=v->cursor_character_index)return fail(g);
    g->confirmed[i]=true;
    bool started;
    if(!g->ops->read_panel_started_game(g->ops->ctx,g->participant,&started))return fail(g);
    if(i==1&&!started)return fail(g);
    g->ready=i==1&&started;
    return true;
}
bool marvel_stage01_source_selection_ready(const MarvelStage01SourceSelectionGate *g,uint64_t participant,uint64_t controller)
{
    if(!g||g->failed||!g->ready||g->participant!=participant||g->controller!=controller||
        !g->confirmed[0]||!g->confirmed[1])return false;
    MarvelStage01RosterShape shape;bool started;
    if(!g->roster->read_roster_shape(g->roster->ctx,participant,&shape)||shape.participant!=participant||
        shape.hero_count!=2||shape.hero_limit!=2||!g->ops->read_panel_started_game(g->ops->ctx,participant,&started)||!started)return false;
    for(unsigned i=0;i<2;++i) {
        MarvelSceneIdentity h,c;int32_t selected,palette;
        if(!retained_slot(g,&shape,i,&h,&c,&selected,&palette)||h!=g->hero[i]||c!=g->character[i]||
            selected!=g->selection[i]||palette!=g->palette[i])return false;
    }
    return true;
}

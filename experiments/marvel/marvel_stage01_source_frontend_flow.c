#include "marvel_stage01_source_frontend_flow.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelFrontendFlow *f){if(f)f->failed=true;return false;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&a.data&&b.data&&!memcmp(a.data,b.data,a.size);}
static MarvelNativeMenuControl *by_name(MarvelNativeMenuTree *t,const char *name)
{
    if(!t||!t->live||t->failed)return NULL;
    MarvelNativeMenuControl *found=NULL;
    for(size_t i=0;i<t->count;++i)if(marvel_cooked_string_equals(t->node[i].source->base.name,name)){
        if(found)return NULL;
        found=t->node+i;
    }
    return found;
}
static bool visibility(MarvelFrontendFlow *f,const char *name,bool visible)
{
    MarvelNativeMenuControl *c=by_name(f->tree,name);
    if(!c||!f->ops->set_visibility||!f->ops->set_visibility(f->ops->ctx,c,visible))return false;
    c->visible=visible;return true;
}
static bool current(MarvelFrontendFlow *f,MarvelNYNativeContextKind kind)
{
    MarvelNYNativeCurrentContext n={0};
    return f&&!f->failed&&f->contexts&&f->contexts->ops&&f->contexts->ops->read_active&&f->current.kind==kind&&
        f->contexts->ops->read_active(f->contexts->ops->ctx,&n)&&n.actual_context==f->current.actual_context&&n.kind==kind;
}
static bool new_visit(MarvelFrontendFlow *f,uint64_t visit)
{if(!f||f->failed||!visit||visit<=f->visit)return false;f->visit=visit;return true;}
static bool action(MarvelFrontendFlow *f,const char *key,bool *out)
{
    MarvelSourceMenuButtonSample sample;
    return f->input&&marvel_source_menu_just_triggered(f->menu,f->input,f->controller,key,&sample,out)&&sample.visit==f->visit;
}
static bool request(MarvelFrontendFlow *f,MarvelNYNativeContextKind target,bool fade_music)
{
    f->requested=(MarvelNYNativeFrontendSwitch){.target=target,.source_context=f->current.actual_context,.source_visit=f->visit,
        .duration=1,.rgba={0,0,0,255},.transition_flag=false,.fade_out_music=fade_music};
    f->request_live=true;
    if(!marvel_ny_native_context_request_frontend(f->contexts,&f->requested,&f->requested_ticket)||!f->requested_ticket)return fail(f);
    return true;
}
bool marvel_frontend_flow_owns_switch(void *ctx,const MarvelNYNativeCurrentContext *old,const MarvelNYNativeFrontendSwitch *s,MarvelStage01Id ticket)
{
    MarvelFrontendFlow *f=ctx;
    return f&&!f->failed&&f->request_live&&old&&s&&old->actual_context==f->current.actual_context&&old->kind==f->current.kind&&
        s->source_context==f->requested.source_context&&s->source_visit==f->requested.source_visit&&s->target==f->requested.target&&
        s->duration==f->requested.duration&&!memcmp(s->rgba,f->requested.rgba,4)&&s->transition_flag==f->requested.transition_flag&&
        s->fade_out_music==f->requested.fade_out_music&&(!ticket||ticket==f->requested_ticket);
}
bool marvel_frontend_flow_main_enter(MarvelFrontendFlow *f,uint64_t context,MarvelNativeMenuTree *tree)
{
    if(!f||f->failed||!context||!tree||!tree->live||!f->ops||!f->players||!f->contexts||
        !f->ops->add_text_selection_item||!f->ops->set_selection||!f->ops->ensure_menu_music||
        !marvel_cooked_string_equals(tree->typed->key,"Menu\\Project\\MainMenu"))return fail(f);
    f->current=(MarvelNYNativeCurrentContext){MARVEL_NY_NATIVE_MAIN_MENU,context};f->tree=tree;
    MarvelNativeMenuControl *m=by_name(tree,"MainMenuSelection"),*s=by_name(tree,"StoryMenuSelection");
    if(!m||!s)return fail(f);
    f->main_selection=m->id;f->story_selection=s->id;
    /* #1838 original enum MainMenuItems and StoryMenuItems, LocID=mnu+enum name. */
    const char *main[]={"mnuStory","mnuArcade","mnuExtras","mnuOptions","mnuHowToPlay","mnuExit"};
    const char *story[]={"mnuContinue","mnuNewGame"};
    for(unsigned i=0;i<6;++i)if(!f->ops->add_text_selection_item(f->ops->ctx,m->id,main[i],i,i==2))return fail(f);
    for(unsigned i=0;i<2;++i)if(!f->ops->add_text_selection_item(f->ops->ctx,s->id,story[i],i,false))return fail(f);
    f->main_items_initialized=true;f->main_state=MARVEL_MAIN_TITLE;
    if(!visibility(f,"TitleScreen",true)||!visibility(f,"MainMenuGroup",false)||!visibility(f,"RightPanel",false)||
        !visibility(f,"PressAnyButton",true)||!f->ops->ensure_menu_music(f->ops->ctx,"PressAnyButtonMusic"))return fail(f);
    return true;
}
static bool go_main(MarvelFrontendFlow *f)
{
    if(!f->ops->request_main_fade||!f->ops->read_main_fade_state||
        !f->ops->update_main_notifications(f->ops->ctx,f->current.actual_context)||
        !f->ops->request_main_fade(f->ops->ctx,true,.5f))return false;
    f->main_state=MARVEL_MAIN_FADE_TO_SECTION;f->transition_timer=0;f->fade_in_requested=false;return true;
}
static bool fade_main(MarvelFrontendFlow *f,float dt)
{
    unsigned state;
    if(!f->ops->read_main_fade_state(f->ops->ctx,&state))return false;
    if(!f->fade_in_requested){
        f->transition_timer+=dt;
        /* Source StateFadeToSection #1868 prompt .048 cadence for .24s. */
        bool flash=fmodf(f->transition_timer,.048f)<.024f&&f->transition_timer<.24f;
        if(!visibility(f,"PressAnyButton",flash))return false;
        if(state!=1)return true; /* actual source opaque fade state */
        if(!visibility(f,"TitleScreen",false)||!visibility(f,"MainMenuGroup",true)||
            !f->ops->request_main_fade(f->ops->ctx,false,.5f))return false;
        f->fade_in_requested=true;return true;
    }
    if(state!=0)return true;
    f->main_state=MARVEL_MAIN_MENU;f->main_index=0;
    return f->ops->ensure_menu_music(f->ops->ctx,"MainMenuMusic")&&
        f->ops->set_focus(f->ops->ctx,f->current.actual_context,f->main_selection)&&
        f->ops->set_selection(f->ops->ctx,f->main_selection,f->main_index)&&
        f->ops->update_main_description(f->ops->ctx,f->current.actual_context,f->main_index,false)&&
        f->ops->update_main_notifications(f->ops->ctx,f->current.actual_context);
}
bool marvel_frontend_flow_title_tick(MarvelFrontendFlow *f,uint64_t visit,float dt)
{
    if(!current(f,MARVEL_NY_NATIVE_MAIN_MENU)||!new_visit(f,visit)||!isfinite(dt)||dt<0||
        !f->ops->read_title_press||!f->ops->prepare_title_join||!f->ops->controller_ready||!f->ops->play_menu_sound)return fail(f);
    if(f->main_state==MARVEL_MAIN_WAIT_SAVE){
        bool loaded=false,eula=false;
        if(!f->ops->controller_ready(f->ops->ctx,f->controller,f->save,&loaded,&eula))return fail(f);
        if(!loaded)return true;
        if(!eula){
            if(!f->eula_prompt){
                if(!f->ops->show_eula_prompt||!f->ops->show_eula_prompt(f->ops->ctx,f->current.actual_context,f->controller,
                    "eulaTitle","eulaMessage","mnuAccept","mnuRefuse",&f->popup)||!f->popup)return fail(f);
                f->eula_prompt=true;
            }
            /* Actual prompt navigates normal source input. Legal consent
             * is not inferred from a diagnostic button edge. */
            bool accepted;
            float x,y;
            if(!f->ops->read_menu_direction||!f->ops->read_menu_direction(f->ops->ctx,f->controller,visit,&x,&y)||
                !isfinite(x)||!isfinite(y)||!f->ops->popup_move||
                ((x||y)&&!f->ops->popup_move(f->ops->ctx,f->popup,x,y))||!action(f,"MenuAccept",&accepted))return fail(f);
            if(accepted){
                unsigned choice;bool consent=false;
                if(!f->ops->read_popup_cursor||!f->ops->read_popup_cursor(f->ops->ctx,f->popup,&choice)||choice>1)return fail(f);
                if(choice!=0)return true; /* refusal/exit belongs actual source owner, no synthetic agreement */
                if(!f->ops->user_eula_consent||!f->ops->user_eula_consent(f->ops->ctx,f->popup,visit,&consent))return fail(f);
                if(!consent)return true;
                if(!f->ops->write_eula_accepted||!f->ops->write_eula_accepted(f->ops->ctx,f->save)||
                    !f->ops->finish_popup_choice||!f->ops->finish_popup_choice(f->ops->ctx,f->popup,choice))return fail(f);
                f->eula_prompt=false;return go_main(f)||fail(f);
            }
            return true;
        }
        return go_main(f)||fail(f);
    }
    if(f->main_state==MARVEL_MAIN_FADE_TO_SECTION)return fade_main(f,dt)||fail(f);
    if(f->main_state!=MARVEL_MAIN_TITLE)return fail(f);
    MarvelFrontendTitlePress r={0};
    if(!f->ops->read_title_press(f->ops->ctx,f->current.actual_context,visit,&r)||r.visit!=visit)return fail(f);
    if(!r.pressed)return true;
    unsigned player_id;uint64_t controller,save;MarvelSourcePlayer *p=NULL;
    /* Original #1869 RemoveAllPlayers then local AddPlayer from actual
     * SomeonePressedSomething type; product precursor owns actual reset,
     * device/controller/save registry. No selected hero on title input. */
    if(!r.attachment_generation||!f->ops->prepare_title_join(f->ops->ctx,&r,&player_id,&controller,&save)||
        !f->ops->add_actual_title_player||!f->ops->set_title_controller||
        !f->ops->add_actual_title_player(f->ops->ctx,visit,player_id,controller,save,&p)||!p||
        !f->ops->set_title_controller(f->ops->ctx,f->current.actual_context,p))return fail(f);
    f->participant=p->id;f->controller=controller;f->save=save;f->main_state=MARVEL_MAIN_WAIT_SAVE;
    if(!f->ops->play_menu_sound(f->ops->ctx,"PressAnyButtonSound"))return fail(f);
    return true;
}
static bool main_cursor(MarvelFrontendFlow *f,bool story,float y)
{
    if(y==0)return true;
    bool progress;MarvelCookedBytes last;
    unsigned *i=story?&f->story_index:&f->main_index,max=story?2:6;
    if(story&&(!f->ops->read_host_save(f->ops->ctx,f->save,&progress,&last)))return false;
    unsigned next=y>0?(*i+max-1)%max:(*i+1)%max;
    if(story&&!progress&&next==0)next=1;
    if(next==*i)return true;
    *i=next;
    return f->ops->set_selection(f->ops->ctx,story?f->story_selection:f->main_selection,next)&&
        f->ops->update_main_description(f->ops->ctx,f->current.actual_context,next,story)&&
        f->ops->play_menu_sound(f->ops->ctx,"MenuMoveCursorSound");
}
bool marvel_frontend_flow_main_tick(MarvelFrontendFlow *f,uint64_t visit,float dt)
{
    if(!current(f,MARVEL_NY_NATIVE_MAIN_MENU)||!new_visit(f,visit)||!isfinite(dt)||dt<0||!f->controller||
        !f->ops->read_context_input_enabled||!f->ops->read_menu_direction||!f->ops->read_host_save||
        !f->ops->set_story_game_mode||!f->ops->clear_current_stage||!f->ops->show_prologue_prompt||
        !f->ops->read_popup_cursor||!f->ops->popup_move||!f->ops->finish_popup_choice)return fail(f);
    if(f->request_live)return true;
    if(f->main_state==MARVEL_MAIN_SLIDE){
        f->transition_timer-=dt;if(f->transition_timer>0)return true;
        f->main_state=MARVEL_MAIN_STORY;bool progress;MarvelCookedBytes last;
        if(!f->ops->read_host_save(f->ops->ctx,f->save,&progress,&last))return fail(f);
        f->story_index=progress?0:1;
        if(!f->ops->set_focus(f->ops->ctx,f->current.actual_context,f->story_selection)||
            !f->ops->set_selection(f->ops->ctx,f->story_selection,f->story_index)||
            !f->ops->update_main_description(f->ops->ctx,f->current.actual_context,f->story_index,true))return fail(f);
        return true;
    }
    bool enabled,accepted;
    if(!f->ops->read_context_input_enabled(f->ops->ctx,f->current.actual_context,&enabled))return fail(f);
    if(!enabled&&f->main_state!=MARVEL_MAIN_POPUP)return true;
    float x,y;
    if(!f->ops->read_menu_direction(f->ops->ctx,f->controller,visit,&x,&y)||!isfinite(x)||!isfinite(y))return fail(f);
    if(f->main_state==MARVEL_MAIN_POPUP){
        if((x||y)&&!f->ops->popup_move(f->ops->ctx,f->popup,x,y))return fail(f);
        if(!action(f,"MenuAccept",&accepted))return fail(f);
        if(!accepted)return true;
        unsigned choice;
        if(!f->ops->read_popup_cursor(f->ops->ctx,f->popup,&choice)||choice>1)return fail(f);
        /* Legitimate explicit No row1 only for scoped Stage01. Yes source
         * prologue branch remains unavailable, never redirected to Stage01. */
        if(choice!=1)return false;
        if(!f->ops->finish_popup_choice(f->ops->ctx,f->popup,choice)||!f->ops->set_story_game_mode(f->ops->ctx)||
            !f->ops->clear_current_stage(f->ops->ctx)||!request(f,MARVEL_NY_NATIVE_MISSION_SELECT,true))return fail(f);
        return true;
    }
    if(f->main_state!=MARVEL_MAIN_MENU&&f->main_state!=MARVEL_MAIN_STORY)return fail(f);
    if(!main_cursor(f,f->main_state==MARVEL_MAIN_STORY,y)||!action(f,"MenuAccept",&accepted))return fail(f);
    if(!accepted)return true;
    if(f->main_state==MARVEL_MAIN_MENU){
        /* #1849 MainMenu Story index0 opens source right panel #1843 state9
         * for .3s; other original sections outside this Stage01 scope. */
        if(f->main_index!=0)return false;
        if(!visibility(f,"RightPanel",true)||!visibility(f,"StoryMenuGroup",true)||!visibility(f,"ExtrasGroup",false)||
            !visibility(f,"OptionsGroup",false)||!f->ops->play_menu_sound(f->ops->ctx,"MenuConfirmSound"))return fail(f);
        f->main_state=MARVEL_MAIN_SLIDE;f->transition_timer=.3f;return true;
    }
    bool progress;MarvelCookedBytes last;
    if(!f->ops->read_host_save(f->ops->ctx,f->save,&progress,&last))return fail(f);
    if(!progress){
        if(!f->ops->show_prologue_prompt(f->ops->ctx,f->current.actual_context,f->controller,"mnuDoPrologue","mnuYes","mnuNo",&f->popup)||!f->popup)return fail(f);
        f->main_state=MARVEL_MAIN_POPUP;return true;
    }
    if(f->story_index!=0)return false; /* source NewGame reset-confirm not covered */
    if(!f->ops->set_story_game_mode(f->ops->ctx)||!request(f,MARVEL_NY_NATIVE_MISSION_SELECT,true)||
        !f->ops->play_menu_sound(f->ops->ctx,"MenuConfirmSound"))return fail(f);
    return true;
}
static size_t stage_index(MarvelFrontendFlow *f,MarvelCookedBytes name)
{
    for(size_t i=0;i<f->item_count;++i)if(same(name,f->items[i].stage->occurrence.row.name))return i;
    return SIZE_MAX;
}
static bool next_contains(const MarvelFrontendMissionItem *a,const MarvelFrontendMissionItem *b)
{
    MarvelCookedBytes list=a->stage->occurrence.row.next_stages,key=b->stage->occurrence.row.name;
    for(size_t i=0;i<list.size;){
        size_t start=i;while(i<list.size&&list.data[i]!=',')++i;
        if(same((MarvelCookedBytes){list.data+start,i-start},key))return true;
        if(i<list.size)++i;
    }
    return false;
}
static bool mission_update_info(MarvelFrontendFlow *f)
{
    /* #1899 clears selection of every actual dictionary entry first. */
    for(size_t j=0;j<f->item_count;++j)
        if(!f->ops->set_mission_item_selected(f->ops->ctx,f->items+j,false))return false;
    return f->ops->set_mission_item_selected(f->ops->ctx,f->items+f->selected,true)&&
        f->ops->update_mission_stage_info(f->ops->ctx,f->current.actual_context,f->items+f->selected);
}
static size_t mission_direction(const MarvelFrontendFlow *f,float x,float y)
{
    const MarvelFrontendMissionItem *from=f->items+f->selected;
    float n=sqrtf(x*x+y*y);if(!(n>0))return SIZE_MAX;x/=n;y=-y/n;
    float limit=0;
    for(size_t i=0;i<f->item_count;++i){
        const MarvelFrontendMissionItem *to=f->items+i;
        if(next_contains(from,to)||next_contains(to,from)){
            float dx=to->x-from->x,dy=to->y-from->y,dz=to->z-from->z;
            limit=fmaxf(limit,sqrtf(dx*dx+dy*dy+dz*dz));
        }
    }
    limit+=5.f;
    float best=.5f;size_t found=SIZE_MAX;
    for(size_t i=0;i<f->item_count;++i){
        const MarvelFrontendMissionItem *to=f->items+i;
        if(i==f->selected||to->locked)continue;
        float dx=to->x-from->x,dy=to->y-from->y,len=sqrtf(dx*dx+dy*dy);
        if(!(len>0)||len>limit)continue;
        float dot=dx/len*x+dy/len*y;
        if(dot>best){best=dot;found=i;}
    }
    return found;
}
bool marvel_frontend_flow_mission_enter(MarvelFrontendFlow *f,uint64_t context,MarvelNativeMenuTree *tree,MarvelCookedBytes first)
{
    if(!f||f->failed||!f->request_live||f->requested.target!=MARVEL_NY_NATIVE_MISSION_SELECT||!context||
        !tree||!tree->live||!f->stages||!f->stages->live||!f->ops->read_original_stage_lock||
        !f->ops->construct_mission_item||!f->ops->set_mission_item_selected||!f->ops->update_mission_stage_info||
        !marvel_cooked_string_equals(tree->typed->key,"Menu\\Project\\MissionSelect"))return fail(f);
    f->current=(MarvelNYNativeCurrentContext){MARVEL_NY_NATIVE_MISSION_SELECT,context};
    f->tree=tree;f->request_live=false;f->item_count=0;f->mission_move_remaining=0;
    MarvelNativeMenuControl *map=by_name(tree,"Stages");if(!map)return fail(f);
    /* #1882 Reset forwards actual StageList registry order, only real
     * stage name matching authored AnimatedObjectControl child. */
    for(size_t i=0;i<f->stages->count;++i){
        const MarvelStageDataObject *s=marvel_stage_data_catalog_at(f->stages,i);
        if(!s)return fail(f);
        MarvelNativeMenuControl *node=NULL;
        for(size_t k=0;k<tree->count;++k)if(tree->node[k].parent==map->id&&same(tree->node[k].source->base.name,s->occurrence.row.name))node=tree->node+k;
        if(!node)continue;
        if(f->item_count>=sizeof f->items/sizeof *f->items||
            !marvel_cooked_string_equals(node->source->base.reader_name,"ParisSerializer.AnimatedObjectControlReadWriter"))return fail(f);
        MarvelFrontendMissionItem *it=f->items+f->item_count++;
        *it=(MarvelFrontendMissionItem){.stage=s,.control=node->id,.x=node->x,.y=node->y,.z=node->z,.live=true};
        if(!f->ops->construct_mission_item(f->ops->ctx,s,node,&it->item)||!it->item||
            !f->ops->read_original_stage_lock(f->ops->ctx,f->save,s,&it->locked))return fail(f);
    }
    bool progress;MarvelCookedBytes last;
    if(!f->ops->read_host_save(f->ops->ctx,f->save,&progress,&last))return fail(f);
    size_t i=stage_index(f,last.size?last:first);
    /* #1898 takes PreviousStages[0] while locked if available.
     * Keep exact StageData dictionary insertion order; reject cycles. */
    if(i==SIZE_MAX)return fail(f);
    for(size_t hop=0;f->items[i].locked;++hop){
        size_t prior=SIZE_MAX;
        for(size_t j=0;j<f->item_count;++j)if(next_contains(f->items+j,f->items+i)){prior=j;break;}
        if(prior==SIZE_MAX)break;
        if(hop>=f->item_count)return fail(f);
        i=prior;
    }
    f->selected=i;
    if(!mission_update_info(f)||!f->ops->ensure_menu_music(f->ops->ctx,"HeroAndMapSelectionMusic"))return fail(f);
    return true;
}
bool marvel_frontend_flow_mission_tick(MarvelFrontendFlow *f,uint64_t visit,float dt)
{
    if(!current(f,MARVEL_NY_NATIVE_MISSION_SELECT)||!new_visit(f,visit)||!isfinite(dt)||dt<0||
        f->selected>=f->item_count||!f->ops->mission_packet14||!f->ops->set_current_stage)return fail(f);
    if(f->request_live)return true;
    bool enabled,accepted;
    if(!f->ops->read_context_input_enabled(f->ops->ctx,f->current.actual_context,&enabled))return fail(f);
    if(f->mission_move_remaining>0)f->mission_move_remaining=fmaxf(0,f->mission_move_remaining-dt);
    if(enabled){
        float x,y;if(!f->ops->read_menu_direction(f->ops->ctx,f->controller,visit,&x,&y)||!isfinite(x)||!isfinite(y))return fail(f);
        size_t next=mission_direction(f,x,y);
        if(next!=SIZE_MAX){
            if(!f->ops->begin_mission_move||!f->ops->mission_set_bg||
                !f->ops->begin_mission_move(f->ops->ctx,f->items+f->selected,.2f))return fail(f);
            f->mission_move_remaining=.2f;f->selected=next;
            if(!mission_update_info(f)||!f->ops->mission_set_bg(f->ops->ctx,f->current.actual_context,true)||
                !f->ops->mission_packet14(f->ops->ctx,f->current.actual_context,0,f->items[next].stage->occurrence.row.name)||
                !f->ops->play_menu_sound(f->ops->ctx,"MenuMoveCursorSound"))return fail(f);
        }
    }
    /* #1906 source cursor/map transforms tick even if source input disabled. */
    if(!f->ops->tick_mission_view||
        !f->ops->tick_mission_view(f->ops->ctx,f->items+f->selected,f->mission_move_remaining))return fail(f);
    if(!enabled)return true;
    if(!action(f,"MenuAccept",&accepted))return fail(f);
    if(!accepted)return true;
    MarvelFrontendMissionItem *it=f->items+f->selected;
    if(it->locked||!it->stage||f->players->count!=1)return false;
    /* #1892 MenuConfirmSound, #1891 set actual CurrentStageData, #1894
     * actual nonprologue story SwitchToContext(CharacterSelect,1,Black,
     * false,false), Launch source context packet14 message1 stage ID. */
    if(!marvel_cooked_string_equals(it->stage->occurrence.row.name,"Stage01"))return false; /* scoped port */
    if(!f->ops->play_menu_sound(f->ops->ctx,"MenuConfirmSound")||!f->ops->set_current_stage(f->ops->ctx,it->stage))return fail(f);
    f->chosen_stage=it->stage;
    if(!request(f,MARVEL_NY_NATIVE_CHARACTER_SELECT,false)||
        !f->ops->mission_packet14(f->ops->ctx,f->current.actual_context,1,it->stage->occurrence.row.name))return fail(f);
    return true;
}
bool marvel_frontend_flow_character_enter(MarvelFrontendFlow *f,uint64_t context,MarvelNativeMenuTree *tree)
{
    if(!f||f->failed||!f->request_live||f->requested.target!=MARVEL_NY_NATIVE_CHARACTER_SELECT||!context||!tree||!tree->live||
        !f->chosen_stage||!marvel_cooked_string_equals(tree->typed->key,"Menu\\Project\\CharacterSelect"))return fail(f);
    f->current=(MarvelNYNativeCurrentContext){MARVEL_NY_NATIVE_CHARACTER_SELECT,context};
    f->tree=tree;f->request_live=false;
    return f->ops->ensure_menu_music(f->ops->ctx,"HeroAndMapSelectionMusic")||fail(f);
}

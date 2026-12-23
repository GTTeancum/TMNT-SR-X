#include "marvel_stage01_source_story_frontend.h"
#include <string.h>
static bool fail(MarvelSourceStoryFrontend *f){if(f)f->failed=true;return false;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&a.data&&b.data&&!memcmp(a.data,b.data,a.size);}
static bool ready(MarvelSourceStoryFrontend *f,const MarvelSourceStoryFrontendRead *r)
{
    if(!f||!f->players||!f->panel||!f->ops||!f->ops->read_actual_panel||!r->current||!r->story||r->network_connected||
        !r->is_host||r->multidash_focus||r->disable_input||r->prologue||!r->controller||!r->context||!r->container||
        r->fsm_state!=0||r->difficulty<0||r->difficulty>2||f->players->count!=1||
        f->panel->container!=r->container||f->panel->participant!=r->local_host)return false;
    /* Original GameInfo.EveryoneReady #189 all actual player slots used,
     * nonempty list, source Container.IsEveryoneReady #2106 all registered
     * panels with PlayerInfo are state3 Ready. Local scope is one player. */
    const MarvelSourcePlayer *p=marvel_source_player(f->players,r->local_host);
    if(!p||p->controller!=r->controller||!p->local||!p->started||!marvel_source_panel_ready(f->panel))return false;
    for(unsigned i=0;i<p->hero_limit;++i)if(!marvel_source_player_character(f->players,p,i))return false;
    bool found=false;
    for(unsigned i=0;i<MARVEL_SOURCE_MAX_PLAYERS;++i){
        uint64_t participant=0;bool panel_ready=false;
        if(!f->ops->read_actual_panel(f->ops->ctx,i,&participant,&panel_ready))return false;
        if(participant){if(found||participant!=p->id||!panel_ready)return false;found=true;}
    }
    return found;
}
bool marvel_source_story_frontend_observe(void *ctx,MarvelStage01Id seat,MarvelNYStorySelection *out)
{
    MarvelSourceStoryFrontend *f=ctx;
    if(!f||f->failed||!f->accepting||!f->launch_confirmed||!out||seat!=f->reached.local_host||!ready(f,&f->reached))return false;
    MarvelSourcePlayer *p=marvel_source_player(f->players,seat);
    MarvelNYStorySelection s={.seat=seat,.eligible_seats=1,.hero_limit=p->hero_limit,.current_hero=p->current_hero,
        .story_difficulty=f->reached.difficulty,.story=true,.local=p->local,.connected=f->reached.network_connected,
        .confirmed=true,.prologue=f->reached.prologue,
        .stage_name=f->reached.selected_stage.size?f->reached.selected_stage:f->reached.first_stage};
    for(unsigned i=0;i<p->hero_limit;++i){
        const MarvelStage01CharacterInfo *c=marvel_source_player_character(f->players,p,i);
        const MarvelSourceHero *h=p->heroes+i;
        if(!c||!c->actor_template.data||!c->actor_template.size||c->actor_template.size>=sizeof f->actor_template[i])return false;
        memcpy(f->actor_template[i],c->actor_template.data,c->actor_template.size);f->actor_template[i][c->actor_template.size]=0;
        s.heroes[i]=(MarvelNYHeroData){.info=c->character_info,.character_index=h->character_index,.palette_index=h->palette_index,
            .hp=h->hp,.actor_template=f->actor_template[i],.slot_used=true,.disabled=h->disabled};
    }
    *out=s;return true;
}
bool marvel_source_story_frontend_accept(MarvelSourceStoryFrontend *f,uint64_t visit,bool *launched)
{
    if(!f||!launched||f->failed||f->launch_confirmed||!f->story||!f->menu||!f->input||!f->ops||
        !f->ops->read_actual_frontend||!f->ops->owns_context_accept_visit||!f->ops->launch_packet14||
        !visit||visit<=f->last_accept)return false;
    *launched=false;f->last_accept=visit;MarvelSourceStoryFrontendRead v={0};
    if(!f->ops->read_actual_frontend(f->ops->ctx,&v)||v.visit!=visit||!f->ops->owns_context_accept_visit(f->ops->ctx,&v))return fail(f);
    /* Accept route can be legitimately refused, never auto-launch solely
     * when state3 first becomes ready. Distinct source MenuContext visit. */
    if(!ready(f,&v)||visit<=f->panel->gate.last_input_visit)return true;
    MarvelSourceMenuButtonSample sample;bool hit;
    if(!marvel_source_menu_just_triggered(f->menu,f->input,v.controller,"MenuAccept",&sample,&hit)||sample.visit!=visit)return fail(f);
    if(!hit)return true;
    MarvelCookedBytes stage=v.selected_stage.size?v.selected_stage:v.first_stage;
    if(!stage.data||!stage.size)return fail(f);
    f->reached=v;f->launch_confirmed=f->accepting=true;
    const bool ok=marvel_ny_story_confirmed(f->story,v.local_host);
    f->accepting=false;
    if(!ok)return fail(f);
    /* Story bridge must retain actual selected StageData; validate no
     * changed stage string after source SwitchToStage. */
    if(!same(stage,f->story->stage.name)||!f->ops->launch_packet14(f->ops->ctx,v.container,stage))return fail(f);
    *launched=true;return true;
}
bool marvel_source_story_frontend_illustration_tail(MarvelSourceStoryFrontend *f,uint64_t context,uint64_t visit)
{
    if(!f||f->failed||!f->launch_confirmed||!f->story||!f->ops||!f->ops->owns_actual_illustration_tail||
        !visit||visit<=f->last_illustration||!f->ops->owns_actual_illustration_tail(f->ops->ctx,context,visit))return false;
    f->last_illustration=visit;
    return marvel_ny_story_illustration_tail(f->story,context)||fail(f);
}

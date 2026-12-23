#include "marvel_stage01_source_players.h"
#include <limits.h>
#include <string.h>

static bool scalar(const MarvelStage01CharacterInfo *c,const char *key,int32_t *v)
{
    const MarvelCookedRoleField *f=marvel_stage01_character_info_field(c,key);
    if(!f||f->kind!=MARVEL_ROLE_I32||f->width!=1)return false;
    *v=f->value.intv[0];return true;
}
static bool catalog_current(const MarvelSourcePlayerManager *m)
{return m&&!m->failed&&m->catalog&&m->catalog->sealed&&!m->catalog->failed&&m->ops&&
    m->ops->owns_catalog&&m->ops->owns_catalog(m->ops->ctx,m->catalog);}
bool marvel_source_character_catalog_load(MarvelSourceCharacterCatalog *c,uint64_t manager,uint64_t content,
    const MarvelStage01CharacterInfo *const *rows,size_t n,
    bool (*owns)(void *,uint64_t,uint64_t,const MarvelStage01CharacterInfo *const *,size_t),void *ctx)
{
    if(!c||c->sealed||c->failed||!manager||!content||!rows||!n||n>MARVEL_SOURCE_MAX_CHARACTERS||
        !owns||!owns(ctx,manager,content,rows,n))return false;
    MarvelSourceCharacterCatalog s={.manager=manager,.content_owner=content};int32_t priority[MARVEL_SOURCE_MAX_CHARACTERS];
    for(size_t i=0;i<n;++i){
        const MarvelStage01CharacterInfo *r=rows[i];int32_t p;
        if(!r||!r->character_info||r->content_owner!=content||!r->source.data||!r->source.size||
            !scalar(r,"ListPriority",&p)||p<0||p>255){c->failed=true;return false;}
        const MarvelCookedRoleField *d=marvel_stage01_character_info_field(r,"Disabled");
        if(!d||d->kind!=MARVEL_ROLE_BOOL){c->failed=true;return false;}
        for(size_t j=0;j<i;++j)if(rows[j]->character_info==r->character_info){c->failed=true;return false;}
        if(d->value.flag)continue;
        size_t j=s.count;
        while(j&&p<priority[j-1]){priority[j]=priority[j-1];s.rows[j]=s.rows[j-1];--j;}
        s.rows[j]=r;priority[j]=p;++s.count;
    }
    if(!s.count||s.count>16){c->failed=true;return false;}
    s.sealed=true;*c=s;return true;
}
MarvelSourcePlayer *marvel_source_player(MarvelSourcePlayerManager *m,uint64_t p)
{
    if(!catalog_current(m)||!p)return NULL;
    for(size_t i=0;i<m->count;++i)if(m->rows[i].live&&m->rows[i].id==p)return m->rows+i;
    return NULL;
}
static bool owned_player(MarvelSourcePlayerManager *m,const MarvelSourcePlayer *p)
{return p&&marvel_source_player(m,p->id)==p;}
const MarvelStage01CharacterInfo *marvel_source_player_character(const MarvelSourcePlayerManager *m,const MarvelSourcePlayer *p,unsigned slot)
{
    if(!catalog_current(m)||!p||!p->live||slot>=p->hero_limit)return NULL;
    int32_t i=p->heroes[slot].character_index;
    return i>=0&&(size_t)i<m->catalog->count?m->catalog->rows[i]:NULL;
}
static bool roster_shape(void *ctx,uint64_t id,MarvelStage01RosterShape *r)
{
    MarvelSourcePlayer *p=marvel_source_player(ctx,id);
    if(!p||!r)return false;
    *r=(MarvelStage01RosterShape){p->id,p->hero_limit,p->hero_limit};return true;
}
static bool retains(void *ctx,const MarvelStage01RosterShape *r)
{
    MarvelSourcePlayer *p=r?marvel_source_player(ctx,r->participant):NULL;
    return p&&r->hero_count==p->hero_limit&&r->hero_limit==p->hero_limit;
}
static bool roster_slot(void *ctx,uint64_t id,size_t i,MarvelStage01RosterSlot *r)
{
    MarvelSourcePlayerManager *m=ctx;MarvelSourcePlayer *p=marvel_source_player(m,id);
    if(!p||!r||i>=p->hero_limit)return false;
    const MarvelSourceHero *h=p->heroes+i;
    *r=(MarvelStage01RosterSlot){p->id,h->id,h->character_index,h->palette_index,
        marvel_source_player_character(m,p,(unsigned)i)!=NULL};return true;
}
static bool roster_char(void *ctx,const MarvelStage01RosterSlot *slot,MarvelStage01SelectedCharacter *out)
{
    MarvelSourcePlayerManager *m=ctx;MarvelSourcePlayer *p=slot?marvel_source_player(m,slot->participant):NULL;
    if(!p||!out)return false;
    for(unsigned i=0;i<p->hero_limit;++i)if(p->heroes[i].id==slot->hero_info){
        const MarvelSourceHero *h=p->heroes+i;const MarvelStage01CharacterInfo *c=marvel_source_player_character(m,p,i);
        if(h->character_index!=slot->character_index||h->palette_index!=slot->palette_index||slot->slot_used!=(c!=NULL))return false;
        *out=(MarvelStage01SelectedCharacter){h->id,c?c->character_info:0,h->character_index,c?c->actor_template:(MarvelCookedBytes){0}};return true;
    }
    return false;
}
static bool spawn_view(void *ctx,uint64_t scene,uint64_t p,MarvelStage01EarlierSpawnView *r)
{
    MarvelSourcePlayerManager *m=ctx;MarvelSourcePlayer *row=marvel_source_player(m,p);
    return row&&m->ops->read_earlier_spawn_view&&m->ops->read_earlier_spawn_view(m->ops->ctx,scene,p,r)&&
        r->scene==scene&&r->participant==p&&r->local==row->local&&r->hero_limit==row->hero_limit;
}
static bool default_template(void *ctx,MarvelCookedBytes *b)
{
    MarvelSourcePlayerManager *m=ctx;return catalog_current(m)&&m->ops->read_default_template&&m->ops->read_default_template(m->ops->ctx,b);
}
static bool template_identity(void *ctx,uint64_t c,MarvelCookedBytes b,bool beyond,uint64_t *id)
{
    MarvelSourcePlayerManager *m=ctx;return catalog_current(m)&&m->ops->resolve_template_identity&&m->ops->resolve_template_identity(m->ops->ctx,c,b,beyond,id);
}
static bool loaded(void *ctx,const MarvelStage01CharacterInfo *c)
{
    MarvelSourcePlayerManager *m=ctx;if(!catalog_current(m)||!c)return false;
    for(size_t i=0;i<m->catalog->count;++i)if(m->catalog->rows[i]==c)return true;
    return false;
}
static bool selected(void *ctx,uint64_t participant,uint64_t hero,const MarvelStage01CharacterInfo *c)
{
    MarvelSourcePlayerManager *m=ctx;MarvelSourcePlayer *p=marvel_source_player(m,participant);
    if(!p||!loaded(m,c))return false;
    for(unsigned i=0;i<p->hero_limit;++i)if(p->heroes[i].id==hero)return marvel_source_player_character(m,p,i)==c;
    return false;
}
bool marvel_source_players_init(MarvelSourcePlayerManager *m,uint64_t manager,uint64_t *serial,
    const MarvelSourceCharacterCatalog *c,const MarvelSourcePlayerOps *ops)
{
    if(!m||m->id||!manager||!serial||!c||!c->sealed||c->failed||!ops||!ops->owns_catalog||
        !ops->owns_catalog(ops->ctx,c)||!ops->owns_join||!ops->player_added_message||!ops->read_settings||
        !ops->read_game_mode||!ops->read_rank_rewards||!ops->energy_bar_filled||!ops->write_player_packet10)return false;
    *m=(MarvelSourcePlayerManager){.id=manager,.serial=serial,.catalog=c,.ops=ops};
    m->selected=(MarvelStage01SelectedTemplateOwner){m,spawn_view,roster_shape,roster_slot,roster_char,default_template,template_identity,retains};
    m->characters=(MarvelStage01CharacterInfoOwner){m,loaded,selected};return true;
}
static bool add_local(MarvelSourcePlayerManager *m,uint64_t visit,unsigned player_id,uint64_t controller,
    uint64_t save,bool (*before_reset)(void *,MarvelSourcePlayer *),void *ctx,MarvelSourcePlayer **out)
{
    unsigned max_players,limit;int32_t hp,energy;
    if(!catalog_current(m)||!out||!visit||visit<=m->last_join||!controller||!save||
        !m->ops->read_settings(m->ops->ctx,&max_players,&limit,&hp,&energy)||max_players>MARVEL_SOURCE_MAX_PLAYERS||
        !max_players||limit!=MARVEL_SOURCE_HERO_LIMIT||m->count>=max_players||player_id>=max_players||
        *m->serial>UINT64_MAX-3||!m->ops->owns_join(m->ops->ctx,visit,player_id,controller,save))return false;
    for(size_t i=0;i<m->count;++i)if(m->rows[i].live&&(m->rows[i].player_id==player_id||m->rows[i].controller==controller))return false;
    MarvelSourcePlayer *p=m->rows+m->count;
    *p=(MarvelSourcePlayer){.id=++*m->serial,.controller=controller,.save=save,.join_visit=visit,
        .player_id=player_id,.hero_limit=limit,.local=true,.live=true};
    if(before_reset&&!before_reset(ctx,p)){m->failed=true;return false;}
    for(unsigned i=0;i<limit;++i){
        /* ctor #92, then GamePlayerInfo.Reset #608 and Hero.Reset #122 */
        p->heroes[i]=(MarvelSourceHero){.id=++*m->serial,.owner=p->id,.character_index=-1,.palette_index=1,
            .hp=INT32_MAX,.max_hp=INT32_MAX,.energy=1,.max_energy=1,.ammo=1,.max_ammo=1,.energy_cost=1};
    }
    ++m->count;m->last_join=visit;
    if(!m->ops->player_added_message(m->ops->ctx,p)){m->failed=true;return false;}
    *out=p;return true;
}
bool marvel_source_players_add_local(MarvelSourcePlayerManager*m,uint64_t v,unsigned i,uint64_t c,uint64_t s,MarvelSourcePlayer**p)
{return add_local(m,v,i,c,s,NULL,NULL,p);}
bool marvel_source_players_add_local_ordered(MarvelSourcePlayerManager*m,uint64_t v,unsigned i,uint64_t c,uint64_t s,
    bool (*before_reset)(void*,MarvelSourcePlayer*),void*ctx,MarvelSourcePlayer**p)
{return before_reset&&add_local(m,v,i,c,s,before_reset,ctx,p);}
static int32_t clamp(int32_t x,int32_t max){return x<0?0:x>max?max:x;}
bool marvel_source_hero_set_character(MarvelSourcePlayerManager *m,MarvelSourcePlayer *p,unsigned slot,int32_t index)
{
    if(!owned_player(m,p)||slot>=p->hero_limit)return false;
    MarvelSourceHero *h=p->heroes+slot;h->character_index=index;
    const MarvelStage01CharacterInfo *c=marvel_source_player_character(m,p,slot);
    if(c){
        if(!scalar(c,"MaxAmmo",&h->max_ammo)||h->max_ammo<0){m->failed=true;return false;}
        h->hp=h->max_hp;
    }
    return true;
}
bool marvel_source_player_start_game(MarvelSourcePlayerManager *m,MarvelSourcePlayer *p)
{
    unsigned mode,players,limit;int32_t hp,energy;
    if(!owned_player(m,p)||p->started||!m->ops->read_settings(m->ops->ctx,&players,&limit,&hp,&energy)||hp<=0||energy<=0||
        limit!=p->hero_limit||!m->ops->read_game_mode(m->ops->ctx,&mode))return false;
    p->started=true; /* base StartGame #10268 */
    for(unsigned i=0;i<p->hero_limit;++i){
        MarvelSourceHero *h=p->heroes+i;int32_t hp_bonus,energy_bonus;
        if(!m->ops->read_rank_rewards(m->ops->ctx,p->save,h->character_index,&hp_bonus,&energy_bonus)||
            hp_bonus<0||energy_bonus<0||hp_bonus>INT32_MAX-hp){m->failed=true;return false;}
        h->max_hp=hp+hp_bonus;h->energy_cost=1.0f-.25f*(float)energy_bonus;h->max_energy=energy;
    }
    p->combo_points=0;p->score=0;
    /* #614 callvirt PlayerInfo.StartLevel: base MethodDef #10269 is virtual
     * new-slot; GamePlayerInfo #616 reuses that slot. Invoke the override. */
    return marvel_source_player_start_level(m,p);
}
bool marvel_source_player_start_level(MarvelSourcePlayerManager *m,MarvelSourcePlayer *p)
{
    unsigned mode,players,limit;int32_t hp,energy;
    if(!owned_player(m,p)||!p->started||!m->ops->read_settings(m->ops->ctx,&players,&limit,&hp,&energy)||
        energy<=0||!m->ops->read_game_mode(m->ops->ctx,&mode))return false;
    for(unsigned i=0;i<p->hero_limit;++i){
        MarvelSourceHero *h=p->heroes+i;
        if(mode!=1||h->hp>h->max_hp)h->hp=h->max_hp;
        h->hp_to_recover=0;
        const int32_t before=h->energy/energy;h->energy=clamp(h->max_energy,h->max_energy);
        if(h->energy/energy>before&&!m->ops->energy_bar_filled(m->ops->ctx,p)){m->failed=true;return false;}
        h->energy_regen_timer=0;h->ammo=h->max_ammo;
    }
    if(mode==0){
        p->score=p->combo_points=p->longest_streak=p->enemies_defeated=p->jumps=p->dodges=p->blocks=p->parries=0;
        p->time_sprinting=0;p->damage_taken=p->pickups=p->swaps=p->power_attacks=0;
    }
    if(!m->ops->write_player_packet10(m->ops->ctx,p)){m->failed=true;return false;}return true;
}
static MarvelSourceHero *find_hero(MarvelSourcePlayerManager *m,uint64_t p,uint64_t h)
{
    MarvelSourcePlayer *row=marvel_source_player(m,p);
    if(row&&h)for(unsigned i=0;i<row->hero_limit;++i)if(row->heroes[i].id==h)return row->heroes+i;
    return NULL;
}
bool marvel_source_hero_health(MarvelSourcePlayerManager *m,uint64_t p,uint64_t h,int32_t *hp,int32_t *recover,int32_t *max)
{
    MarvelSourceHero *r=find_hero(m,p,h);
    if(!r||!hp||!recover||!max)return false;
    *hp=r->hp;*recover=r->hp_to_recover;*max=r->max_hp;return true;
}
bool marvel_source_hero_set_health(MarvelSourcePlayerManager *m,uint64_t p,uint64_t h,int32_t hp,int32_t recover)
{
    MarvelSourceHero *r=find_hero(m,p,h);if(!r)return false;
    r->hp=clamp(hp,r->max_hp);r->hp_to_recover=clamp(recover,r->max_hp);return true;
}

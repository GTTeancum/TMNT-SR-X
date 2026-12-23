#include "marvel_stage01_hero_roster_bridge.h"
MarvelSourceHero *marvel_hero_roster_find(MarvelHeroRosterBridge*b,uint64_t id,MarvelSourcePlayer **p,unsigned*fixed)
{
    MarvelSourcePlayerManager*m=b?b->players:NULL;
    if(!m||m->failed||!id||m->count>MARVEL_SOURCE_MAX_PLAYERS)return NULL;
    MarvelSourceHero*found=NULL;
    for(size_t i=0;i<m->count;i++){
        MarvelSourcePlayer*x=marvel_source_player(m,m->rows[i].id);
        if(!x||x!=m->rows+i||!x->local||x->hero_limit>MARVEL_SOURCE_HERO_LIMIT)continue;
        for(unsigned j=0;j<x->hero_limit;j++)if(x->heroes[j].id==id){
            if(found||x->heroes[j].owner!=x->id)return NULL;
            found=x->heroes+j;if(p)*p=x;if(fixed)*fixed=j;
        }
    }
    return found;
}
bool marvel_hero_roster_fixed(void*u,uint64_t participant,unsigned fixed,uint64_t*out)
{
    MarvelHeroRosterBridge*b=u;MarvelSourcePlayer*p=marvel_source_player(b?b->players:NULL,participant);
    if(!p||!out||!p->local||!p->started||p->hero_limit!=2||fixed>=p->hero_limit||
       !p->heroes[fixed].id||p->heroes[fixed].owner!=participant)return false;
    *out=p->heroes[fixed].id;return true;
}
bool marvel_hero_roster_character(void*u,uint64_t participant,uint64_t id,MarvelStage01BodySelectedRequest*out)
{
    MarvelHeroRosterBridge*b=u;MarvelSourcePlayer*p=NULL;unsigned f;
    MarvelSourceHero*h=marvel_hero_roster_find(b,id,&p,&f);
    if(!h||!out||!p->started||p->id!=participant)return false;
    const MarvelStage01CharacterInfo*c=marvel_source_player_character(b->players,p,f);
    if(!c||h->character_index<0||h->palette_index<0)return false;
    uint64_t template_id=0;
    if(!marvel_stage01_selected_template_identity(&b->players->selected,participant,f,&template_id)||!template_id)return false;
    *out=(MarvelStage01BodySelectedRequest){participant,id,c->character_info,template_id,h->character_index,h->palette_index};return true;
}
bool marvel_hero_roster_body_character(void*u,MarvelStage01DetachedBody*d,const MarvelStage01CharacterInfo**out)
{
    MarvelHeroRosterBridge*b=u;MarvelSourcePlayer*p=NULL;unsigned f;
    MarvelSourceHero*h=d?marvel_hero_roster_find(b,d->fixed_hero,&p,&f):NULL;
    if(!h||!out||!p->started||p->id!=d->player_info||f!=d->player.marvelPlayerIndex)return false;
    const MarvelStage01CharacterInfo*c=marvel_source_player_character(b->players,p,f);
    if(!c||c->character_info!=d->character_info)return false;
    *out=c;return true;
}
bool marvel_hero_roster_palette(void*u,uint64_t id,int32_t*out)
{
    MarvelSourceHero*h=marvel_hero_roster_find(u,id,NULL,NULL);
    if(!h||!out||h->palette_index<0)return false;
    *out=h->palette_index;return true;
}
bool marvel_hero_roster_limit(void*u,uint64_t participant,unsigned*out)
{
    MarvelHeroRosterBridge*b=u;MarvelSourcePlayer*p=marvel_source_player(b?b->players:NULL,participant);
    if(!p||!out||!p->local||!p->started||p->hero_limit!=2)return false;
    *out=p->hero_limit;return true;
}
bool marvel_hero_roster_player_id(void*u,uint64_t participant,int32_t*out)
{
    MarvelHeroRosterBridge*b=u;MarvelSourcePlayer*p=marvel_source_player(b?b->players:NULL,participant);
    if(!p||!out||!p->local||!p->started||p->player_id>=MARVEL_SOURCE_MAX_PLAYERS)return false;
    *out=(int32_t)p->player_id;return true;
}
bool marvel_hero_roster_current_index(void*u,MarvelStage01DetachedBody*d,unsigned*out)
{
    MarvelHeroRosterBridge*b=u;MarvelSourcePlayer*p=d?marvel_source_player(b?b->players:NULL,d->player_info):NULL;
    if(!p||!out||!p->started||p->current_hero>=p->hero_limit)return false;
    *out=p->current_hero;return true;
}
bool marvel_hero_roster_read_hp(void*u,uint64_t id,int32_t*out)
{MarvelSourceHero*h=marvel_hero_roster_find(u,id,NULL,NULL);if(!h||!out)return false;*out=h->hp;return true;}
bool marvel_hero_roster_read_max_hp(void*u,uint64_t id,int32_t*out)
{MarvelSourceHero*h=marvel_hero_roster_find(u,id,NULL,NULL);if(!h||!out)return false;*out=h->max_hp;return true;}
bool marvel_hero_roster_write_hp(void*u,uint64_t id,int32_t value)
{
    MarvelSourceHero*h=marvel_hero_roster_find(u,id,NULL,NULL);
    if(!h||h->max_hp<0)return false;
    /* Exact GamePlayerHeroInfo.set_HP #102 clamps [0,max]. Note that
     * writing HP does not also mutate independent HPToRecover. */
    h->hp=value<0?0:value>h->max_hp?h->max_hp:value;return true;
}
bool marvel_hero_roster_write_max_hp(void*u,uint64_t id,int32_t value)
{
    MarvelSourceHero*h=marvel_hero_roster_find(u,id,NULL,NULL);
    if(!h||value<0)return false;
    h->max_hp=value;return true; /* source #106 plain setter; PlayerHealthStat handles HP clamp after */
}

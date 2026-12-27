#include "marvel_product_prologue_player_start.h"
#include <limits.h>
#include <math.h>
static bool live(const MarvelProductProloguePlayerStart*o,MarvelSourcePlayer*p,unsigned slot,bool level)
{
 const MarvelStage01ProductGlobalData*d=o&&o->globals?o->globals->data:NULL;
 return d&&o->saves&&o->saves->globals==o->globals&&o->save_lock&&o->owns_visit&&o->read_actual_game_settings&&
    d->players_ready&&!d->players.class_empty_only&&d->players.source_player_lock&&p&&p->local&&p->live&&
    p->hero_limit==2&&slot<2&&p->heroes[slot].id&&p->heroes[slot].owner==p->id&&
    marvel_source_player((MarvelSourcePlayerManager*)&d->players,p->id)==p&&o->owns_visit(o->ctx,p,slot,level);
}
static bool settings(const MarvelProductProloguePlayerStart*o,const MarvelStage01ProductGlobalData**out)
{
 const MarvelStage01ProductGlobalData*d=NULL;
 if(!o->read_actual_game_settings(o->ctx,&d)||!d||d!=o->globals->data||!d->save_settings.ready||
    d->save_settings.source.data!=d->game_source.data||d->save_settings.source.size!=d->game_source.size||
    !d->save_settings.count||d->save_settings.count>128)return false;
 *out=d;return true;
}
/* #378 / #3651 / #379, real GameSettings singleton visits and actual
   same saved HeroInfo rank; no invented reward count. */
static bool reward(const MarvelProductProloguePlayerStart*o,const MarvelSourceSaveHero*h,unsigned type,int32_t*out)
{
 const MarvelStage01ProductGlobalData*d=NULL;
 if(!h||!h->id||!out||!settings(o,&d))return false;
 size_t rank=0;
 while(true){
    if(!settings(o,&d))return false;
    if(rank>=d->save_settings.count)break;
    if(!settings(o,&d))return false;
    if(h->total_xp<d->save_settings.ranks[rank].xp_requirement)break;
    ++rank;
 }
 if(rank==d->save_settings.count&&!settings(o,&d))return false;
 if(!settings(o,&d))return false;
 *out=0;
 for(size_t i=0;i<rank&&i<d->save_settings.count;++i)
    if(d->save_settings.ranks[i].reward==(int32_t)type)++*out;
 return true;
}
bool marvel_product_prologue_hero_start_game(const MarvelProductProloguePlayerStart*o,MarvelSourcePlayer*p,unsigned slot)
{
 if(!live(o,p,slot,false)||SDL_LockMutex(o->save_lock))return false;
 const MarvelStage01ProductGlobalData*d=o->globals->data;
 MarvelSourceHero*h=p->heroes+slot;const bool started=p->started;
 MarvelSourceSaveOwner*r=marvel_product_player_saves_find(o->saves,p->save);
 const MarvelSourceSaveGame*s=r?&r->save:NULL;
 int32_t hp=0,energy=0;bool ok=r&&r->source_load_complete&&s->ready&&s->accepted_eula&&s->owner==p->id&&s->used&&
   s->catalog==&d->catalog&&s->settings==&d->save_settings&&s->hero_count==d->catalog.count&&
   h->character_index>=0&&(size_t)h->character_index<s->hero_count;
 const MarvelSourceSaveHero*saved=ok?s->heroes+h->character_index:NULL;
 if(ok)ok=saved->character==d->catalog.rows[h->character_index]->character_info&&
     reward(o,saved,1,&hp)&&reward(o,saved,2,&energy)&&settings(o,&d)&&d->game.starting_hp>0&&hp<=INT32_MAX-d->game.starting_hp;
 /* Original raw MaxHP and EnergyCost setters do not heal. #123 does
    not call #614, #616 or set StartedGame. */
 if(ok){h->max_hp=d->game.starting_hp+hp;h->energy_cost=1.0f-.25f*(float)energy;
    ok=settings(o,&d)&&d->energy_per_bar>0;if(ok)h->max_energy=d->energy_per_bar;}
 if(SDL_UnlockMutex(o->save_lock))ok=false;
 return ok&&p->started==started&&live(o,p,slot,false);
}
bool marvel_product_prologue_player_owns_energy39(const MarvelProductProloguePlayerStart*o,const MarvelSourcePlayer*p)
{
 return o&&p&&o->energy39_player==p&&!o->packet10_player&&o->energy39_slot<2&&
    o->energy39_per_bar>0&&o->energy39_after==p->heroes[o->energy39_slot].energy&&
    o->energy39_after/o->energy39_per_bar>o->energy39_before/o->energy39_per_bar&&
    live(o,(MarvelSourcePlayer*)p,o->energy39_slot,true);
}
bool marvel_product_prologue_player_owns_packet10(const MarvelProductProloguePlayerStart*o,const MarvelSourcePlayer*p)
{return o&&p&&o->packet10_player==p&&!o->energy39_player&&live(o,(MarvelSourcePlayer*)p,0,true);}
bool marvel_product_prologue_player_start_level(MarvelProductProloguePlayerStart*o,MarvelSourcePlayer*p)
{
 if(!live(o,p,0,true)||o->energy39_player||o->packet10_player||!o->read_actual_game_mode||!o->send_actual_energy_bar39||!o->write_actual_player_packet10)return false;
 bool started=p->started;unsigned mode=0;const MarvelStage01ProductGlobalData*d=NULL;
 /* Base #10269 literal ret, then real #124 per local Hero. No
    prerequisite or store of StartedGame in original #616. */
 for(unsigned i=0;i<2;++i){
    MarvelSourceHero*h=p->heroes+i;
    if(!live(o,p,i,true)||!o->read_actual_game_mode(o->ctx,&mode)||h->max_hp<0||h->max_energy<0||h->max_ammo<0)return false;
    if(mode!=1||h->hp>h->max_hp)h->hp=h->max_hp;
    h->hp_to_recover=0;
    if(!settings(o,&d)||d->energy_per_bar<=0)return false;
    int32_t before=h->energy;
    h->energy=h->max_energy;
    if(h->energy/d->energy_per_bar>before/d->energy_per_bar){
       o->energy39_player=p;o->energy39_slot=i;o->energy39_before=before;
       o->energy39_after=h->energy;o->energy39_per_bar=d->energy_per_bar;
       bool ok=marvel_product_prologue_player_owns_energy39(o,p)&&o->send_actual_energy_bar39(o->ctx,p);
       o->energy39_player=NULL;o->energy39_slot=0;o->energy39_before=o->energy39_after=o->energy39_per_bar=0;
       if(!ok)return false;
    }
    h->energy_regen_timer=0;h->ammo=h->max_ammo;
 }
 if(!o->read_actual_game_mode(o->ctx,&mode))return false;
 if(mode==0){
    p->score=0;p->combo_points=0;
    if(!settings(o,&d)||!isfinite(d->game.combo_expiration_time))return false;
    p->combo_points_expiration_timer=d->game.combo_expiration_time;
    p->longest_streak=p->enemies_defeated=p->jumps=p->dodges=p->blocks=p->parries=0;
    p->time_sprinting=0;p->damage_taken=p->pickups=p->swaps=p->power_attacks=0;
 }
 if(p->started!=started)return false;
 o->packet10_player=p;
 bool ok=marvel_product_prologue_player_owns_packet10(o,p)&&o->write_actual_player_packet10(o->ctx,p);
 o->packet10_player=NULL;
 return ok&&p->started==started&&live(o,p,0,true);
}

#include "marvel_product_character_local_info.h"
#include <limits.h>
#include <string.h>
static bool fail(MarvelProductCharacterLocalInfo*r){if(r){r->failed=true;r->live=false;r->occurrence=0;}return false;}
static MarvelProductGlobalServices*globals(const MarvelProductCharacterLocalInfo*r){return r->reset->reset->init->frontend->menu.globals;}
static bool prepared(const MarvelProductCharacterLocalInfo*r)
{return r&&r->prepared&&!r->failed&&r->reset&&r->ops&&r->ops->owns_actual_owner(r->ops->ctx,r);}
static bool scope(const MarvelProductCharacterLocalInfo*r)
{
 if(!prepared(r)||!r->live||!r->panel||!r->profile||!r->character||
    !marvel_product_character_panel_reset_owns_occurrence(r->reset,MARVEL_CHARACTER_PANEL_RESET_UPDATE_INFO))return false;
 const MarvelProductMissionCharacterReceipt*c=r->reset->reset->init->receipt;const MarvelProductGlobalServices*g=globals(r);
 return g&&g->data&&r->reset->active==r->panel&&r->reset->profile==r->profile&&r->profile==&g->data->save&&r->reset->host==c->player&&
    r->panel->player==c->player&&r->panel->selected_character==r->character&&r->character_index>=0&&
    (size_t)r->character_index<g->data->catalog.count&&g->data->catalog.rows[r->character_index]==r->character;
}
bool marvel_product_character_local_info_owns_occurrence(const MarvelProductCharacterLocalInfo*r,MarvelCharacterLocalInfoOccurrence p)
{return scope(r)&&p&&r->occurrence==p;}
bool marvel_product_character_local_info_prepare(MarvelProductCharacterLocalInfo*r,MarvelProductCharacterPanelReset*z,const MarvelProductCharacterLocalInfoOps*h)
{
 if(!r||r->prepared||!z||!h||!h->ctx||!h->owns_actual_owner||!h->read_actual_game_settings||!h->read_actual_character_id||
    !h->read_actual_palette_list||!h->read_actual_palette_name||!h->read_actual_cheat54||!h->read_actual_vault_contains||
    !h->set_actual_override||!h->set_actual_text||!h->set_actual_visible||!h->set_actual_rank_value)return false;
 *r=(MarvelProductCharacterLocalInfo){.ops=h,.reset=z,.prepared=true};return prepared(r);
}
static bool next(MarvelProductCharacterLocalInfo*r,uint64_t*out)
{
 MarvelProductGlobalServices*g=globals(r);
 if(!out||*out||!g||!g->serial||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial!=UINT64_MAX;if(ok)*out=++*g->serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static MarvelCookedBytes str(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
#define STEP(n,call) do{r->occurrence=MARVEL_CHARACTER_LOCAL_##n;bool source_ok=(call);r->occurrence=0;if(!source_ok)return false;}while(0)
static bool settings(MarvelProductCharacterLocalInfo*r,MarvelCharacterLocalInfoOccurrence p)
{
 const MarvelProductCharacterLocalInfoOps*h=r->ops;const MarvelProductGlobalServices*owner=globals(r);const MarvelStage01ProductGlobalData*g=owner->data;
 uint64_t id=0;MarvelCookedBytes b={0};r->occurrence=p;
 bool ok=h->read_actual_game_settings(h->ctx,r,&id,&b)&&id&&id==owner->ctor[MARVEL_CTOR_GAME_SETTINGS]&&
    b.data==g->game_source.data&&b.size==g->game_source.size;
 r->occurrence=0;if(!ok)return false;
 if(!r->settings_ready){
    /* Typed immutable view of the SAME retained original GameSettings
       bytes; no extra Content.Load or new source singleton. */
    if(!marvel_source_palette_settings_read(b,&r->settings)||r->settings.team_count!=56||r->settings.vault_count!=101||
       !r->profile->save.settings||r->profile->save.settings->source.data!=b.data||r->profile->save.settings->source.size!=b.size||
       r->profile->save.settings->count!=10)return false;
    r->settings_ready=true;
 }
 return r->settings.source.data==b.data&&r->settings.source.size==b.size;
}
static SDL_mutex*save_lock(const MarvelProductCharacterLocalInfo*r)
{
 const MarvelProductMissionCharacterReceipt*c=r->reset->reset->init->receipt;
 return c->runtime&&c->runtime->save&&c->runtime->save->system?c->runtime->save->system->lock:NULL;
}
static bool save_owned(const MarvelProductCharacterLocalInfo*r)
{
 const MarvelProductMissionCharacterReceipt*c=r->reset->reset->init->receipt;
 const MarvelSourceSaveOwner*p=r->profile;const MarvelSourceSaveGame*s=&p->save;
 const MarvelStage01ProductGlobalData*g=globals(r)->data;
 return p->live&&!p->failed&&c->runtime->save->system->player_rows[0]==s&&s->id==c->save&&s->owner==c->player_id&&s->accepted_eula&&s->loaded&&s->used&&s->is_local&&
    !s->request_load&&!s->request_delete&&!s->request_merge&&p->source_product_ctor&&p->source_ctor_complete&&p->source_load_complete&&!p->pending_source_load&&
    !p->visual_readonly&&s->catalog==&g->catalog&&s->hero_count==g->catalog.count&&s->hero_count==15&&s->settings==&g->save_settings;
}
static bool xp(MarvelProductCharacterLocalInfo*r,bool team,int*out)
{
 SDL_mutex*l=save_lock(r);if(!out||!l||SDL_LockMutex(l))return false;
 bool ok=save_owned(r);int64_t total=0;
 if(ok){
    const MarvelSourceSaveGame*s=&r->profile->save;
    for(size_t i=0;i<s->hero_count;i++){
       if(!team&&i!=(size_t)r->character_index)continue;
       const MarvelSourceSaveHero*h=s->heroes+i;
       if(!h->id||h->character!=s->catalog->rows[i]->character_info||h->total_xp<0){ok=false;break;}
       total+=h->total_xp;if(total>INT_MAX){ok=false;break;}
    }
 }
 if(ok)*out=(int)total;return SDL_UnlockMutex(l)==0&&ok;
}
static bool rank(MarvelProductCharacterLocalInfo*r,bool team,int*out)
{
 int value=0;
 /* #409 first TeamXP, then GameSettings.Singleton; #378 first
    GameSettings.Singleton THEN actual TotalXP. */
 if(team){if(!xp(r,true,&value)||!settings(r,MARVEL_CHARACTER_LOCAL_TEAM_RANK_GETTER))return false;}
 else if(!settings(r,MARVEL_CHARACTER_LOCAL_HERO_RANK_GETTER)||!xp(r,false,&value))return false;
 size_t i=0;
 for(;;i++){
    if(!settings(r,team?MARVEL_CHARACTER_LOCAL_TEAM_COUNT:MARVEL_CHARACTER_LOCAL_HERO_COUNT))return false;
    size_t extent=team?r->settings.team_count:r->profile->save.settings->count;
    if(i>=extent){
       /* Original terminal Math.Max(0, fresh Count). */
       if(!settings(r,team?MARVEL_CHARACTER_LOCAL_TEAM_COUNT:MARVEL_CHARACTER_LOCAL_HERO_COUNT))return false;
       extent=team?r->settings.team_count:r->profile->save.settings->count;
       *out=(int)extent;return true;
    }
    if(!settings(r,team?MARVEL_CHARACTER_LOCAL_TEAM_XP:MARVEL_CHARACTER_LOCAL_HERO_XP))return false;
    int v=team?r->settings.team[i].xp:r->profile->save.settings->ranks[i].xp_requirement;
    if(value<v){*out=(int)i;return true;}
 }
}
static bool character(MarvelProductCharacterLocalInfo*r)
{
 MarvelProductGlobalServices*g=globals(r);
 STEP(CHARACTER_GETTER,marvel_product_global_services_character_singleton(g));
 return marvel_stage01_product_global_owns_catalog(g->data,&g->data->catalog)&&g->data->catalog.rows[r->character_index]==r->character;
}
static bool names_add(MarvelCookedBytes*a,size_t*n,size_t limit,MarvelCookedBytes v)
{if(!v.data||!v.size||*n>=limit)return false;a[(*n)++]=v;return true;}
static bool reserved_add(MarvelProductCharacterLocalInfo*r,MarvelCookedBytes v)
{return names_add(r->reserved,&r->reserved_count,sizeof r->reserved/sizeof *r->reserved,v);}
static bool result_add(MarvelProductCharacterLocalInfo*r,MarvelCookedBytes v)
{return names_add(r->result,&r->result_count,sizeof r->result/sizeof *r->result,v);}
static bool character_id(MarvelProductCharacterLocalInfo*r,bool vault,size_t i,bool earned,bool*out)
{
 const MarvelProductCharacterLocalInfoOps*h=r->ops;bool present=false;int index=-1;
 MarvelCookedBytes authored=vault?r->settings.vault[i].character:r->settings.team[i].character;
 r->ordinal=i;r->occurrence=vault?(earned?MARVEL_CHARACTER_LOCAL_EARNED_VAULT_ID:MARVEL_CHARACTER_LOCAL_RESERVE_VAULT_ID):
    (earned?MARVEL_CHARACTER_LOCAL_EARNED_TEAM_ID:MARVEL_CHARACTER_LOCAL_RESERVE_TEAM_ID);
 bool ok=h->read_actual_character_id(h->ctx,r,vault,i,authored,&present,&index);r->occurrence=0;
 /* Original TeamRank branch null-checks CharacterID; vault branch
    does not, so unsupported null source wrapper fails closed. */
 if(!ok||(!present&&vault)||(present&&(index< -1||index>=15)))return false;
 if(!present){*out=false;return true;}
 const MarvelSourceCharacterCatalog*c=&globals(r)->data->catalog;
 /* Independent exact ASCII canonical source check; actual cached index
    supplied by the real retained CharacterID object. */
 int expected=-1;
 for(size_t n=0;n<c->count&&authored.size;n++){
    MarvelCookedBytes a=c->rows[n]->internal_name;if(a.size!=authored.size)continue;
    bool same=a.data&&authored.data;
    for(size_t j=0;same&&j<a.size;j++){
       unsigned x=a.data[j],y=authored.data[j];if(x>=128||y>=128)return false;
       if(x>='A'&&x<='Z')x+='a'-'A';if(y>='A'&&y<='Z')y+='a'-'A';if(x!=y)same=false;
    }
    if(same){expected=(int)n;break;}
 }
 if(index!=expected)return false;
 *out=index==r->character_index;return true;
}
static bool reserves(MarvelProductCharacterLocalInfo*r,MarvelCookedBytes reward)
{
 if(reward.size&&!reserved_add(r,reward))return false;
 for(size_t i=0;i<r->settings.team_count;i++){
    const MarvelSourceTeamPaletteRank*t=r->settings.team+i;bool member=false;
    if(t->reward!=2)continue;
    if(!character_id(r,false,i,false,&member))return false;
    if(member&&t->palette.size&&!reserved_add(r,t->palette))return false;
 }
 for(size_t i=0;i<r->settings.vault_count;i++){
    const MarvelSourceVaultPaletteItem*t=r->settings.vault+i;bool member=false;
    if(t->type!=0)continue;
    if(!character_id(r,true,i,false,&member))return false;
    if(member&&t->palette.size&&!reserved_add(r,t->palette))return false;
 }
 return true;
}
static bool ordinary(MarvelProductCharacterLocalInfo*r)
{
 const MarvelProductCharacterLocalInfoOps*h=r->ops;
 STEP(PALETTE_LIST,h->read_actual_palette_list(h->ctx,r,r->character,&r->palette_list,&r->palette_count)&&
    r->palette_list&&r->palette_count<=128);
 for(size_t i=0;i<r->palette_count;i++){
    MarvelCookedBytes name={0};STEP(PALETTE_LIST,h->read_actual_palette_name(h->ctx,r,r->palette_list,i,&name)&&name.data);
    if(marvel_cooked_string_equals(name,"Default")||marvel_cooked_string_equals(name,"Silhouette"))continue;
    bool hidden=false;for(size_t j=0;j<r->reserved_count;j++)if(eq(r->reserved[j],name)){hidden=true;break;}
    if(!hidden&&!result_add(r,name))return false;
 }
 return true;
}
static bool vault_unlocked(MarvelProductCharacterLocalInfo*r,MarvelCookedGuid id,bool*out)
{
 const MarvelProductCharacterLocalInfoOps*h=r->ops;bool cheat=false;
 STEP(VAULT_CHEAT,h->read_actual_cheat54(h->ctx,r,&cheat));
 if(cheat){*out=true;return true;}
 /* Actual _cosmicVaultUnlocks.Contains GUID, independent of
    _cosmicCubesUnlocked. Provider verifies real Save owner and lock. */
 STEP(VAULT_CONTAINS,h->read_actual_vault_contains(h->ctx,r,&r->profile->save,id,out));return true;
}
static bool earned(MarvelProductCharacterLocalInfo*r,MarvelCookedBytes reward)
{
 if(!rank(r,false,&r->hero_rank)||!settings(r,MARVEL_CHARACTER_LOCAL_HERO_REWARDS))return false;
 const MarvelSourceSaveSettings*s=r->profile->save.settings;int count=0;
 for(size_t i=0;i<s->count&&i<(size_t)r->hero_rank;i++)if(s->ranks[i].reward==4)count++;
 if(count>0&&reward.size&&!result_add(r,reward))return false;
 for(size_t i=0;i<r->settings.team_count&&i<(size_t)r->team_rank;i++){
    const MarvelSourceTeamPaletteRank*t=r->settings.team+i;bool member=false;
    if(t->reward!=2)continue;
    if(!character_id(r,false,i,true,&member))return false;
    if(member&&t->palette.size&&!result_add(r,t->palette))return false;
 }
 for(size_t i=0;i<r->settings.vault_count;i++){
    const MarvelSourceVaultPaletteItem*t=r->settings.vault+i;bool member=false,unlocked=false;
    if(t->type!=0)continue;
    if(!character_id(r,true,i,true,&member))return false;
    if(member&&t->palette.size&&(!vault_unlocked(r,t->id,&unlocked)||(unlocked&&!result_add(r,t->palette))))return false;
 }
 return true;
}
static bool apply(MarvelProductCharacterLocalInfo*r)
{
 const MarvelProductCharacterLocalInfoOps*h=r->ops;MarvelProductCharacterPanelSource*p=r->panel;
 for(size_t i=0;i<r->result_count;i++){
    const void*again=NULL;size_t count=0;
    /* #1745 original repeated actual CharacterInfo.Palettes getter
       then exact string List.IndexOf (first duplicate). */
    STEP(PALETTE_INDEX,h->read_actual_palette_list(h->ctx,r,r->character,&again,&count)&&again==r->palette_list&&count==r->palette_count);
    for(size_t j=0;j<count;j++){
       MarvelCookedBytes v={0};STEP(PALETTE_INDEX,h->read_actual_palette_name(h->ctx,r,again,j,&v)&&v.data);
       if(eq(v,r->result[i])){if(p->available_count>=sizeof p->available/sizeof *p->available)return false;
          p->available[p->available_count++]=(unsigned)j;break;}
    }
 }
 const MarvelCookedRoleField*n=marvel_stage01_character_info_field(r->character,"FullName");
 if(!n||n->kind!=MARVEL_ROLE_STRING||n->width!=1)return false;
 STEP(NAME_OVERRIDE,h->set_actual_override(h->ctx,r,p->hero_name,str("")));
 STEP(NAME_TEXT,h->set_actual_text(h->ctx,r,p->hero_name,n->value.text[0]));
 STEP(LEVEL_VISIBLE,h->set_actual_visible(h->ctx,r,p->level,true));
 int rank_value=0;if(!rank(r,false,&rank_value))return false;
 STEP(LEVEL_VALUE,h->set_actual_rank_value(h->ctx,r,p->level,(float)rank_value));
 return true;
}
static bool run(MarvelProductCharacterLocalInfo*r)
{
 if(!scope(r))return false;
 r->panel->available_count=0; /* #1745 Clear before actual #412 */
 if(!settings(r,MARVEL_CHARACTER_LOCAL_SETTINGS)||!next(r,&r->result_identity)||!rank(r,true,&r->team_rank)||
    !character(r)||!next(r,&r->reserve_identity))return false;
 const MarvelCookedRoleField*f=marvel_stage01_character_info_field(r->character,"RankRewardPalette");
 if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;
 return reserves(r,f->value.text[0])&&ordinary(r)&&earned(r,f->value.text[0])&&apply(r);
}
#undef STEP
bool marvel_product_character_local_info_update(void*u,const MarvelProductCharacterPanelReset*z,MarvelProductCharacterPanelSource*p,
 const MarvelSourceSaveOwner*s,const MarvelStage01CharacterInfo*c,int index)
{
 MarvelProductCharacterLocalInfo*r=u;
 if(!prepared(r)||z!=r->reset||r->live||r->occurrence||!p||!s||!c||index<0||!marvel_product_character_panel_reset_owns_occurrence(z,MARVEL_CHARACTER_PANEL_RESET_UPDATE_INFO))return fail(r);
 r->panel=p;r->profile=s;r->character=c;r->character_index=index;r->reserve_identity=r->result_identity=0;
 r->reserved_count=r->result_count=r->palette_count=0;r->palette_list=NULL;r->team_rank=r->hero_rank=0;r->live=true;
 if(!run(r))return fail(r);
 r->live=false;r->visits++;r->panel=NULL;r->profile=NULL;r->character=NULL;r->palette_list=NULL;
 return true;
}

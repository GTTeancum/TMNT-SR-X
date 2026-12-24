#include "marvel_stage01_source_palette_selection.h"
#include <limits.h>
#include <string.h>
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));}
static bool palette_field(void*ctx,const MarvelCookedGlobalField*f)
{
 MarvelSourcePaletteSettings*s=ctx;if(!f->list&&!strcmp(f->owner,"GameSettings")){
  if(!strcmp(f->name,"TeamRanks")){if(f->kind!=MARVEL_GLOBAL_LIST_COUNT||f->u.count>128||s->team_count)return false;s->team_count=f->u.count;}
  else if(!strcmp(f->name,"CosmicVaultItems")){if(f->kind!=MARVEL_GLOBAL_LIST_COUNT||f->u.count>512||s->vault_count)return false;s->vault_count=f->u.count;}
  return true;
 }
 if(!f->list)return true;
 if(!strcmp(f->list,"TeamRanks")&&!strcmp(f->owner,"TeamRank")){
  if(f->index>=s->team_count||f->width!=1)return false;
  MarvelSourceTeamPaletteRank*r=s->team+f->index;unsigned bit=0;
  if(!strcmp(f->name,"Reward")&&f->kind==MARVEL_GLOBAL_I32){r->reward=f->u.ints[0];bit=1;}
  else if(!strcmp(f->name,"XPRequirement")&&f->kind==MARVEL_GLOBAL_I32){r->xp=f->u.ints[0];bit=2;}
  else if(!strcmp(f->name,"UnlockedPaletteCharacter")&&f->kind==MARVEL_GLOBAL_STRING){r->character=f->u.text[0];bit=4;}
  else if(!strcmp(f->name,"UnlockedPaletteID")&&f->kind==MARVEL_GLOBAL_STRING){r->palette=f->u.text[0];bit=8;}
  if(!bit||(r->seen&bit))return false;
  r->seen|=bit;
 }else if(!strcmp(f->list,"CosmicVaultItems")&&!strcmp(f->owner,"CosmicVaultItem")){
  if(f->index>=s->vault_count||f->width!=1)return false;
  MarvelSourceVaultPaletteItem*r=s->vault+f->index;unsigned bit=0;
  if(!strcmp(f->name,"ItemType")&&f->kind==MARVEL_GLOBAL_I32){r->type=f->u.ints[0];bit=1;}
  else if(!strcmp(f->name,"ID")&&f->kind==MARVEL_GLOBAL_GUID){r->id=f->u.guid[0];bit=2;}
  else if(!strcmp(f->name,"UnlockedPaletteCharacter")&&f->kind==MARVEL_GLOBAL_STRING){r->character=f->u.text[0];bit=4;}
  else if(!strcmp(f->name,"UnlockedPaletteID")&&f->kind==MARVEL_GLOBAL_STRING){r->palette=f->u.text[0];bit=8;}
  else return true;
  if(r->seen&bit)return false;
  r->seen|=bit;
 }
 return true;
}
bool marvel_source_palette_settings_read(MarvelCookedBytes b,MarvelSourcePaletteSettings*out)
{
 if(!out||out->ready||out->failed||!b.data||!b.size)return false;
 *out=(MarvelSourcePaletteSettings){.source=b};
 MarvelCookedGameSettingsOps ops={.ctx=out,.field=palette_field};MarvelCookedStage01Globals g={0};
 if(marvel_cooked_game_settings_read(b,&ops,&g,NULL)!=MARVEL_GAME_SETTINGS_OK||!out->team_count||!out->vault_count){out->failed=true;return false;}
 for(size_t i=0;i<out->team_count;++i)if(out->team[i].seen!=15){out->failed=true;return false;}
 for(size_t i=0;i<out->vault_count;++i)if(out->vault[i].seen!=15){out->failed=true;return false;}
 out->ready=true;return true;
}
static bool match(MarvelCookedBytes c,const MarvelStage01CharacterInfo*a)
{
 /* #1105 InvariantCultureIgnoreCase on original ASCII identifiers. */
 if(!c.size||c.size!=a->internal_name.size)return false;
 for(size_t i=0;i<c.size;++i){uint8_t l=c.data[i],r=a->internal_name.data[i];
  if(l>=128||r>=128)return false;
  if(l>='A'&&l<='Z')l+=32;
  if(r>='A'&&r<='Z')r+=32;
  if(l!=r)return false;
 }
 return true;
}
static bool excluded(MarvelCookedBytes p){return marvel_cooked_string_equals(p,"Default")||marvel_cooked_string_equals(p,"Silhouette");}
static bool add(MarvelSourcePaletteList*l,MarvelCookedBytes name)
{
 const MarvelCookedAnimatorPaletteSource*a=&l->animator->animator;
 for(size_t i=0;i<a->palette_count;++i)if(eq(a->palette_names[i],name)){
  if(l->count>=64||i>INT32_MAX)return false;
  l->indices[l->count++]=(int32_t)i;return true;
 }
 return true;
}
bool marvel_source_palette_get(const MarvelSourcePaletteSettings*s,const MarvelCharacterPaletteOwner*owner,
 MarvelSourceSaveOwner*save,const MarvelSourcePaletteListOps*ops,int32_t ci,MarvelSourcePaletteList*out)
{
 if(!s||!s->ready||s->failed||!owner||!save||!save->live||save->failed||!ops||!ops->owns_actual_save||
  !ops->read_vault_unlocked||!ops->owns_actual_save(ops->ctx,save)||!out||ci<0||(size_t)ci>=save->save.hero_count||
  !save->save.catalog||save->save.catalog!=owner->catalog||!save->save.settings||save->save.settings->source.data!=s->source.data||
  save->save.settings->source.size!=s->source.size||!marvel_character_palette_owner_complete(owner))return false;
 const MarvelStage01CharacterInfo*c=owner->catalog->rows[ci];
 const MarvelCharacterPaletteSourceRow*a=marvel_character_palette_owner_read(owner,c);
 if(!a||!a->animator.palette_count||a->animator.palette_count>64||save->save.heroes[ci].character!=c->character_info)return false;
 const MarvelCookedRoleField*rank=marvel_stage01_character_info_field(c,"RankRewardPalette");
 if(!rank||rank->kind!=MARVEL_ROLE_STRING||rank->width!=1)return false;
 MarvelCookedBytes ranked=rank->value.text[0];int64_t xp=0;
 for(size_t i=0;i<save->save.hero_count;++i){xp+=save->save.heroes[i].total_xp;if(xp<0||xp>INT32_MAX)return false;}
 MarvelSourcePaletteList l={.character=c,.animator=a};
 while(l.current_rank<save->save.settings->count&&save->save.heroes[ci].total_xp>=save->save.settings->ranks[l.current_rank].xp_requirement)++l.current_rank;
 while(l.team_rank<s->team_count&&xp>=s->team[l.team_rank].xp)++l.team_rank;
 /* #412 source authored order, omit hidden and all reward candidates,
  * then add earned hero/team/vault labels in exact source order. */
 for(size_t i=0;i<a->animator.palette_count;++i){
  MarvelCookedBytes n=a->animator.palette_names[i];bool locked=excluded(n)||(ranked.size&&eq(n,ranked));
  for(size_t j=0;j<s->team_count&&!locked;++j)if(s->team[j].reward==2&&match(s->team[j].character,c)&&s->team[j].palette.size&&eq(n,s->team[j].palette))locked=true;
  for(size_t j=0;j<s->vault_count&&!locked;++j)if(s->vault[j].type==0&&match(s->vault[j].character,c)&&s->vault[j].palette.size&&eq(n,s->vault[j].palette))locked=true;
  if(!locked&&!add(&l,n))return false;
 }
 bool rewarded=false;for(size_t j=0;j<l.current_rank;++j)if(save->save.settings->ranks[j].reward==4)rewarded=true;
 if(rewarded&&ranked.size&&!add(&l,ranked))return false;
 for(size_t i=0;i<l.team_rank&&i<s->team_count;++i)if(s->team[i].reward==2&&match(s->team[i].character,c)&&s->team[i].palette.size&&!add(&l,s->team[i].palette))return false;
 for(size_t i=0;i<s->vault_count;++i)if(s->vault[i].type==0&&match(s->vault[i].character,c)&&s->vault[i].palette.size){
  bool unlocked;if(!ops->read_vault_unlocked(ops->ctx,save,s->vault[i].id,&unlocked))return false;
  if(unlocked&&!add(&l,s->vault[i].palette))return false;
 }
 if(!l.count)return false;
 *out=l;return true;
}
bool marvel_source_palette_next(const MarvelSourcePaletteList*l,int32_t current,int delta,int32_t*next,bool*changed)
{
 if(!l||!l->count||l->count>64||!next||!changed||(delta!=1&&delta!=-1))return false;
 int i=-1;for(size_t j=0;j<l->count;++j)if(l->indices[j]==current){i=(int)j;break;}
 int n=i+delta;if(n<0)n=(int)l->count-1;else if(n>=(int)l->count)n=0;
 *changed=n!=i;*next=*changed?l->indices[n]:current;return true;
}

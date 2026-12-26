#include "marvel_original_main_notification_catalog.h"
#include <limits.h>
#include <string.h>
typedef struct Build {
 MarvelOriginalMainNotificationCatalog *c;
 MarvelCorpsCatalogStage corps;
 unsigned char seen[128];
 bool team_declared,vault_declared;
} Build;
static bool field(void*u,const MarvelCookedGlobalField*f){
 Build*b=u;MarvelOriginalMainNotificationCatalog*c=b->c;
 if(!marvel_corps_catalog_field(&b->corps,f))return false;
 if(!f->list&&!strcmp(f->owner,"GameSettings")){
  if(!strcmp(f->name,"TeamRanks")){
   if(b->team_declared||f->kind!=MARVEL_GLOBAL_LIST_COUNT||!f->u.count||f->u.count>128)return false;
   b->team_declared=true;c->team_count=f->u.count;
  }else if(!strcmp(f->name,"CosmicVaultItems")){
   if(b->vault_declared||f->kind!=MARVEL_GLOBAL_LIST_COUNT||!f->u.count||f->u.count>INT32_MAX)return false;
   b->vault_declared=true;c->vault_count=f->u.count;
  }
 }else if(f->list&&!strcmp(f->list,"TeamRanks")&&!strcmp(f->owner,"TeamRank")){
  if(f->index>=c->team_count)return false;
  unsigned q=0;
  if(!strcmp(f->name,"Reward"))q=1;
  else if(!strcmp(f->name,"XPRequirement"))q=2;
  if(q){
   if(f->kind!=MARVEL_GLOBAL_I32||f->width!=1||(b->seen[f->index]&q))return false;
   if(q==1)c->rewards[f->index]=f->u.ints[0];else c->xp[f->index]=f->u.ints[0];
   b->seen[f->index]|=q;
  }
 }
 return true;
}
bool marvel_original_main_notification_catalog_read(MarvelCookedBytes source,MarvelOriginalMainNotificationCatalog*out){
 if(!out||out->ready||!source.data||!source.size)return false;
 MarvelOriginalMainNotificationCatalog c={.source=source};
 Build b={.c=&c,.corps={.ids=c.corps,.unlocking_vault_ids=c.unlocking_vault,.capacity=128}};
 MarvelCookedGameSettingsOps ops={.ctx=&b,.field=field};MarvelCookedStage01Globals g={0};
 MarvelCookedGameSettingsResult eof=marvel_cooked_game_settings_read(source,&ops,&g,NULL);
 MarvelCorpsCatalog catalog={0};const SaveGuid*unlock=NULL;
 if(!b.team_declared||!b.vault_declared||!marvel_corps_catalog_finish(&b.corps,eof,&catalog,&unlock)||
    catalog.ids!=c.corps||unlock!=c.unlocking_vault||!catalog.count)return false;
 for(size_t i=0;i<c.team_count;++i)if(b.seen[i]!=3||c.xp[i]<0)return false;
 c.corps_count=catalog.count;c.ready=true;*out=c;return true;
}
bool marvel_original_main_notification_unspent(const MarvelOriginalMainNotificationCatalog*c,int32_t xp,size_t cubes,size_t spent,bool cheat60,size_t*out){
 if(!c||!c->ready||!out||xp<0||!c->team_count||c->team_count>128||spent>INT32_MAX||cubes>INT32_MAX||c->vault_count>INT32_MAX)return false;
 size_t earned=cubes;
 if(cheat60)earned=c->vault_count;
 else{
  /* #3655 actual first unmet XP in authored order; #424 Reward==1
     for each rank BEFORE resulting rank index. No unlocking mutations. */
  size_t rank=0;while(rank<c->team_count&&xp>=c->xp[rank])++rank;
  for(size_t i=0;i<rank;++i)if(c->rewards[i]==1){if(earned==INT32_MAX)return false;++earned;}
 }
 *out=earned>spent?earned-spent:0;return true;
}

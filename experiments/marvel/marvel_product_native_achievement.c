#include "marvel_product_native_achievement.h"
#include <SDL_cpuinfo.h>
#include <string.h>
static bool owns_manager(void*u,uint64_t id,uint64_t ep){
 MarvelProductNativeAchievement*n=u;return n&&n->core&&n->core->prepared&&n->core->globals->constructed&&ep==n->core->globals->generation&&id==n->manager&&marvel_original_product_messages_owns_achievement_ctor(n->core->messages,id,n->source_lock);
}
static bool steam(void*u,bool*out){MarvelProductNativeAchievement*n=u;return n&&marvel_product_native_core_read_steam(n->core,out);}
static bool cpu(void*u,unsigned*out){MarvelProductNativeAchievement*n=u;int x=SDL_GetCPUCount();if(!n||!out||x<1)return false;*out=(unsigned)x;return true;}
static bool read_saves(MarvelProductNativeAchievement*n,const MarvelProductAchievementRow*r,size_t count,bool write){
 MarvelProductInitialSaveOwner*s=n->core->saves;
 if(!s||!s->lock||s->count!=2||s->player_count!=4||!s->loaded||s->globals->data->engine.save_slots!=1||r!=n->owner->rows||count!=35||SDL_LockMutex(s->lock))return false;
 bool ok=true;
 /* UGC and Settings derive SaveBase, not StatsAchievementsSave. Four
  * actual GameSave rows derive PlayerSave -> StatsAchievementsSave;
  * source StatsAndAchievementEnabled is SaveSlots <= 1. */
 for(size_t i=0;i<4&&ok;++i){
  MarvelSourceSaveGame*p=(MarvelSourceSaveGame*)s->player_rows[i];
  if(!p||!marvel_product_initial_save_owns_player(s,i,p,s->player_receipts[i])||!p->source_achievement_map){ok=false;break;}
  if(write&&p->source_achievement_count){ok=false;break;}
  for(size_t j=0;j<count&&ok;++j){
   if(!r[j].name||!r[j].id){ok=false;break;}
   if(write){p->source_achievement_key[j]=r[j].name;p->source_achievement_state[j]=0;++p->source_achievement_count;}
   else if(p->source_achievement_key[j]!=r[j].name)ok=false;
  }
  if(p->source_achievement_count!=count)ok=false;
 }
 if(SDL_UnlockMutex(s->lock))ok=false;
 return ok;
}
static bool init_saves(void*u,const MarvelProductAchievementRow*r,size_t count,size_t*out){MarvelProductNativeAchievement*n=u;if(!n||!out||n->save_count||!marvel_product_global_services_step_current(n->core->globals,MARVEL_GLOBAL_ACHIEVEMENTS_INIT)||!read_saves(n,r,count,true))return false;*out=n->save_count=4;return true;}
static bool owns_saves(void*u,size_t count){MarvelProductNativeAchievement*n=u;return n&&count==4&&n->save_count==count&&read_saves(n,n->owner->rows,35,false);}
static bool dlc(void*u,const MarvelStage01CharacterInfo*c,bool*out){
 MarvelProductNativeAchievement*n=u;const MarvelCookedRoleField*f=c?marvel_stage01_character_info_field(c,"DLCRequirement"):NULL;
 if(!n||!out||!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;
 if(!f->value.text[0].size){*out=true;return true;}
 return n->core->globals->data->ops->read_source_dlc_unlocked(n->core->globals->data->ops->ctx,f->value.text[0],out);
}
static bool register_callback(void*u,uint64_t id,unsigned i,uint64_t*out){
 MarvelProductNativeAchievement*n=u;MarvelProductGlobalServices*g=n->core->globals;
 if(!out||i>=2||n->callbacks[i]||id!=n->manager||!marvel_product_global_services_step_current(g,MARVEL_GLOBAL_ACHIEVEMENTS_INIT)||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial!=UINT64_MAX;if(ok)*out=n->callbacks[i]=++*g->serial;return marvel_product_global_services_identity_end(g)&&ok;
}
static bool callback_owns(void*u,uint64_t id,unsigned i,uint64_t value){MarvelProductNativeAchievement*n=u;return n&&id==n->manager&&i<2&&value&&n->callbacks[i]==value;}
bool marvel_product_native_achievement_prepare(MarvelProductNativeAchievement*n,MarvelProductNativeCoreServices*c,MarvelProductAchievementOwner*a,MarvelProductLocalServices*l){
 if(!n||n->prepared||!c||!a||!l||!c->prepared||!c->globals->constructed||!marvel_original_product_messages_achievement_ctor(c->messages,&n->manager,&n->source_lock))return false;
 n->core=c;n->owner=a;n->local=l;
 n->ops=(MarvelProductAchievementOps){n,owns_manager,steam,cpu,init_saves,owns_saves,dlc,register_callback,callback_owns};
 if(!marvel_product_achievement_prepare_existing_ctor(a,&n->ops,c->globals,l,c->globals->game,n->manager,c->globals->generation,c->globals->serial,n->source_lock,c->messages,marvel_original_product_messages_owns_achievement_ctor)||!marvel_original_product_messages_bind_achievement(c->messages,a))return false;
 n->prepared=true;return true;
}

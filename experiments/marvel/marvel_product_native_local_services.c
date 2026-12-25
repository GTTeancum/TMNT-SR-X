#include "marvel_product_native_local_services.h"
#include "marvel_source_sha256.h"
#include <windows.h>
#include <nxdk/mount.h>
#include <stdio.h>
#include <string.h>
static bool live(const MarvelProductNativeLocalServices*p){return p&&p->prepared&&p->source&&p->core&&p->core->prepared&&p->core->globals&&p->core->globals->prepared&&!p->core->globals->failed&&p->local&&p->source->owns_actual_application(p->source->ctx,p->core->globals,p->core->globals->generation);}
static bool epoch(void*u,uint64_t g){MarvelProductNativeLocalServices*p=u;return live(p)&&g==p->core->globals->generation;}
static bool current(void*u,MarvelSourceGlobalBootStep step){MarvelProductNativeLocalServices*p=u;return live(p)&&marvel_product_global_services_step_current(p->core->globals,step);}
static bool steam(void*u,bool*out){MarvelProductNativeLocalServices*p=u;return live(p)&&marvel_product_native_core_read_steam(p->core,out);}
static uint32_t le32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static uint64_t le64(const uint8_t*p){return le32(p)|(uint64_t)le32(p+4)<<32;}
static bool source_absence(MarvelProductNativeLocalServices*p){
 /* Independent source full original user archive inventory, not the
  * handpicked native DVD. Approved exact complete source manifest hash. */
 static const uint8_t sha[32]={0x75,0x89,0x93,0x31,0x22,0x3a,0x78,0x87,0xb5,0xb3,0xdf,0x6f,0x20,0x0b,0x77,0xc4,0x7a,0x0b,0xe0,0x11,0xe9,0x0c,0x3c,0x38,0x9c,0x98,0xd6,0x6a,0x19,0x4b,0x0a,0xf1};
 static const uint8_t archive[32]={0xfa,0xe3,0x7d,0x5d,0xd7,0x01,0xa7,0x5e,0x32,0x0e,0xe9,0x34,0x67,0x4c,0x87,0x90,0xc9,0xe3,0xda,0x63,0xb9,0x46,0x10,0x52,0x55,0x8b,0x1f,0x18,0xb0,0x78,0x50,0xd8};
 uint8_t got[32];
 if(!p->absence_admitted){
  FILE*f=fopen("D:\\MarvelNative\\manifest\\OriginalAssetPacksAbsence.mapa","rb");if(!f)return false;
  bool ok=fread(p->absence,1,sizeof p->absence,f)==sizeof p->absence;uint8_t extra;ok=ok&&fread(&extra,1,1,f)==0&&!ferror(f);if(fclose(f)||!ok)return false;
 }
 marvel_source_sha256(p->absence,sizeof p->absence,got);
 const uint8_t*b=p->absence;
 if(memcmp(got,sha,32)||memcmp(b,"MAPA",4)||le32(b+4)!=1||memcmp(b+8,archive,32)||le32(b+72)!=3023||le32(b+76)!=753||
 le64(b+80)!=UINT64_C(509833045)||le64(b+88)!=UINT64_C(458875159)||le32(b+96)!=18||memcmp(b+100,"Content/AssetPacks",18)||le32(b+118)!=1)return false;
 p->absence_admitted=true;return true;
}
static bool folder(void*u,bool*original,bool*native){
 MarvelProductNativeLocalServices*p=u;if(!live(p)||!original||!native||!current(p,MARVEL_GLOBAL_DEFAULT_ASSET_PACKS)||!source_absence(p)||!nxIsDriveMounted('D'))return false;
 *original=false;SetLastError(ERROR_SUCCESS);DWORD a=GetFileAttributesA("D:\\Marvel\\AssetPacks");
 if(a!=INVALID_FILE_ATTRIBUTES){*native=true;return true;}
 if(GetLastError()!=ERROR_FILE_NOT_FOUND)return false;*native=false;return true;
}
static bool language(void*u,bool voice,const char**out){
 MarvelProductNativeLocalServices*p=u;if(!live(p)||!out)return false;MarvelProductFrontendContentOwner*f=p->core->globals->frontend;
 if(!f||!f->loc_ready||!f->loc.initialized||f->loc.selected<0||f->loc.selected>=13||
 !marvel_product_frontend_loc_owns(f,f->loc_receipt))return false;
 /* Original LocManager.VoiceOverLanguageName CLR null: complete original
  * Game/ParisEngine setter occurrence scan finds no calls. Init sets
  * current language only; source FindPackByLanguage(null) traverses the
  * actual empty source asset dictionary and returns null. */
 if(voice){*out=NULL;return true;}
 *out=marvel_original_loc_languages[f->loc.selected].id;return *out!=NULL;
}
static bool debug_packs(void*u,size_t*out){
 MarvelProductNativeLocalServices*p=u;if(!live(p)||!out||!p->core->platform->no_startup_args||!p->core->debug_epic->debug_initialized)return false;
 /* Actual GameInfoBase .cctor initializes empty DebugAssetPackPaths list;
  * true native no startup arguments and source debug config absent. */
 *out=0;return true;
}
static uint64_t*slot(MarvelProductNativeLocalServices*p,MarvelSourceGlobalBootStep step){
 switch(step){
 case MARVEL_GLOBAL_STATS_ADD:case MARVEL_GLOBAL_STATS_INIT:return &p->stats;
 case MARVEL_GLOBAL_LEADERBOARDS:return &p->leaderboards;
 case MARVEL_GLOBAL_ANALYTICS_INIT:return &p->analytics;
 case MARVEL_GLOBAL_NETWORK_MESSAGE_INIT:return &p->network_messages;
 case MARVEL_GLOBAL_ASSET_PACKS_CREATE:case MARVEL_GLOBAL_ASSET_PACKS_ENABLE:case MARVEL_GLOBAL_DEFAULT_ASSET_PACKS:case MARVEL_GLOBAL_TEXT_LANGUAGE_PACK:case MARVEL_GLOBAL_VO_LANGUAGE_PACK:return &p->packs;
 case MARVEL_GLOBAL_IAP_INIT:return &p->iap;
 default:return NULL;}
}
static bool can_create(MarvelSourceGlobalBootStep v){
 return v==MARVEL_GLOBAL_STATS_ADD||v==MARVEL_GLOBAL_LEADERBOARDS||v==MARVEL_GLOBAL_ANALYTICS_INIT||v==MARVEL_GLOBAL_NETWORK_MESSAGE_INIT||v==MARVEL_GLOBAL_ASSET_PACKS_CREATE||v==MARVEL_GLOBAL_IAP_INIT;
}
static bool target(void*u,MarvelSourceGlobalBootStep step,uint64_t*out){
 MarvelProductNativeLocalServices*p=u;if(!live(p)||!out)return false;
 if(step==MARVEL_GLOBAL_ADD_GAME_PACKETS||step==MARVEL_GLOBAL_NETWORK_CHANNELS){
  if(!p->core->network->prepared||!p->core->network->manager)return false;*out=p->core->network->manager;return true;
 }
 if(step==MARVEL_GLOBAL_PRIORITY_LIST){*out=p->core->process->paris;return *out!=0;}
 if(step==MARVEL_GLOBAL_GAMEINFO_INIT){ /* normally direct actual source singleton owner */
  MarvelProductGlobalServices*g=p->core->globals;if(!g->source_singletons||!g->source_singletons->game_info)return false;*out=g->source_singletons->game_info;return true;
 }
 uint64_t*s=slot(p,step);if(!s)return false;
 if(!*s){
  if(!can_create(step)||!current(p,step)||!marvel_product_global_services_identity_begin(p->core->globals))return false;
  bool ok=*p->core->globals->serial<UINT64_MAX;if(ok)*s=++*p->core->globals->serial;
  if(!marvel_product_global_services_identity_end(p->core->globals)||!ok)return false;
 }
 *out=*s;return *out!=0;
}
static bool outer(void*u,MarvelSourceGlobalBootStep s,uint64_t v){MarvelProductNativeLocalServices*p=u;return live(p)&&v&&p->source->owns_actual_outer_visit(p->source->ctx,s,v);}
bool marvel_product_native_local_prepare(MarvelProductNativeLocalServices*p,const MarvelProductNativeLocalOps*o,MarvelProductNativeCoreServices*c,MarvelProductLocalServices*l){
 if(!p||p->prepared||!o||!c||!c->prepared||!c->globals||!c->globals->constructed||!l||!c->network||!c->network->prepared||!o->owns_actual_application||!o->owns_actual_outer_visit)return false;
 *p=(MarvelProductNativeLocalServices){.source=o,.core=c,.local=l,.prepared=true};
 p->ops=(MarvelProductLocalServicesOps){p,epoch,current,steam,folder,language,debug_packs,target,outer};
 return live(p)&&marvel_product_local_services_prepare(l,&p->ops,c->network,c->globals->generation);
}

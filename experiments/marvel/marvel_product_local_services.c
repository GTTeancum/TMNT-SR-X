#include "marvel_product_local_services.h"
#include <string.h>
/* Source StatsData..cctor base row followed by GameStats..cctor source rows. */
static const MarvelProductStatInfo stat_rows[]={
 {"STAT_TIMEPLAYED",1},{"STAT_NB_DEATH",0},{"STAT_NB_TEAM_ASSIST",0},
 {"STAT_NB_HEROES_MAXED_OUT",0},{"STAT_NB_TEAM_LEVEL",0},{"STAT_NB_MAX_COMBO",0},
 {"STAT_NB_COSMIC_VAULT_ITEM",0},{"STAT_NB_COSMIC_CUBE_STAGE",0},{"STAT_NB_GAMES_COMPLETED",0},
 {"STAT_NB_CAPTAIN_AMERICA_DEFLECTS",0},{"STAT_NB_PHYLA_VELL_TELEPORTS",0},
 {"STAT_NB_CGR_GUNS_KO",0},{"STAT_NB_NOVA_BLAST_KO",0},{"STAT_NB_BRB_HAMMER_KO",0},
 {"STAT_NB_ROCKET_GRENADE_KO",0},{"STAT_NB_PHOENIX_FIRE_DASH_KO",0},
 {"STAT_NB_STORM_ELEC_ABSORB_ATK",0},{"STAT_NB_BLACK_PANTHER_PARRIES",0},
 {"STAT_NB_IRON_MAN_CHARGED_TRAPS",0}};
static bool fail(MarvelProductLocalServices*s){if(s)s->failed=true;return false;}
static bool live(const MarvelProductLocalServices*s){return s&&s->prepared&&!s->failed&&s->epoch&&s->ops&&s->ops->owns_epoch(s->ops->ctx,s->epoch);}
static bool steam_absent(const MarvelProductLocalServices*s){bool initialized;return s->ops->read_steam_initialized(s->ops->ctx,&initialized)&&!initialized;}
bool marvel_product_local_services_prepare(MarvelProductLocalServices*s,const MarvelProductLocalServicesOps*o,MarvelProductLocalNetwork*n,uint64_t epoch){
 if(!s||s->prepared||s->failed||!epoch||!o||!n||!o->owns_epoch||!o->owns_reached_step||!o->read_steam_initialized||
    !o->source_asset_pack_folder||!o->source_language||!o->source_debug_pack_count||!o->owns_target||!o->owns_outer_visit||
    !o->owns_epoch(o->ctx,epoch))return false;
 *s=(MarvelProductLocalServices){.ops=o,.network=n,.epoch=epoch,.prepared=true};return true;
}
bool marvel_product_local_services_supports(MarvelSourceGlobalBootStep v){
 switch(v){
 case MARVEL_GLOBAL_STATS_ADD:case MARVEL_GLOBAL_STATS_INIT:case MARVEL_GLOBAL_ANALYTICS_INIT:case MARVEL_GLOBAL_LEADERBOARDS:
 case MARVEL_GLOBAL_NETWORK_MESSAGE_INIT:case MARVEL_GLOBAL_GAMEINFO_INIT:case MARVEL_GLOBAL_ASSET_PACKS_CREATE:
 case MARVEL_GLOBAL_ASSET_PACKS_ENABLE:case MARVEL_GLOBAL_DEFAULT_ASSET_PACKS:case MARVEL_GLOBAL_TEXT_LANGUAGE_PACK:
 case MARVEL_GLOBAL_VO_LANGUAGE_PACK:case MARVEL_GLOBAL_ADD_GAME_PACKETS:case MARVEL_GLOBAL_NETWORK_CHANNELS:
 case MARVEL_GLOBAL_IAP_INIT:case MARVEL_GLOBAL_PRIORITY_LIST:return true;
 default:return false;}
}
bool marvel_product_local_services_visit(void*u,MarvelSourceGlobalBootStep v,uint64_t*out){
 MarvelProductLocalServices*s=u;uint64_t target=0;
 if(!live(s)||!out||!marvel_product_local_services_supports(v)||s->receipt[v]||
    !s->ops->owns_reached_step(s->ops->ctx,v)||!s->ops->owns_target(s->ops->ctx,v,&target)||!target)return fail(s);
 switch(v){
 case MARVEL_GLOBAL_STATS_ADD:
   /* StatsManagerBase constructor initializes dummy/default flag and adds
    * StatsData before Paris.Initialize appends the game's stat array. */
   s->dummy=(MarvelProductStatInfo){"DUMMY",1};s->can_update_stats=true;
   memcpy(s->stats,stat_rows,sizeof stat_rows);s->stat_count=sizeof stat_rows/sizeof stat_rows[0];break;
 case MARVEL_GLOBAL_STATS_INIT:
   /* Base sets Initialized; derived Steam guard returns with derived
    * _ready=false if the actual native Steam provider is uninitialized. */
   if(s->stat_count!=19||!steam_absent(s))return fail(s);
   s->stats_initialized=true;break;
 case MARVEL_GLOBAL_LEADERBOARDS:
   /* Original constructor owns empty list; Init clears it; platform getter
    * LeaderboardImplemented true; actual authored LeaderboardData empty. */
   s->leaderboards_initialized=true;break;
 case MARVEL_GLOBAL_ANALYTICS_INIT:
   /* Original getter lazily creates actual source stack/lock and
    * auto-reset unsignaled gate. Init itself is a literal ret. */
   s->analytics_gate=SDL_CreateSemaphore(0);s->analytics_lock=SDL_CreateMutex();
   if(!s->analytics_gate||!s->analytics_lock)return fail(s);
   s->analytics_initialized=true;break;
 case MARVEL_GLOBAL_NETWORK_MESSAGE_INIT:
 case MARVEL_GLOBAL_GAMEINFO_INIT:
 case MARVEL_GLOBAL_PRIORITY_LIST:
   /* Original reached literal-ret routines, actual target required. */
   break;
 case MARVEL_GLOBAL_ASSET_PACKS_CREATE:
   /* Source constructor new dictionary and enabled list, initially empty. */
   s->asset_packs_created=true;break;
 case MARVEL_GLOBAL_ASSET_PACKS_ENABLE:
   if(!s->asset_packs_created)return fail(s);s->asset_packs_enabled=true;break;
 case MARVEL_GLOBAL_DEFAULT_ASSET_PACKS:{
   size_t debug;bool original_exists,native_exists;
   if(!s->asset_packs_enabled||!s->ops->source_debug_pack_count(s->ops->ctx,&debug)||debug||
      !s->ops->source_asset_pack_folder(s->ops->ctx,&original_exists,&native_exists)||original_exists||native_exists)return fail(s);
   /* Actual missing source default folder => no LoadPack calls. */
   s->packs_checked=true;break;}
 case MARVEL_GLOBAL_TEXT_LANGUAGE_PACK:
 case MARVEL_GLOBAL_VO_LANGUAGE_PACK:{
   bool voice=v==MARVEL_GLOBAL_VO_LANGUAGE_PACK;
   const char*language=0;
   if(!s->packs_checked||s->loaded_packs||!s->ops->source_language(s->ops->ctx,voice,&language)||!language)return fail(s);
   /* Original FindPackByLanguage returns null on empty source dictionary;
    * EnablePack(null, flag) returns without changing ShouldReload. */
   if(voice)s->voice_language=language;else s->text_language=language;break;}
 case MARVEL_GLOBAL_ADD_GAME_PACKETS:
   if(!marvel_product_local_network_add_game_packets(s->network))return fail(s);break;
 case MARVEL_GLOBAL_NETWORK_CHANNELS:
   if(!marvel_product_local_network_assign_channels(s->network))return fail(s);break;
 case MARVEL_GLOBAL_IAP_INIT:
   /* Original empty purchase list. Init sets needRefresh=true; source
    * UpdateIAP returns before querying stores if Steam uninitialized. */
   if(!steam_absent(s))return fail(s);s->iap_initialized=true;s->iap_needs_refresh=true;break;
 default:return fail(s);}
 *out=s->receipt[v]=target;return marvel_product_local_services_owns(s,v,target);
}
bool marvel_product_local_services_owns(void*u,MarvelSourceGlobalBootStep v,uint64_t r){
 MarvelProductLocalServices*s=u;uint64_t target=0;
 if(!live(s)||!marvel_product_local_services_supports(v)||!r||s->receipt[v]!=r||
    !s->ops->owns_target(s->ops->ctx,v,&target)||target!=r)return false;
 switch(v){
 case MARVEL_GLOBAL_STATS_ADD:return s->stat_count==19&&s->can_update_stats;
 case MARVEL_GLOBAL_STATS_INIT:return s->stats_initialized&&!s->stats_ready&&steam_absent(s);
 case MARVEL_GLOBAL_LEADERBOARDS:return s->leaderboards_initialized&&!s->leaderboards;
 case MARVEL_GLOBAL_ANALYTICS_INIT:return s->analytics_initialized&&s->analytics_gate&&s->analytics_lock&&!s->analytics_stack;
 case MARVEL_GLOBAL_ASSET_PACKS_CREATE:return s->asset_packs_created;
 case MARVEL_GLOBAL_ASSET_PACKS_ENABLE:return s->asset_packs_enabled;
 case MARVEL_GLOBAL_DEFAULT_ASSET_PACKS:return s->packs_checked&&!s->loaded_packs&&!s->enabled_packs&&!s->pack_should_reload;
 case MARVEL_GLOBAL_TEXT_LANGUAGE_PACK:return s->text_language&&!s->enabled_packs;
 case MARVEL_GLOBAL_VO_LANGUAGE_PACK:return s->voice_language&&!s->enabled_packs;
 case MARVEL_GLOBAL_ADD_GAME_PACKETS:return s->network->game_packets_added&&s->network->packet_count==22;
 case MARVEL_GLOBAL_NETWORK_CHANNELS:return marvel_product_local_network_boot_ready(s->network);
 case MARVEL_GLOBAL_IAP_INIT:return s->iap_initialized&&s->iap_needs_refresh&&!s->purchases&&steam_absent(s);
 default:return true;}
}
bool marvel_product_local_services_read_packs_enabled(void*u,bool*out){
 MarvelProductLocalServices*s=u;if(!live(s)||!out||!s->asset_packs_created)return false;*out=s->asset_packs_enabled;return true;
}
bool marvel_product_local_services_iap_tick(MarvelProductLocalServices*s,uint64_t visit){
 /* Actual source outer IAP Tick enumerates retained empty list; UpdateIAP
  * with needRefresh and Steam false returns before any purchase query. */
 return live(s)&&visit&&s->iap_initialized&&!s->purchases&&s->iap_needs_refresh&&steam_absent(s)&&
     s->ops->owns_outer_visit(s->ops->ctx,MARVEL_GLOBAL_IAP_INIT,visit);
}

bool marvel_product_local_services_leaderboards_tick(MarvelProductLocalServices*s,uint64_t visit){
 return live(s)&&visit&&s->leaderboards_initialized&&!s->leaderboards&&steam_absent(s)&&
    s->ops->owns_outer_visit(s->ops->ctx,MARVEL_GLOBAL_LEADERBOARDS,visit);
}

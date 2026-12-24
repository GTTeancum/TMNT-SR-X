/* Host source fixture over exact actual original typed Engine/Game.
 * No actual network service, user action, legal consent or production context. */
#include "marvel_product_local_network.h"
#include "marvel_product_local_services.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
typedef struct F{MarvelCookedBytes e,g; const char*source_folder; MarvelSourceGlobalBootStep reached;} F;
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
static bool settings(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen){F*f=u;return gen==7&&e.data==f->e.data&&e.size==f->e.size&&g.data==f->g.data&&g.size==f->g.size;}
static bool provider(void*u,bool*b){assert(u);*b=false;return true;}
static bool mgr(void*u,uint64_t id){return u&&id==9;}
static bool login(void*u,uint64_t id,bool request){return mgr(u,id)&&!request;}
static bool channel(void*u,uint64_t id,unsigned c){return mgr(u,id)&&c==1;}
static bool tick(void*u,uint64_t id,uint64_t v,float dt){return mgr(u,id)&&v&&dt>0;}
static bool players(void*u,size_t*n,bool*b){assert(u);*n=1;*b=false;return true;}
static bool loading(void*u,bool*b){assert(u);*b=false;return true;}
static bool packet(void*u,uint64_t id,uint64_t v,unsigned p,const void*b,bool reliable,const void*r){
 return mgr(u,id)&&v&&p==14&&b&&reliable&&!r;
}
static bool epoch(void*u,uint64_t e){return u&&e==7;}
static bool step(void*u,MarvelSourceGlobalBootStep s){return ((F*)u)->reached==s;}
static bool folder(void*u,bool*source,bool*native){F*f=u;struct stat st;assert(f->source_folder);*source=stat(f->source_folder,&st)==0;*native=*source;return true;}
static bool language(void*u,bool voice,const char**out){assert(u);(void)voice;*out="English";return true;}
static bool debugpacks(void*u,size_t*n){assert(u);*n=0;return true;}
static bool target(void*u,MarvelSourceGlobalBootStep s,uint64_t*out){assert(u);*out=(uint64_t)s+100;return true;}
static bool outer(void*u,MarvelSourceGlobalBootStep s,uint64_t v){return u&&v&&s<MARVEL_GLOBAL_BOOT_COUNT;}
static void visit(F*f,MarvelProductLocalServices*s,MarvelSourceGlobalBootStep v){
 f->reached=v;uint64_t r=0;assert(marvel_product_local_services_visit(s,v,&r)&&r==(uint64_t)v+100&&marvel_product_local_services_owns(s,v,r));
}
int main(int argc,char**argv){
 assert(argc==4);F f={.e=file(argv[1]),.g=file(argv[2]),.source_folder=argv[3]};
 MarvelProductLocalNetworkOps op={&f,settings,provider,mgr,mgr,mgr,login,channel,tick,players,loading,packet};
 MarvelProductLocalNetwork n={0};uint64_t seq=10;
 assert(marvel_product_local_network_prepare(&n,&op,f.e,f.g,7,9,&seq)&&n.packet_count==20);
 assert(marvel_product_local_network_login(&n,false)&&n.eos_logging_in&&!n.eos_logged_in);
 MarvelProductLocalServices service={0};
 MarvelProductLocalServicesOps so={&f,epoch,step,provider,folder,language,debugpacks,target,outer};
 assert(marvel_product_local_services_prepare(&service,&so,&n,7));
 visit(&f,&service,MARVEL_GLOBAL_STATS_ADD);visit(&f,&service,MARVEL_GLOBAL_STATS_INIT);
 assert(service.stat_count==19&&service.stats[0].source_type==1&&service.stats[18].source_type==0&&service.stats_initialized&&!service.stats_ready);
 visit(&f,&service,MARVEL_GLOBAL_LEADERBOARDS);visit(&f,&service,MARVEL_GLOBAL_ANALYTICS_INIT);
 visit(&f,&service,MARVEL_GLOBAL_NETWORK_MESSAGE_INIT);visit(&f,&service,MARVEL_GLOBAL_GAMEINFO_INIT);
 visit(&f,&service,MARVEL_GLOBAL_ASSET_PACKS_CREATE);visit(&f,&service,MARVEL_GLOBAL_ASSET_PACKS_ENABLE);
 bool enabled=false;assert(marvel_product_local_services_read_packs_enabled(&service,&enabled)&&enabled);
 visit(&f,&service,MARVEL_GLOBAL_DEFAULT_ASSET_PACKS);visit(&f,&service,MARVEL_GLOBAL_TEXT_LANGUAGE_PACK);visit(&f,&service,MARVEL_GLOBAL_VO_LANGUAGE_PACK);
 assert(!service.loaded_packs&&!service.enabled_packs&&!service.pack_should_reload);
 visit(&f,&service,MARVEL_GLOBAL_ADD_GAME_PACKETS);visit(&f,&service,MARVEL_GLOBAL_NETWORK_CHANNELS);
 assert(marvel_product_local_network_boot_ready(&n));
 visit(&f,&service,MARVEL_GLOBAL_IAP_INIT);visit(&f,&service,MARVEL_GLOBAL_PRIORITY_LIST);
 assert(marvel_product_local_services_iap_tick(&service,1)&&marvel_product_local_services_leaderboards_tick(&service,1));
 assert(service.iap_needs_refresh&&!service.purchases);
 SDL_DestroySemaphore(service.analytics_gate);SDL_DestroyMutex(service.analytics_lock);
 for(size_t i=0;i<n.channel_count;i++)printf("source network channel %u: %.*s\n",n.channels[i].channel,(int)n.channels[i].source_name.size,n.channels[i].source_name.data);
 assert(strcmp(n.read_writers[17].original_type,n.read_writers[20].original_type)==0&&n.read_writers[17].identity!=n.read_writers[20].identity);
 assert(marvel_product_local_network_set_channel(&n,1));
 bool connected=true;assert(marvel_product_local_network_connected(&n,&connected)&&!connected);
 int actual_fixture_payload=1;
 assert(marvel_product_local_network_write(&n,1,14,&actual_fixture_payload,true,NULL)&&n.packet_requests==1&&!n.packet_writes);
 assert(marvel_product_local_network_tick(&n,1,.016f)&&n.auto_connect_visits==1);
 assert(!n.regular.count&&!n.reliable.count&&!n.eos_logged_in);
 SDL_DestroyMutex(n.member_lock);SDL_DestroyMutex(n.friend_lock);SDL_DestroyMutex(n.regular.in_use);SDL_DestroyMutex(n.reliable.in_use);
 free((void*)f.e.data);free((void*)f.g.data);puts("actual typed source channels/22 source packet instances, disconnected no-write PASS");return 0;
}

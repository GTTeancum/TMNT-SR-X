/* Host source lifecycle/manifest fixture only. Never a NativeApp provider. */
#include "marvel_product_local_services.h"
#include "marvel_original_manifest_files.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture {MarvelSourceGlobalBootStep step;unsigned reached,pack_checks,ids;bool authentic,folder;uint64_t epoch;} Fixture;
static bool owns(void*u,uint64_t v){Fixture*f=u;return f->authentic&&v==f->epoch;}
static bool current(void*u,MarvelSourceGlobalBootStep v){Fixture*f=u;return f->authentic&&f->step==v;}
static bool steam(void*u,bool*out){(void)u;*out=false;return true;}
static bool folder(void*u,bool*original,bool*native){Fixture*f=u;if(f->step!=MARVEL_GLOBAL_DEFAULT_ASSET_PACKS)return false;*original=f->folder;*native=false;++f->pack_checks;return true;}
static bool lang(void*u,bool voice,const char**out){Fixture*f=u;if(f->step!=(voice?MARVEL_GLOBAL_VO_LANGUAGE_PACK:MARVEL_GLOBAL_TEXT_LANGUAGE_PACK))return false;*out=voice?NULL:"en";return true;}
static bool debug(void*u,size_t*out){Fixture*f=u;if(f->step!=MARVEL_GLOBAL_DEFAULT_ASSET_PACKS)return false;*out=0;return true;}
static bool target(void*u,MarvelSourceGlobalBootStep v,uint64_t*out){Fixture*f=u;return f->authentic&&v>=MARVEL_GLOBAL_ASSET_PACKS_CREATE&&v<=MARVEL_GLOBAL_VO_LANGUAGE_PACK&&(*out=101);}
static bool outer(void*u,MarvelSourceGlobalBootStep v,uint64_t q){(void)u;(void)v;(void)q;return false;}
static bool ids(void*u,uint64_t m,uint64_t*d,uint64_t*l){Fixture*f=u;if(f->step!=MARVEL_GLOBAL_ASSET_PACKS_CREATE||m!=101||*d||*l||f->ids)return false;*d=102;*l=103;f->ids++;return true;}
static bool late(void*u,const MarvelSourceAssetPackManager*m){Fixture*f=u;return f->authentic&&f->reached==5&&f->pack_checks==1&&!f->folder&&m->identity==101&&m->loaded.identity==102&&m->enabled.identity==103;}
static bool log_read(void*u,bool*enabled,bool*assets){Fixture*f=u;if(!f->authentic)return false;*enabled=false;*assets=false;return true;}
/* Isolated fixture: unrelated network steps must never execute. */
bool marvel_product_local_network_add_game_packets(MarvelProductLocalNetwork*n){(void)n;assert(0);return false;}
bool marvel_product_local_network_assign_channels(MarvelProductLocalNetwork*n){(void)n;assert(0);return false;}
bool marvel_product_local_network_boot_ready(const MarvelProductLocalNetwork*n){(void)n;assert(0);return false;}
static void visit(Fixture*f,MarvelProductLocalServices*s,MarvelSourceGlobalBootStep v){
 uint64_t id=0;f->step=v;assert(marvel_product_local_services_visit(s,v,&id)&&id==101);++f->reached;
}
int main(int argc,char**argv){
 assert(argc==2);
 Fixture f={.authentic=true,.epoch=7};MarvelProductLocalServices s={0};MarvelProductLocalNetwork n={0};
 MarvelProductLocalServicesOps ops={&f,owns,current,steam,folder,lang,debug,target,outer,ids,late,log_read};
 const char *replacement=NULL;
 assert(marvel_product_local_services_prepare(&s,&ops,&n,7));
 assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));
 visit(&f,&s,MARVEL_GLOBAL_ASSET_PACKS_CREATE);
 assert(&s.pack_manager.loaded!=(const void*)&s.pack_manager.enabled&&s.pack_manager.loaded.identity==102&&s.pack_manager.enabled.identity==103);
 assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));
 visit(&f,&s,MARVEL_GLOBAL_ASSET_PACKS_ENABLE);
 visit(&f,&s,MARVEL_GLOBAL_DEFAULT_ASSET_PACKS);
 assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));
 visit(&f,&s,MARVEL_GLOBAL_TEXT_LANGUAGE_PACK);
 assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));
 visit(&f,&s,MARVEL_GLOBAL_VO_LANGUAGE_PACK);
 assert(marvel_product_local_services_empty_pack_lookup(&s,"Animations\\Enemies\\SwarmerBiter\\SwarmerBiter",&replacement)&&!replacement);
 assert(marvel_product_local_services_empty_pack_lookup(&s,"Animations\\Enemies\\SwarmerBiter\\SwarmerBiterTexture",&replacement)&&!replacement);
 s.pack_manager.enabled.count=1;assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));s.pack_manager.enabled.count=0;
 s.pack_manager.loaded.rows=&s;assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));s.pack_manager.loaded.rows=NULL;
 s.pack_manager.enabled.identity=102;assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));s.pack_manager.enabled.identity=103;
 s.receipt[MARVEL_GLOBAL_VO_LANGUAGE_PACK]=0;assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));s.receipt[MARVEL_GLOBAL_VO_LANGUAGE_PACK]=101;
 f.folder=true;assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));f.folder=false;
 f.authentic=false;assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));f.authentic=true;
 replacement="foreign";assert(!marvel_product_local_services_empty_pack_lookup(&s,"x",&replacement));replacement=NULL;
 bool enabled=true,assets=true;assert(marvel_product_local_services_asset_debug_read(&s,&enabled,&assets)&&!enabled&&!assets);
 /* Separate actual original raw manifest proof. No native disc map or
    synthetic file existence calls. */
 FILE*fp=fopen(argv[1],"rb");assert(fp);assert(!fseek(fp,0,SEEK_END));long z=ftell(fp);assert(z==164660);assert(!fseek(fp,0,SEEK_SET));
 uint8_t*b=malloc((size_t)z);assert(b&&fread(b,1,(size_t)z,fp)==(size_t)z&&fgetc(fp)==EOF&&!ferror(fp)&&!fclose(fp));
 MarvelOriginalManifestIndex idx={0};assert(marvel_original_manifest_index((MarvelCookedBytes){b,(size_t)z},"D:/",&idx)&&idx.count==2979&&idx.rooted_count==48);
 const char* paths[]={
 "D:/Content/Animations/Enemies/SwarmerBiter/SwarmerBiter.zpbn",
 "D:/Content/Animations/Enemies/SwarmerBiter/SwarmerBiterTexture.zpbn",
 "D:/Content/Animations/Enemies/SwarmerBiter/SwarmerBiterTexture.zjson",
 "D:/Content/Animations/Enemies/SwarmerBiter/SwarmerBiterTexture.zxnb",
 "D:/Content/Animations/Enemies/SwarmerBiter/swarmerbiter.zpbn"};
 bool want[]={true,false,false,true,false};
 for(unsigned i=0;i<5;i++){bool v=!want[i];assert(marvel_original_manifest_contains(&idx,paths[i],&v)&&v==want[i]);}
 marvel_original_manifest_index_release(&idx);free(b);
 puts("PASS source pack constructor + actual ordered source fixture (2 named misses/11 negatives), original manifest 2979 entries/48 rooted/5 exact named probes");
}

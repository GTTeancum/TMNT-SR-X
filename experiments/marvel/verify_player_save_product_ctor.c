/* Host exact real source catalog/settings/StageData input. Native missing
 * slot and global message provider are isolated test owners, never actual
 * EULA acceptance or real user save mutation. */
#include "marvel_stage01_source_save_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
static bool inventory(void*ctx,uint64_t m,uint64_t content,const MarvelStage01CharacterInfo *const *rows,size_t n)
{(void)ctx;return m&&content&&rows&&n==15;}
static bool missing(void*ctx,uint64_t storage,uint64_t gen,unsigned player,unsigned slot)
{(void)ctx;return storage==11&&gen==1&&player<4&&slot==0;}
static bool owners(void*ctx,const MarvelSourceCharacterCatalog*c,const MarvelStageDataCatalogOwner*s,const MarvelSourceSaveSettings*g)
{(void)ctx;return c&&c->sealed&&s&&s->live&&g&&g->ready;}
typedef struct Host {unsigned messages;MarvelSourceSaveOwner*current;} Host;
static bool done(void*ctx,uint64_t id){Host*h=ctx;
 assert(h&&h->current&&h->current->save.id==id&&h->current->save.request_load&&!h->current->save.loaded&&!h->current->save.ready);
 ++h->messages;return true;
}
static bool hero_catalog(void*ctx,const MarvelSourceCharacterCatalog*c){return ctx==c&&c->sealed&&c->count==15;}

static bool cheat(void*ctx,unsigned id,bool*out){(void)ctx;assert(id==51||id==52);*out=false;return true;}
static bool dlc(void*ctx,MarvelCookedBytes id,bool*out){(void)ctx;assert(id.size);*out=false;return true;}
int main(int argc,char**argv){
 assert(argc==18);MarvelSourceSaveSettings gs;assert(marvel_source_save_settings_read(file(argv[1]),&gs));
 uint64_t serial=100;MarvelStageDataCatalogOwner sc={0};MarvelStageDataObject stages[64];
 MarvelStage01CharacterInfo*c=calloc(15,sizeof*c);const MarvelStage01CharacterInfo*rows[15];assert(c);
 for(unsigned i=0;i<15;++i){MarvelCookedRoleField*f=calloc(512,sizeof*f);assert(f);
 assert(marvel_stage01_character_info_decode(file(argv[3+i]),1000+i,11,f,512,c+i));rows[i]=c+i;}
 MarvelSourceCharacterCatalog cat={0};assert(marvel_source_character_catalog_load(&cat,10,11,rows,15,inventory,NULL));
 Host h={0};MarvelSourceSaveOps ops={.ctx=&h,.owns_missing_native_slot=missing,.owns_catalog=owners,.send_original_done_loading9=done,.read_cheat_active=cheat,.read_original_dlc_unlocked=dlc};
 MarvelSourceSaveOwner save[4]={0};
 for(unsigned s=0;s<4;++s){
   assert(marvel_source_save_product_ctor_begin(save+s,&ops,&serial,11,1,s,0,&gs));
   const uint64_t id=save[s].save.id;assert(id&&save[s].source_version==7&&!save[s].live&&!save[s].save.catalog&&!save[s].save.stages);
   assert(marvel_source_save_product_ctor_finish(save+s,&serial,&cat,&cat,hero_catalog));
   assert(save[s].save.id==id&&save[s].save.hero_count==15&&save[s].save.vibration&&save[s].save.save_disabled&&
          !save[s].save.loaded&&!save[s].save.request_load&&!save[s].save.accepted_eula&&!save[s].save.stages&&!save[s].save.stage_count);
   for(unsigned p=0;p<s;++p){assert(save[p].save.id!=id);for(unsigned i=0;i<15;++i)assert(save[p].save.heroes[i].id!=save[s].save.heroes[i].id);}
 }
 assert(!h.messages);assert(marvel_stage_data_catalog_capture(&sc,file(argv[2]),stages,64,&serial));
 for(unsigned s=0;s<4;++s){uint64_t id=save[s].save.id,hero=save[s].save.heroes[0].id;
   assert(marvel_source_save_product_request(save+s,&sc)&&save[s].save.request_load&&!save[s].save.loaded);
   bool ready=true,eula=true;assert(marvel_source_save_read_ready(save+s,id,&ready,&eula)&&!ready&&!eula);
   h.current=save+s;assert(marvel_source_save_finish_missing(save+s)&&h.messages==s+1);
   assert(save[s].save.id==id&&save[s].save.heroes[0].id==hero&&!save[s].save.loaded&&save[s].save.ready&&!save[s].save.request_load&&
   !save[s].save.used&&!save[s].save.accepted_eula&&marvel_source_save_read_ready(save+s,id,&ready,&eula)&&ready&&!eula);
   assert(!marvel_source_save_finish_missing(save+s));unsigned open=0;for(unsigned i=0;i<15;++i){bool locked=true;assert(marvel_source_save_hero_locked(save+s,id,cat.rows[i],&locked));open+=!locked;}assert(open==11);
 }
 puts("actual original decoded 15-character /16-stage data; host source fixture four SaveGame ctor,60 distinct HeroInfo, four actual source request visits and DoneLoading-before-clear; Loaded=false, Ready=true, EULA unaccepted PASS");return 0;
}

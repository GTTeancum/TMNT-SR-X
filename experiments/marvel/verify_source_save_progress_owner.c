/* Host-only source typed progress test, explicitly fixture callbacks for
 * source occurrences. NEVER actual gameplay, Stage entry, user selection,
 * legal consent, protected save read or persistent save write. */
#include "marvel_source_save_progress_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
static bool inventory(void*ctx,uint64_t m,uint64_t content,const MarvelStage01CharacterInfo *const *rows,size_t n)
{(void)ctx;return m&&content&&rows&&n==15;}
static bool missing(void*ctx,uint64_t storage,uint64_t gen,unsigned player,unsigned slot)
{(void)ctx;return storage==11&&gen==1&&player==0&&slot==0;}
static bool owners(void*ctx,const MarvelSourceCharacterCatalog*c,const MarvelStageDataCatalogOwner*s,const MarvelSourceSaveSettings*g)
{(void)ctx;return c&&c->sealed&&s&&s->live&&g&&g->ready;}
static bool done(void*ctx,uint64_t id){unsigned *n=ctx;++*n;return id!=0;}
static bool cheat(void*ctx,unsigned id,bool*out){(void)ctx;assert(id==51||id==52);*out=false;return true;}
static bool dlc(void*ctx,MarvelCookedBytes id,bool*out){(void)ctx;assert(id.size);*out=false;return true;}

typedef struct Fixture {
 const MarvelSourceSaveOwner*save;
 const MarvelStageDataObject*stage;
 MarvelCookedStageChallenge first[64];
 bool seen[64],checking,unlocking;
 uint64_t serial;
} Fixture;
static bool challenge(void*u,size_t stage,size_t ordinal,const MarvelCookedStageChallenge*c){Fixture*x=u;if(stage>=64)return false;if(!ordinal){if(x->seen[stage])return false;x->seen[stage]=true;x->first[stage]=*c;}return true;}
static bool owns_fresh(void*u,const MarvelSourceSaveOwner*o){Fixture*x=u;return x->save==o&&!o->save.loaded&&!o->save.accepted_eula;}
static bool owns_settings(void*u,uint64_t g,MarvelCookedBytes b){Fixture*x=u;return g==x->save->save.generation&&b.data==x->save->save.settings->source.data&&b.size==x->save->save.settings->source.size;}
static bool sameguid(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool visit(void*u,const MarvelSourceSaveOwner*o,const MarvelStageDataObject*s,uint64_t v,MarvelCookedGuid id){Fixture*x=u;return o==x->save&&s==x->stage&&v&&sameguid(id,x->first[s->occurrence.source_ordinal].id)&&x->checking;}
static bool reward(void*u,const MarvelStageDataObject*s,MarvelCookedGuid id,MarvelCookedBytes b){Fixture*x=u;MarvelCookedStageChallenge*c=x->first+s->occurrence.source_ordinal;return s==x->stage&&sameguid(id,c->id)&&b.data==c->cosmic_cube_reward.data&&b.size==c->cosmic_cube_reward.size;}
static bool unlock_visit(void*u,const MarvelSourceSaveOwner*o,const MarvelStageDataObject*s,uint64_t v,MarvelCookedGuid id){Fixture*x=u;return x->unlocking&&visit(u,o,s,v,id);}
static bool alloc_id(void*u,uint64_t*out){Fixture*x=u;*out=++x->serial;return true;}
static bool catalog_only(void*u,const MarvelSourceCharacterCatalog*c){return c==u&&c->sealed&&c->count==15;}
int main(int argc,char**argv)
{
 assert(argc==18);
 MarvelSourceSaveSettings gs;assert(marvel_source_save_settings_read(file(argv[1]),&gs));
 uint64_t serial=100;MarvelStageDataCatalogOwner sc={0};MarvelStageDataObject stages[64];MarvelCookedBytes stage_source=file(argv[2]);
 assert(marvel_stage_data_catalog_capture(&sc,stage_source,stages,64,&serial));
 MarvelStage01CharacterInfo*c=calloc(15,sizeof*c);const MarvelStage01CharacterInfo*rows[15];assert(c);
 for(size_t i=0;i<15;++i){MarvelCookedRoleField*f=calloc(512,sizeof*f);assert(f&&marvel_stage01_character_info_decode(file(argv[3+i]),1000+i,11,f,512,c+i));rows[i]=c+i;}
 MarvelSourceCharacterCatalog catalog={0};assert(marvel_source_character_catalog_load(&catalog,10,11,rows,15,inventory,NULL));
 unsigned messages=0;MarvelSourceSaveOps so={.ctx=&messages,.owns_missing_native_slot=missing,.owns_catalog=owners,.send_original_done_loading9=done,.read_cheat_active=cheat,.read_original_dlc_unlocked=dlc};
 MarvelSourceSaveOwner save={0};assert(marvel_source_save_product_ctor_begin(&save,&so,&serial,11,1,0,0,&gs));
 assert(marvel_source_save_product_ctor_finish(&save,&serial,&catalog,&catalog,catalog_only));
 assert(marvel_source_save_product_request(&save,&sc)&&marvel_source_save_finish_missing(&save)&&messages==1&&!save.save.loaded&&save.save.ready&&!save.save.accepted_eula);
 Fixture x={.save=&save,.serial=2000};MarvelCookedStageListOps stage_ops={.ctx=&x,.challenge=challenge};assert(marvel_cooked_stage_list_read(stage_source,&stage_ops,NULL)==MARVEL_STAGE_LIST_OK);
 for(size_t j=0;j<sc.count;j++){const MarvelStageDataObject*r=marvel_stage_data_catalog_at(&sc,j);if(marvel_cooked_string_equals(r->occurrence.row.name,"Stage01"))x.stage=r;}
 assert(x.stage&&x.seen[x.stage->occurrence.source_ordinal]);const MarvelCookedStageChallenge*q=x.first+x.stage->occurrence.source_ordinal;
 SDL_mutex*lock=SDL_CreateMutex();assert(lock);
 MarvelSourceSaveProgressOps ops={&x,owns_fresh,owns_settings,visit,reward,unlock_visit,alloc_id};MarvelSourceSaveProgressOwner p={0};
 assert(marvel_source_save_progress_prepare(&p,&ops,&save,lock)&&p.cube_count==61&&!p.dictionary_count&&!p.cubes_unlocked);
 bool completed=true;
 /* No Stage source fixture occurrence yet: fail closed, no dictionary mutation. */
 assert(!marvel_source_save_progress_check(&p,x.stage,1,q->id,&completed)&&!p.dictionary_count);
 x.checking=true;assert(marvel_source_save_progress_check(&p,x.stage,2,q->id,&completed)&&!completed&&p.dictionary_count==1&&!p.cubes_unlocked&&!save.save.request_save);
 const MarvelSourceStageCompletion*r=marvel_source_save_progress_find(&p,x.stage);assert(r&&r->identity&&r->completion_count==0&&r->best_score==0&&r->best_time==0&&r->challenge_count==0);
 assert(marvel_source_save_progress_check(&p,x.stage,3,q->id,&completed)&&!completed&&marvel_source_save_progress_find(&p,x.stage)==r&&p.dictionary_count==1);
 /* Fresh source has no completed challenge. Conditional Unlock must
  * remain unavailable despite exact authored reward. No mutation. */
 x.unlocking=true;assert(!marvel_source_save_progress_unlock_checked(&p,x.stage,4,q->id,q->cosmic_cube_reward)&&!p.cubes_unlocked&&!save.save.request_save);
 printf("Host-only source progress: actual StageList=%zu, canonical CharacterInfo=%zu, CosmicCubePickups=%zu, Stage01 one stable empty StageCompletionInfo. No invented completion, reward, EULA acceptance or saved file.\n",sc.count,catalog.count,p.cube_count);
 SDL_DestroyMutex(lock);return 0;
}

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
{(void)ctx;return storage==11&&gen==1&&player==0&&slot==0;}
static bool owners(void*ctx,const MarvelSourceCharacterCatalog*c,const MarvelStageDataCatalogOwner*s,const MarvelSourceSaveSettings*g)
{(void)ctx;return c&&c->sealed&&s&&s->live&&g&&g->ready;}
static bool done(void*ctx,uint64_t id){unsigned *n=ctx;++*n;return id!=0;}
static bool cheat(void*ctx,unsigned id,bool*out){(void)ctx;assert(id==51||id==52);*out=false;return true;}
static bool dlc(void*ctx,MarvelCookedBytes id,bool*out){(void)ctx;assert(id.size);*out=false;return true;}
int main(int argc,char**argv)
{
    assert(argc==18);
    MarvelSourceSaveSettings gs;assert(marvel_source_save_settings_read(file(argv[1]),&gs));
    uint64_t serial=100;MarvelStageDataCatalogOwner sc={0};MarvelStageDataObject stages[64];
    assert(marvel_stage_data_catalog_capture(&sc,file(argv[2]),stages,64,&serial));
    MarvelStage01CharacterInfo *c=calloc(15,sizeof *c);const MarvelStage01CharacterInfo *rows[15];
    assert(c);
    for(size_t i=0;i<15;++i){
        MarvelCookedRoleField *fields=calloc(1024,sizeof *fields);assert(fields);
        assert(marvel_stage01_character_info_decode(file(argv[3+i]),1000+i,11,fields,1024,c+i));rows[i]=c+i;
    }
    MarvelSourceCharacterCatalog catalog={0};assert(marvel_source_character_catalog_load(&catalog,10,11,rows,15,inventory,NULL));
    unsigned messages=0;MarvelSourceSaveOps ops={.ctx=&messages,.owns_missing_native_slot=missing,.owns_catalog=owners,
        .send_original_done_loading9=done,.read_cheat_active=cheat,.read_original_dlc_unlocked=dlc};
    MarvelSourceSaveOwner save={0};assert(marvel_source_save_request_new(&save,&ops,&serial,11,1,0,0,&catalog,&sc,&gs)&&messages==0);
    uint64_t id=save.save.id;bool pending_ready=true,pending_accepted=true;
    assert(save.pending_source_load&&save.save.request_load&&!save.save.loaded&&!save.save.ready);
    assert(marvel_source_save_read_ready(&save,id,&pending_ready,&pending_accepted)&&!pending_ready&&!pending_accepted);
    assert(marvel_source_save_finish_missing(&save)&&messages==1&&save.save.id==id&&!save.pending_source_load&&!save.save.request_load);
    assert(!marvel_source_save_finish_missing(&save)&&messages==1);
    bool ready,accepted;assert(marvel_source_save_read_ready(&save,save.save.id,&ready,&accepted)&&ready&&!accepted);
    MarvelCookedBytes last;bool progress;assert(marvel_source_save_read_story(&save,save.save.id,&progress,&last)&&!progress&&!last.size);
    printf("Original full HeroRanks count=%zu. New source save ready, AcceptedEULA=false, no progress.\n",gs.count);
    size_t open=0;
    for(size_t i=0;i<catalog.count;++i){
        bool locked;assert(marvel_source_save_hero_locked(&save,save.save.id,catalog.rows[i],&locked));open+=!locked;
        int32_t hp,en;assert(marvel_source_save_rank_rewards(&save,save.save.id,(int32_t)i,&hp,&en));
        printf("hero %.*s locked=%u initial rank HP reward=%d energy reward=%d\n",(int)catalog.rows[i]->internal_name.size,catalog.rows[i]->internal_name.data,locked,hp,en);
    }
    assert(open>0);
    size_t stage_open=0;
    for(size_t i=0;i<sc.count;++i){const MarvelStageDataObject*r=marvel_stage_data_catalog_at(&sc,i);bool locked;
        assert(marvel_source_save_stage_locked(&save,save.save.id,r,&locked));
        if(!locked){++stage_open;assert(marvel_cooked_string_equals(r->occurrence.row.name,"Stage01")||r->occurrence.row.index==0);}
    }
    assert(stage_open==2);
    assert(save.save.save_disabled&&!save.save.used&&!save.save.accepted_eula);
    assert(marvel_source_save_mark_used(&save,save.save.id,555)&&save.save.used&&!save.save.save_disabled&&!save.save.accepted_eula);
    printf("New source save genuine source unlock results: %zu heroes and %zu stage map items. No EULA acceptance or saved file written.\n",open,stage_open);
    return 0;
}

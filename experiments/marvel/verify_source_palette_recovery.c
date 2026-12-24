/* Host-only actual original typed source and isolated fresh absent-save
 * constructor test. No actual user save, acceptance or selected HeroInfo. */
#include "marvel_stage01_source_palette_selection.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixtures {
 MarvelStage01CharacterInfo ci[15];
 MarvelCookedBytes animator[15];
 const MarvelStage01CharacterInfo *rows[15];
 MarvelSourceCharacterCatalog catalog;
 MarvelSourceSaveOwner save;
 MarvelStageDataCatalogOwner stages;
 MarvelSourceSaveSettings settings;
} Fixtures;
static MarvelCookedBytes read_file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};
}
static bool catalog_inventory(void*u,uint64_t m,uint64_t c,const MarvelStage01CharacterInfo *const*r,size_t n)
{Fixtures*f=u;return m==10&&c==11&&n==15&&!memcmp(r,f->rows,sizeof f->rows);}
static bool source_catalog(void*u,const MarvelSourceCharacterCatalog*c){return c==&((Fixtures*)u)->catalog&&c->sealed;}
static bool source_character(void*u,const MarvelStage01CharacterInfo*c){Fixtures*f=u;for(size_t i=0;i<15;++i)if(f->ci+i==c)return true;return false;}
static bool source_animator(void*u,MarvelCookedBytes key,MarvelCookedBytes bytes,uint64_t gen){
 Fixtures*f=u;if(gen!=11)return false;
 for(size_t i=0;i<15;++i){MarvelCookedBytes a=f->ci[i].animator;if(a.size==key.size&&!memcmp(a.data,key.data,key.size))
  return bytes.data==f->animator[i].data&&bytes.size==f->animator[i].size;}
 return false;
}
static bool absent(void*u,uint64_t storage,uint64_t generation,unsigned p,unsigned slot)
{(void)u;return storage==21&&generation==1&&!p&&!slot;} /* isolated host constructor, no actual user save */
static bool source_save_catalog(void*u,const MarvelSourceCharacterCatalog*c,const MarvelStageDataCatalogOwner*s,const MarvelSourceSaveSettings*g)
{Fixtures*f=u;return c==&f->catalog&&s==&f->stages&&g==&f->settings;}
static bool done(void*u,uint64_t id){(void)u;return id!=0;}
static bool active(void*u,unsigned id,bool*out){(void)u;assert(id==51||id==52);*out=false;return true;}
static bool dlc(void*u,MarvelCookedBytes id,bool*out){(void)u;assert(id.size);*out=false;return true;}
static bool owns_save(void*u,const MarvelSourceSaveOwner*s){Fixtures*f=u;return s==&f->save&&s->live&&!s->save.accepted_eula&&!s->save.used&&s->save.save_disabled;}
static bool fresh_vault(void*u,const MarvelSourceSaveOwner*s,MarvelCookedGuid id,bool*out)
{assert(owns_save(u,s));(void)id;*out=false;return true;} /* isolated fresh source fixture, not production vault owner */
int main(int argc,char**v){
 assert(argc==33);Fixtures*f=calloc(1,sizeof*f);assert(f);uint64_t serial=100;
 MarvelCookedBytes game=read_file(v[1]),stage=read_file(v[2]);
 MarvelSourcePaletteSettings *pal=calloc(1,sizeof*pal);assert(pal&&marvel_source_palette_settings_read(game,pal));
 assert(pal->team_count==56&&pal->vault_count==101);
 assert(marvel_source_save_settings_read(game,&f->settings));
 MarvelStageDataObject*stages=calloc(64,sizeof*stages);assert(marvel_stage_data_catalog_capture(&f->stages,stage,stages,64,&serial));
 for(size_t i=0;i<15;++i){MarvelCookedRoleField*fields=calloc(512,sizeof*fields);assert(fields&&marvel_stage01_character_info_decode(read_file(v[3+i*2]),1000+i,11,fields,512,&f->ci[i]));f->rows[i]=&f->ci[i];f->animator[i]=read_file(v[4+i*2]);}
 assert(marvel_source_character_catalog_load(&f->catalog,10,11,f->rows,15,catalog_inventory,f));
 MarvelCharacterPaletteSourceOps ap={.ctx=f,.owns_catalog=source_catalog,.owns_character=source_character,.owns_animator_source=source_animator};
 MarvelCharacterPaletteOwner *owner=calloc(1,sizeof*owner);assert(owner&&marvel_character_palette_owner_prepare(owner,&f->catalog,&ap));
 for(size_t i=0;i<15;++i)assert(marvel_character_palette_owner_load(owner,f->rows[i],f->animator[i],11));
 MarvelSourceSaveOps so={.ctx=f,.owns_missing_native_slot=absent,.owns_catalog=source_save_catalog,.send_original_done_loading9=done,.read_cheat_active=active,.read_original_dlc_unlocked=dlc};
 assert(marvel_source_save_create_new(&f->save,&so,&serial,21,1,0,0,&f->catalog,&f->stages,&f->settings));
 MarvelSourcePaletteListOps po={.ctx=f,.owns_actual_save=owns_save,.read_vault_unlocked=fresh_vault};
 size_t total=0;
 for(int i=0;i<15;++i){MarvelSourcePaletteList a;assert(marvel_source_palette_get(pal,owner,&f->save,&po,i,&a));
  assert(a.count==4&&a.current_rank==1&&a.team_rank==1);
  printf("%.*s: ",(int)a.character->internal_name.size,a.character->internal_name.data);
  for(size_t j=0;j<a.count;++j){assert(a.indices[j]==(int32_t)j+1);MarvelCookedBytes p=a.animator->animator.palette_names[a.indices[j]];printf("%.*s ",(int)p.size,p.data);}
  int32_t next;bool changed;assert(marvel_source_palette_next(&a,1,-1,&next,&changed)&&changed&&next==4);
  assert(marvel_source_palette_next(&a,4,1,&next,&changed)&&changed&&next==1);total+=a.count;puts("");
 }
 assert(total==60&&owns_save(f,&f->save));
 MarvelSourcePaletteSettings *bad=calloc(1,sizeof*bad);assert(bad&&!marvel_source_palette_settings_read((MarvelCookedBytes){game.data,game.size-1},bad));
 printf("HOST isolated fresh source: %zu palette choices, actual 15 typed source rows, TeamRanks56/Vault101, truncation refused; no consent/selection/save mutation.\n",total);
 return 0;
}

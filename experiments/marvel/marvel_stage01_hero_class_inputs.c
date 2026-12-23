#include "marvel_stage01_hero_class_inputs.h"
#include <stdlib.h>
#include <string.h>
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&a.data&&b.data&&!memcmp(a.data,b.data,a.size);}
static bool owned(MarvelHeroClassInputs*i,const MarvelHeroClassOwnedFile*f)
{return i&&i->source&&f->owner_generation==i->source_generation&&f->decoded.data&&f->decoded.size&&i->source->owns_file(i->source->ctx,f);}
static bool folder(void*u,uint64_t manager,uint64_t generation,const MarvelStage01CharacterInfo *const *rows,size_t n)
{
 MarvelHeroClassInputs*i=u;
 if(!i||manager!=i->character_manager||generation!=i->source_generation||n!=MARVEL_HERO_CLASS_CHARACTER_ROWS||
    !i->source->owns_character_folder(i->source->ctx,i->files,n))return false;
 for(size_t j=0;j<n;j++)if(rows[j]!=i->characters+j||!owned(i,i->files+j)||!same(rows[j]->source,i->files[j].decoded))return false;
 return true;
}
static bool catalog(void*u,const MarvelSourceCharacterCatalog*c)
{
 MarvelHeroClassInputs*i=u;
 return i&&!i->failed&&c==&i->catalog&&c->sealed&&folder(i,i->character_manager,i->source_generation,i->rows,MARVEL_HERO_CLASS_CHARACTER_ROWS);
}
/* No participant can legally join this explicitly detached diagnostic.
 * Unreached source PlayerManager services fail closed, not fake values. */
static bool join(void*u,uint64_t v,unsigned p,uint64_t c,uint64_t s){(void)u;(void)v;(void)p;(void)c;(void)s;return false;}
static bool player(void*u,const MarvelSourcePlayer*p){(void)u;(void)p;return false;}
static bool settings(void*u,unsigned*p,unsigned*h,int32_t*hp,int32_t*e){(void)u;(void)p;(void)h;(void)hp;(void)e;return false;}
static bool mode(void*u,unsigned*m){(void)u;(void)m;return false;}
static bool rewards(void*u,uint64_t s,int32_t c,int32_t*h,int32_t*e){(void)u;(void)s;(void)c;(void)h;(void)e;return false;}
static bool asset(void*u,MarvelCookedBytes key,MarvelCookedBytes data,uint64_t gen)
{MarvelHeroClassInputs*i=u;MarvelHeroClassOwnedFile f={key,data,gen};return owned(i,&f);}
static bool templ(void*u,uint64_t c,uint64_t t,MarvelCookedBytes k,MarvelCookedBytes d,uint64_t g)
{
 MarvelHeroClassInputs*i=u;
 return i&&c==i->character_id&&t==i->template_id&&g==i->source_generation&&
 same(k,i->body_file.key)&&same(d,i->body_file.decoded)&&owned(i,&i->body_file);
}
bool marvel_hero_class_inputs_prepare(MarvelHeroClassInputs*i,const MarvelHeroClassSourceOps*source,
 const MarvelHeroClassOwnedFile*files,size_t n,MarvelHeroClassOwnedFile body,MarvelHeroClassOwnedFile menu,
 MarvelRetainedAnimOwner*a,MarvelAttackFXRuntime*fx,uint64_t*serial)
{
 const MarvelNativeAttackOwner*attack=marvel_attack_fx_runtime_attack_owner(fx);
 if(!i||i->source||!source||!source->owns_file||!source->owns_character_folder||
    !files||n!=MARVEL_HERO_CLASS_CHARACTER_ROWS||!a||!attack||!attack->source_generation||
    !serial||*serial>UINT64_MAX-32)return false;
 i->source=source;i->serial=serial;i->source_generation=attack->source_generation;
 memcpy(i->files,files,n*sizeof *files);i->body_file=body;i->menu_file=menu;
 if(!source->owns_character_folder(source->ctx,i->files,n)||!owned(i,&body)||!owned(i,&menu))goto fail;
 i->character_manager=++*serial;i->player_manager=++*serial;
 for(size_t j=0;j<n;j++){
  if(!owned(i,i->files+j))goto fail;
  i->character_fields[j]=calloc(1024,sizeof *i->character_fields[j]);if(!i->character_fields[j])goto fail;
  if(!marvel_stage01_character_info_decode(i->files[j].decoded,++*serial,i->source_generation,
     i->character_fields[j],1024,i->characters+j))goto fail;
  i->rows[j]=i->characters+j;
 }
 if(!marvel_source_character_catalog_load(&i->catalog,i->character_manager,i->source_generation,i->rows,n,folder,i))goto fail;
 const MarvelStage01CharacterInfo*c=NULL;
 for(size_t j=0;j<i->catalog.count;j++)if(same(i->catalog.rows[j]->actor_template,body.key)){
  if(c)goto fail;
  c=i->catalog.rows[j];
 }
 if(!c)goto fail;
 i->character_id=c->character_info;i->template_id=++*serial;
 i->player_ops=(MarvelSourcePlayerOps){.ctx=i,.owns_catalog=catalog,.owns_join=join,.player_added_message=player,
  .read_settings=settings,.read_game_mode=mode,.read_rank_rewards=rewards,.energy_bar_filled=player,.write_player_packet10=player};
 if(!marvel_source_players_init(&i->players,i->player_manager,serial,&i->catalog,&i->player_ops)||
    i->players.count||!marvel_grab_menu_runtime_load(&i->menu,menu.key,menu.decoded,i->source_generation))goto fail;
 i->body_ops=(MarvelStage01BodyOwnerSourceOps){i,templ,asset};
 if(!marvel_stage01_body_owner_prepare(&i->assets,&i->players,a,fx,&i->menu,&i->body_ops,serial)||
    !marvel_stage01_body_owner_load(&i->assets,c,i->template_id,body.decoded))goto fail;
 i->prepared=true;return true;
fail:i->failed=true;return false;
}

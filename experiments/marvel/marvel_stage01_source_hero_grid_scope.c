#include "marvel_stage01_source_hero_grid_scope.h"
#include <string.h>
static bool owns(MarvelSourceHeroGridScope*s,const MarvelStage01CharacterInfo*c)
{
 if(!s||!s->ready||s->failed||!s->view||!s->view->ready||s->view->failed||!s->view->visual_stage||
  !s->catalog||!s->catalog->sealed||s->catalog->failed||!s->owns_globals(s->ctx,s->catalog,s->view->stages)||!c)return false;
 for(size_t i=0;i<s->catalog->count;++i)if(s->catalog->rows[i]==c)return true;
 return false;
}
bool marvel_source_hero_grid_scope_prepare(MarvelSourceHeroGridScope*s,const MarvelFrontendRenderScope*v,
 const MarvelSourceCharacterCatalog*c,MarvelSourceSaveOwner*save,void*ctx,bool(*globals)(void*,const MarvelSourceCharacterCatalog*,const MarvelStageDataCatalogOwner*),
 bool(*cheat)(void*,unsigned,bool*),bool(*dlc)(void*,MarvelCookedBytes,bool*))
{
 if(!s||s->ready||s->failed||!v||!v->ready||v->failed||!v->visual_stage||!marvel_cooked_string_equals(v->tree.typed->key,"Menu\\Project\\CharacterSelect")||
  !c||!c->sealed||c->failed||!globals||!cheat||!dlc||!globals(ctx,c,v->stages))return false;
 if(save&&(!save->live||save->failed||save->save.catalog!=c||save->save.stages!=v->stages||!save->save.save_disabled||
   !save->save.loaded||save->save.accepted_eula||save->save.used||save->save.request_save))return false;
 *s=(MarvelSourceHeroGridScope){.view=v,.catalog=c,.fresh_visual_save=save,.ctx=ctx,.owns_globals=globals,.read_cheat=cheat,.read_dlc=dlc,.ready=true};
 return true;
}
bool marvel_source_hero_grid_scope_locked(void*ctx,uint64_t save,const MarvelStage01CharacterInfo*c,bool*out)
{
 MarvelSourceHeroGridScope*s=ctx;if(!out||!owns(s,c))return false;
 if(s->fresh_visual_save)return save==s->fresh_visual_save->save.id&&marvel_source_save_hero_locked(s->fresh_visual_save,save,c,out);
 if(save)return false;
 /* Actual #2760 checks global cheat52 and actual DLC before the genuine
  * absent Save branch. Never use fresh-constructor lock states when no
  * source host Save exists. */
 bool cheat=false;if(!s->read_cheat(s->ctx,52,&cheat))return false;
 if(cheat){*out=false;return true;}
 const MarvelCookedRoleField*f=marvel_stage01_character_info_field(c,"DLCRequirement");
 if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;
 if(f->value.text[0].size){bool unlocked;if(!s->read_dlc(s->ctx,f->value.text[0],&unlocked))return false;*out=!unlocked;return true;}
 *out=false;return true;
}
bool marvel_source_hero_grid_scope_recommended(void*ctx,const MarvelStage01CharacterInfo*c,bool*out)
{
 MarvelSourceHeroGridScope*s=ctx;if(!out||!owns(s,c))return false;
 MarvelCookedBytes names=s->view->visual_stage->occurrence.row.recommended_hero_internal_names;
 *out=false;size_t start=0;
 for(size_t i=0;i<=names.size;++i)if(i==names.size||names.data[i]==','){
  const size_t n=i-start;if(n==c->internal_name.size&&n&&!memcmp(names.data+start,c->internal_name.data,n)){*out=true;return true;}start=i+1;
 }
 return true;
}

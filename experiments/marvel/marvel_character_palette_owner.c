#include "marvel_character_palette_owner.h"
#include <string.h>
static size_t index_of(const MarvelCharacterPaletteOwner*o,const MarvelStage01CharacterInfo*c){
 if(!o||!o->ready||o->failed||!c||!o->catalog||!o->catalog->sealed||
    o->catalog->failed||o->catalog->count!=o->count||!o->ops->owns_catalog(o->ops->ctx,o->catalog)||
    !o->ops->owns_character(o->ops->ctx,c)||!c->animator.data||!c->animator.size)return SIZE_MAX;
 for(size_t i=0;i<o->count;i++)if(o->catalog->rows[i]==c&&o->rows[i].character==c)return i;
 return SIZE_MAX;
}
bool marvel_character_palette_owner_prepare(MarvelCharacterPaletteOwner*o,const MarvelSourceCharacterCatalog*c,const MarvelCharacterPaletteSourceOps*ops){
 if(!o||o->ready||o->failed||!c||!c->sealed||c->failed||!c->count||c->count>MARVEL_SOURCE_MAX_CHARACTERS||
    !ops||!ops->owns_catalog||!ops->owns_character||!ops->owns_animator_source||!ops->owns_catalog(ops->ctx,c))return false;
 for(size_t i=0;i<c->count;i++){
  if(!c->rows[i]||!c->rows[i]->animator.data||!c->rows[i]->animator.size||!ops->owns_character(ops->ctx,c->rows[i]))return false;
  for(size_t j=0;j<i;j++)if(c->rows[i]==c->rows[j]||c->rows[i]->character_info==c->rows[j]->character_info)return false;
 }
 o->catalog=c;o->ops=ops;o->count=c->count;
 for(size_t i=0;i<c->count;i++)o->rows[i].character=c->rows[i];
 o->ready=true;return true;
}
bool marvel_character_palette_owner_load(MarvelCharacterPaletteOwner*o,const MarvelStage01CharacterInfo*c,MarvelCookedBytes bytes,uint64_t gen){
 size_t i=index_of(o,c);if(i==SIZE_MAX||!gen||!bytes.data||!bytes.size||o->rows[i].live||
    !o->ops->owns_animator_source(o->ops->ctx,c->animator,bytes,gen))return false;
 MarvelCharacterPaletteSourceRow*r=o->rows+i;
 if(!marvel_cooked_animator_palette_source_read(bytes,&r->animator))return false;
 r->source_generation=gen;r->live=true;
 if(!marvel_character_palette_owner_read(o,c)){
  marvel_cooked_animator_palette_source_release(&r->animator);r->source_generation=0;r->live=false;return false;
 }
 return true;
}
const MarvelCharacterPaletteSourceRow *marvel_character_palette_owner_read(const MarvelCharacterPaletteOwner*o,const MarvelStage01CharacterInfo*c){
 size_t i=index_of(o,c);if(i==SIZE_MAX)return NULL;
 const MarvelCharacterPaletteSourceRow*r=o->rows+i;
 if(!r->live||!r->source_generation||!r->animator.source.data||!r->animator.source.size||
    (r->animator.palette_count&&!r->animator.palette_names)||
    !o->ops->owns_animator_source(o->ops->ctx,c->animator,r->animator.source,r->source_generation))return NULL;
 return r;
}
bool marvel_character_palette_owner_complete(const MarvelCharacterPaletteOwner*o){
 if(!o||!o->ready||!o->count)return false;
 for(size_t i=0;i<o->count;i++)if(!marvel_character_palette_owner_read(o,o->rows[i].character))return false;
 return true;
}
void marvel_character_palette_owner_release(MarvelCharacterPaletteOwner*o){
 if(!o)return;
 for(size_t i=0;i<o->count;i++)marvel_cooked_animator_palette_source_release(&o->rows[i].animator);
 memset(o,0,sizeof *o);
}

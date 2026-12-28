#!/usr/bin/env python3
from pathlib import Path
import sys
p=Path(sys.argv[1])/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_stage01_source_save_owner.h';s=a.read_text()
s=one(s,'bool source_collections_constructed,source_collections_reset;','bool source_collections_constructed,source_collections_reset;\n bool source_base_reset,source_save_updated;\n unsigned source_prehero_clears; /* #407 three Clears, then #414 HeroList.Clear before CharacterManager */')
s=one(s,'bool marvel_source_save_product_ctor_finish(','bool marvel_source_save_product_prehero_reset(MarvelSourceSaveOwner*);\nbool marvel_source_save_product_ctor_finish(')
a.write_text(s)
a=p/'marvel_stage01_source_save_owner.c';s=a.read_text()
s=one(s,'bool marvel_source_save_product_ctor_finish(','''bool marvel_source_save_product_prehero_reset(MarvelSourceSaveOwner*o)
{
    if(!o||o->failed||o->live||!o->source_product_ctor||o->source_ctor_complete||!o->save.id||
       !o->save.source_collections_constructed||o->save.source_collections_reset||o->save.source_prehero_clears||
       !o->save.source_stat_list_created||o->save.source_stat_count!=19)return false;
    MarvelSourceSaveGame*s=&o->save;
    /* Source #407 Vibration setter, cube/vault/corps collection Clear
       calls, then #414 HeroList.Clear before first CharacterManager.
       These distinct already-constructed roots are empty at this ctor;
       do not conflate with later source ResetStory/final Reset return. */
    s->source_save_updated=false;s->player_name=(MarvelCookedBytes){player_name,sizeof player_name-1};s->last_stage=(MarvelCookedBytes){0};s->source_base_reset=true;
    s->vibration=true;
    s->source_fresh_cube_count=0;++s->source_prehero_clears;
    s->source_vault_count=0;++s->source_prehero_clears;
    s->source_corps_count=0;++s->source_prehero_clears;
    s->hero_count=0;++s->source_prehero_clears;
    return true;
}
bool marvel_source_save_product_ctor_finish(''')
s=one(s,'MarvelSourceSaveGame*s=&o->save;s->catalog=c;s->vibration=true;','MarvelSourceSaveGame*s=&o->save;s->catalog=c;\n    if(s->source_prehero_clears){if(s->source_prehero_clears!=4||!s->vibration)return false;}else s->vibration=true;')
a.write_text(s)
a=p/'marvel_product_player_save_registry.c';s=a.read_text()
s=one(s,'if(!marvel_product_global_services_character_singleton(r->globals)||','if((source_order&&!marvel_source_save_product_prehero_reset(o))||\n       !marvel_product_global_services_character_singleton(r->globals)||')
a.write_text(s)
a=p/'marvel_stage01_product_global_data.h';s=a.read_text()
s=one(s,'size_t character_count;','size_t character_count;\n    uint64_t character_source_list_identity; /* actual source #1099 new List before first source file */')
a.write_text(s)
a=p/'marvel_stage01_product_global_data.c';s=a.read_text()
s=one(s,'if(!d->ops->first_character_fileexists)return fail(d);','if(!d->ops->first_character_fileexists||d->character_source_list_identity||d->character_count||*d->serial==UINT64_MAX)return fail(d);\n        d->character_source_list_identity=++*d->serial;')
a.write_text(s)

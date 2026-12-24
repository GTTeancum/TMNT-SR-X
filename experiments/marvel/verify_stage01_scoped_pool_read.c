/* UNIT ONLY: structural tests of exact same-call private dictionary
 * read qualification. Synthetic rows deliberately do not demonstrate
 * native class/resource ownership, source spawn or gameplay. */
#include <assert.h>
#include <stdio.h>
#include "marvel_stage01_source_hero_pool.c"

int main(void)
{
    MarvelOriginalGlobalPoolRuntime *g=calloc(1,sizeof *g);
    MarvelSourceHeroPoolOwner *o=calloc(1,sizeof *o);
    assert(g&&o);
    MarvelSourceHeroPoolSlot*s=o->slots;
    SceneObject*members[2]={NULL,NULL};
    static const char key[]="Fixture\\Source";
    static const char duplicate_key[]="Fixture\\Source";
    s->pool=(ScenePool){.key=key,.objects=members,.count=1,.sceneObject=-1};
    s->registered=s->persistent=true;s->registered_max=1;s->global_generation=12;
    g->prepared=g->dictionary.initialized=true;g->dictionary.count=1;
    g->dictionary.entries[0]=(MarvelOriginalGlobalPoolEntry){&s->pool,12,key,true};
    o->global=g;o->qualified_pool=&s->pool;o->qualified_pool_shape=s->pool;
    o->qualified_pool_generation=12;
    assert(qualified_dictionary_row(o,s));
    s->pool.count=2;assert(!qualified_dictionary_row(o,s));s->pool.count=1;
    s->growing=true;assert(!qualified_dictionary_row(o,s));s->growing=false;
    g->dictionary.entries[0].generation=13;assert(!qualified_dictionary_row(o,s));g->dictionary.entries[0].generation=12;
    g->dictionary.entries[0].persistent=false;assert(!qualified_dictionary_row(o,s));g->dictionary.entries[0].persistent=true;
    ScenePool other={.key=duplicate_key,.objects=members,.count=1,.sceneObject=-1};
    g->dictionary.entries[1]=(MarvelOriginalGlobalPoolEntry){&other,13,duplicate_key,true};
    g->dictionary.count=2;assert(!qualified_dictionary_row(o,s));g->dictionary.count=1;
    o->qualified_pool=NULL;assert(!qualified_dictionary_row(o,s));
    o->qualified_pool=&s->pool;assert(qualified_dictionary_row(o,s));
    g->dictionary.failed=true;assert(!qualified_dictionary_row(o,s));
    free(o);free(g);
    puts("UNIT ONLY exact current qualified pool shape/key/generation/unique row PASS");
    return 0;
}

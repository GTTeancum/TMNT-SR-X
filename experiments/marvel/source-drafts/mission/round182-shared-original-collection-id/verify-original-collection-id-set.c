#include "marvel_original_collection_id.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int id_obj=1,typed_value=2,typed_default=3;
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[32];size_t n,fail;unsigned writes,raises,clears,virtual_sets;bool deny_group,deny_collection;MarvelOriginalCollectionValue written;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define ID assert(same(id,R(&id_obj)))
static bool owns_collection(void*v,MarvelOriginalRepresentativeRef id){F*f=v;return !f->deny_collection&&same(id,R(&id_obj));}
static bool owns_group(void*v,MarvelOriginalRepresentativeRef id){F*f=v;return !f->deny_group&&same(id,R(&id_obj));}
static bool write_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue x){F*f=v;ID;assert(x.token.object==&typed_value);FAIL('W');f->written=x;++f->writes;return true;}
static bool raise(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionProperty prop){F*f=v;ID;assert(f->writes>0);assert(prop==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID||prop==MARVEL_ORIGINAL_COLLECTION_PROPERTY_IS_EMPTY);FAIL(prop==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'I':'E');++f->raises;return true;}
static bool default_value(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;FAIL('D');out->token=R(&typed_default);return true;}
static bool virtual_set(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue x){F*f=v;ID;assert(x.token.object==&typed_default);FAIL('S');++f->virtual_sets;return true;}
static bool clear_cache(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef group){F*f=v;ID;assert(!group.object&&!group.lifetime&&f->writes==0);FAIL('C');++f->clears;return true;}
static const MarvelOriginalGroupIdSetOps ops={.collection={.owns_collection_id=owns_collection,.write_id_value=write_id,.virtual_raise_property_changed=raise,.get_default_value=default_value,.virtual_set_id=virtual_set},.owns_group_id=owns_group,.write_cached_group=clear_cache};
static unsigned checks;
static void expect(F f,unsigned mode,const char*trace,MarvelOriginalRepresentativeResult status,unsigned writes,unsigned raises,unsigned clears,unsigned vsets){MarvelOriginalGroupIdSetOps o=ops;o.collection.ctx=&f;MarvelOriginalCollectionValue x={R(&typed_value)};MarvelOriginalRepresentativeResult got=mode==0?marvel_original_collection_id_set_id(R(&id_obj),&o.collection,x):mode==1?marvel_original_collection_id_clear(R(&id_obj),&o.collection):marvel_original_group_id_set_id(R(&id_obj),&o,x);assert(got==status&&!strcmp(f.trace,trace)&&f.writes==writes&&f.raises==raises&&f.clears==clears&&f.virtual_sets==vsets);if(writes)assert(same(f.written.token,x.token));++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,unavailable=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    expect((F){0},0,"WIE",yes,1,2,0,0);
    expect((F){0},1,"DS",yes,0,0,0,1);
    expect((F){0},2,"CWIEI",yes,1,3,1,0);
    expect((F){.deny_group=true},2,"",unavailable,0,0,0,0);
    expect((F){.deny_collection=true},2,"",unavailable,0,0,0,0);
    const char*traces[]={"WIE","DS","CWIEI"};
    for(unsigned k=0;k<3;++k)for(size_t i=1;i<=strlen(traces[k]);++i){char p[32]={0};memcpy(p,traces[k],i);unsigned w=0,r=0,c=0,s=0;for(size_t j=0;j+1<i;++j){w+=p[j]=='W';r+=p[j]=='I'||p[j]=='E';c+=p[j]=='C';s+=p[j]=='S';}expect((F){.fail=i},k,p,no,w,r,c,s);}
    F f={0};MarvelOriginalGroupIdSetOps o=ops;o.collection.ctx=&f;MarvelOriginalCollectionValue x={R(&typed_value)};
    assert(marvel_original_collection_id_set_id(R(&id_obj),&o.collection,x)==yes&&marvel_original_collection_id_set_id(R(&id_obj),&o.collection,x)==yes&&!strcmp(f.trace,"WIEWIE")&&f.writes==2&&f.raises==4);++checks;
    printf("PASS %u shared CollectionID/GroupID setters\n",checks);return 0;
}

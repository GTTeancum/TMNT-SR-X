#include "marvel_original_collection_id.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int id_obj=1,typed_null=2,typed_empty=3,typed_nonempty=4;
static const char id_literal[]="ID",empty_property[]="IsEmpty",empty_string[]="",nonempty_string[]="Group",other_property[]="id",separate_id[]="ID";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[128];size_t n,fail;bool group,deny_raise,deny_group;unsigned clears,writes,gets,equals,targets;MarvelOriginalRepresentativeRef current;const void *written[4];}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define ID assert(same(id,R(&id_obj)))
static bool owns_collection(void*v,MarvelOriginalRepresentativeRef id){(void)v;return same(id,R(&id_obj));}
static bool owns_raise(void*v,MarvelOriginalRepresentativeRef id){F*f=v;return !f->deny_raise&&same(id,R(&id_obj));}
static bool owns_group(void*v,MarvelOriginalRepresentativeRef id){F*f=v;return f->group&&!f->deny_group&&same(id,R(&id_obj));}
static bool write_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue value){F*f=v;ID;FAIL('W');assert(f->writes<4);f->written[f->writes++]=value.token.object;if(value.token.object==&typed_null)f->current=R(NULL);else if(value.token.object==&typed_empty)f->current=R(empty_string);else{assert(value.token.object==&typed_nonempty);f->current=R(nonempty_string);}return true;}
static bool cache(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef group){F*f=v;ID;assert(!group.object&&!group.lifetime&&f->group);FAIL('C');++f->clears;return true;}
static bool literal(void*v,MarvelOriginalCollectionProperty p,MarvelOriginalRepresentativeRef*out){F*f=v;assert(p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID||p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_IS_EMPTY);FAIL(p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'i':'s');*out=R(p==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?id_literal:empty_property);return true;}
static bool equal(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){F*f=v;assert(same(b,R(id_literal)));FAIL('e');++f->equals;*out=a.object&&!strcmp(a.object,b.object);return true;}
static bool get_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=v;ID;FAIL('g');++f->gets;*out=f->current;return true;}
static bool empty_literal(void*v,MarvelOriginalCollectionValue*out){F*f=v;FAIL('z');out->token=R(&typed_empty);return true;}
static bool target(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionStringSetTarget*out){F*f=v;ID;FAIL('T');++f->targets;*out=f->group?MARVEL_ORIGINAL_COLLECTION_STRING_SET_GROUP_ID:MARVEL_ORIGINAL_COLLECTION_STRING_SET_BASE;return true;}
static bool old_raise(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionProperty p){(void)v;(void)id;(void)p;assert(0&&"composition must use actual shared #9158");return false;}
static const MarvelOriginalCollectionStringOps ops={.setter={.collection={.owns_collection_id=owns_collection,.write_id_value=write_id,.virtual_raise_property_changed=old_raise},.owns_group_id=owns_group,.write_cached_group=cache},.owns_string_raise=owns_raise,.get_property_literal=literal,.source_string_equal=equal,.virtual_get_id=get_id,.get_empty_string_literal=empty_literal,.resolve_virtual_set_target=target};
static unsigned checks;
static void setter_expect(F f,const void*value,const char*trace,MarvelOriginalRepresentativeResult status,unsigned clears,unsigned writes){MarvelOriginalCollectionStringOps o=ops;o.setter.collection.ctx=&f;MarvelOriginalCollectionValue x={R(value)};assert(marvel_original_collection_string_set_id_virtual(R(&id_obj),&o,x)==status);assert(!strcmp(f.trace,trace)&&f.clears==clears&&f.writes==writes);if(writes)assert(f.written[0]==value);if(writes==2)assert(f.written[1]==&typed_empty);++checks;}
static void raise_expect(F f,MarvelOriginalRepresentativeRef p,const char*trace,MarvelOriginalRepresentativeResult status){MarvelOriginalCollectionStringOps o=ops;o.setter.collection.ctx=&f;assert(marvel_original_collection_string_raise_property_changed(R(&id_obj),&o,p)==status);assert(!strcmp(f.trace,trace));++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,unavailable=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const char*full="TCWiiegzTCWiiegsieiiegsieiieg";
    setter_expect((F){.group=true},&typed_nonempty,"TCWiiegsieiieg",yes,1,1);
    setter_expect((F){.group=true},&typed_null,full,yes,2,2);
    setter_expect((F){0},&typed_null,"TWiiegzTWiiegsiesie",yes,0,2);
    setter_expect((F){0},&typed_empty,"TWiiegsie",yes,0,1);
    setter_expect((F){.group=true,.deny_raise=true},&typed_null,"",unavailable,0,0);
    setter_expect((F){.group=true,.deny_group=true},&typed_null,"T",unavailable,0,0);
    raise_expect((F){0},R(NULL),"ie",yes);
    raise_expect((F){0},R(other_property),"ie",yes);
    raise_expect((F){.current=R(nonempty_string)},R(separate_id),"ieg",yes);
    raise_expect((F){.group=true},R(separate_id),"iegzTCWiiegsieiieg",yes);
    for(size_t i=1;i<=strlen(full);++i){char p[128]={0};memcpy(p,full,i);unsigned c=0,w=0;for(size_t j=0;j+1<i;++j){c+=p[j]=='C';w+=p[j]=='W';}setter_expect((F){.group=true,.fail=i},&typed_null,p,no,c,w);}
    F f={0};MarvelOriginalCollectionStringOps o=ops;o.setter.collection.ctx=&f;assert(marvel_original_collection_id_raise_property_changed_base(R(&id_obj),&o.setter.collection,R(id_literal))==yes&&f.n==0);assert(marvel_original_collection_id_on_property_changed(R(&id_obj),&o.setter.collection,R(NULL))==yes&&f.n==0);checks+=2;
    printf("PASS %u shared CollectionIDString normalization checks\n",checks);return 0;
}

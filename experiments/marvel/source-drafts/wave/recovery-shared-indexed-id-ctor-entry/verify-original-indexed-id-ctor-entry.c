#include "marvel_original_indexed_id_ctor_entry.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main prior_collection_fixture_main
#include "verify-original-collection-string-raise.c"
#undef main
#pragma GCC diagnostic pop
typedef struct EntryFixture {F f;MarvelOriginalIndexedCtorClass actual;bool named,deny,deny_after;}EntryFixture;
static bool entry_owns(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalIndexedCtorClass k,bool named){EntryFixture*e=v;return owns_indexed(&e->f,id)&&k==e->actual&&named==e->named&&!e->deny&&!(e->deny_after&&e->f.writes);}
static void check_entry(MarvelOriginalIndexedCtorClass k,bool named,const void*value,const char*trace,MarvelOriginalRepresentativeResult result,unsigned ix,unsigned w,bool wrong,bool deny_after){
 EntryFixture e={.f={.indexed=true},.actual=k,.named=named,.deny_after=deny_after};
 MarvelOriginalCollectionStringOps o=ops;o.setter.collection.ctx=&e;o.setter.collection.get_default_value=default_value;o.owns_indexed_id=owns_indexed;o.write_index=index_write;o.base_object_ctor=object_ctor;
 MarvelOriginalIndexedCtorEntryOps entry={&o,entry_owns};
 MarvelOriginalCollectionValue x={R(value)};
 assert(marvel_original_indexed_ctor_entry(R(&id_obj),&entry,k,wrong?!named:named,x)==result&&!strcmp(e.f.trace,trace)&&e.f.indexes==ix&&e.f.writes==w);++checks;
}
int main(void){
 const MarvelOriginalIndexedCtorClass k[]={MARVEL_ORIGINAL_INDEXED_CTOR_STAGE,MARVEL_ORIGINAL_INDEXED_CTOR_LOC,MARVEL_ORIGINAL_INDEXED_CTOR_SOUND};
 const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,unavail=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
 for(unsigned i=0;i<3;i++){check_entry(k[i],false,NULL,"IODTIWiiegsieiieg",yes,2,1,false,false);check_entry(k[i],true,&typed_nonempty,"IOTIWiiegsieiieg",yes,2,1,false,false);check_entry(k[i],true,&typed_null,"IOTIWiiegzTIWiiegsieiiegsieiieg",yes,3,2,false,false);check_entry(k[i],false,&typed_nonempty,"",unavail,0,0,true,false);check_entry(k[i],true,&typed_nonempty,"IOTIWiiegsieiieg",no,2,1,false,true);}
 check_entry((MarvelOriginalIndexedCtorClass)0,false,NULL,"",unavail,0,0,false,false);
 printf("PASS %u actual typed indexed ctor entry checks\n",checks);return 0;
}

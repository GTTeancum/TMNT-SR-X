#include "marvel_original_collection_id.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int id_obj=1,typed_null=2,typed_value=3,typed_sentinel=4,local_token=5;
static const char string_result[]="source result";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[16];size_t n,fail;bool null_value,invalid_value,invalid_local,actual_null_exception,null_result,deny;MarvelOriginalCollectionValue saved;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define ID assert(same(id,R(&id_obj)))
static bool owns(void*v,MarvelOriginalRepresentativeRef id){F*f=v;return !f->deny&&same(id,R(&id_obj));}
static bool read_field(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;if(!visit(f,'r'))return false;out->token=R(f->invalid_value?NULL:f->null_value?&typed_null:&typed_value);return true;}
static bool virtual_get(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;if(!visit(f,'g'))return false;out->token=R(f->invalid_value?NULL:f->null_value?&typed_null:&typed_value);return true;}
static bool store_local(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue x,MarvelOriginalCollectionAddress*out){F*f=v;ID;assert(x.token.object==(f->null_value?&typed_null:&typed_value));if(!visit(f,'l'))return false;f->saved=x;out->token=R(f->invalid_local?NULL:&local_token);return true;}
static bool stringify(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress local,MarvelOriginalRepresentativeRef*out){F*f=v;ID;assert(local.token.object==&local_token&&f->saved.token.object==(f->null_value?&typed_null:&typed_value));if(!visit(f,'s')||f->actual_null_exception)return false;*out=R(f->null_result?NULL:string_result);return true;}
static const MarvelOriginalCollectionIdEmptyOps read_ops={.owns_collection_id=owns,.read_id_value=read_field};
static const MarvelOriginalCollectionIdStringifyOps string_ops={.owns_collection_id=owns,.virtual_get_id=virtual_get,.store_typed_local=store_local,.source_constrained_to_string=stringify};
static unsigned checks;
static void get_expect(F f,unsigned kind,const char*trace,MarvelOriginalRepresentativeResult result,const void*value){MarvelOriginalCollectionIdEmptyOps o=read_ops;o.ctx=&f;MarvelOriginalCollectionValue out={R(&typed_sentinel)};MarvelOriginalRepresentativeResult got=kind==0?marvel_original_collection_id_get_id(R(&id_obj),&o,&out):kind==1?marvel_original_collection_id_guid_indexed_get_id(R(&id_obj),&o,&out):kind==2?marvel_original_collection_id_string_indexed_get_id(R(&id_obj),&o,&out):marvel_original_group_id_get_id(R(&id_obj),&o,&out);assert(got==result&&!strcmp(f.trace,trace)&&same(out.token,R(value)));++checks;}
static void string_expect(F f,const char*trace,MarvelOriginalRepresentativeResult result,const void*value){MarvelOriginalCollectionIdStringifyOps o=string_ops;o.ctx=&f;MarvelOriginalRepresentativeRef out=R(&typed_sentinel);assert(marvel_original_collection_id_to_string(R(&id_obj),&o,&out)==result&&!strcmp(f.trace,trace)&&same(out,R(value)));++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,unavailable=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    for(unsigned k=0;k<4;++k){get_expect((F){0},k,"r",yes,&typed_value);get_expect((F){.null_value=true},k,"r",yes,&typed_null);get_expect((F){.fail=1},k,"r",no,&typed_sentinel);get_expect((F){.invalid_value=true},k,"r",no,&typed_sentinel);get_expect((F){.deny=true},k,"",unavailable,&typed_sentinel);}
    string_expect((F){0},"gls",yes,string_result);
    string_expect((F){.null_result=true},"gls",yes,NULL);
    string_expect((F){.null_value=true,.actual_null_exception=true},"gls",no,&typed_sentinel);
    string_expect((F){.invalid_value=true},"g",no,&typed_sentinel);
    string_expect((F){.invalid_local=true},"gl",no,&typed_sentinel);
    string_expect((F){.deny=true},"",unavailable,&typed_sentinel);
    for(size_t i=1;i<=3;++i){char p[16]={0};memcpy(p,"gls",i);string_expect((F){.fail=i},p,no,&typed_sentinel);}
    printf("PASS %u shared CollectionID getters/string query checks\n",checks);return 0;
}

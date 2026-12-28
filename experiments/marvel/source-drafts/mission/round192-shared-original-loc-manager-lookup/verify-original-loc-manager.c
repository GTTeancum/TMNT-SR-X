#include "marvel_original_loc_manager_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int manager_obj=1,ids_obj=2,all[2]={3,4},lang_lists[2]={5,6},sentinel=7;
static const char name_key[]="test key",empty_name[]="",invalid[]="INVALID STRING",prefix[]="INVALID STRING: ",concat_result[]="test diagnostic",text[]="test translated";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[32];size_t n,fail;int32_t index,count,first_lang,second_lang;unsigned views,languages;bool null_all,null_list,null_text,item_failure;MarvelOriginalRepresentativeRef last_key;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define OWNER assert(same(o,R(&manager_obj)))
static bool owns(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&manager_obj));}
static bool empty(void*v,MarvelOriginalRepresentativeRef key,bool*out){F*f=v;FAIL('e');f->last_key=key;*out=!key.object||!*((const char*)key.object);return true;}
static bool ids(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;FAIL('i');*out=R(&ids_obj);return true;}
static bool index_of(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef key,int32_t*out){F*f=v;assert(same(l,R(&ids_obj))&&same(key,f->last_key));FAIL('x');*out=f->index;return true;}
static bool strings(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;assert(f->views<2);FAIL('s');*out=R(f->null_all?NULL:&all[f->views]);++f->views;return true;}
static bool language(void*v,MarvelOriginalRepresentativeRef o,int32_t*out){F*f=v;OWNER;FAIL('l');*out=f->languages++?f->second_lang:f->first_lang;return true;}
static bool get_list(void*v,MarvelOriginalRepresentativeRef a,int32_t lang,MarvelOriginalRepresentativeRef*out){F*f=v;assert(f->views>=1&&a.object==&all[f->views-1]&&lang==(f->views==1?f->first_lang:f->second_lang));FAIL('g');*out=R(f->null_list?NULL:&lang_lists[f->views-1]);return true;}
static bool count(void*v,MarvelOriginalRepresentativeRef l,int32_t*out){F*f=v;assert(same(l,R(&lang_lists[0])));FAIL('c');*out=f->count;return true;}
static bool item(void*v,MarvelOriginalRepresentativeRef l,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(l,R(&lang_lists[1]))&&i==f->index);FAIL('t');if(f->item_failure)return false;*out=R(f->null_text?NULL:text);return true;}
static bool literal(void*v,MarvelOriginalLocInvalidLiteral kind,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('L');assert(kind==MARVEL_ORIGINAL_LOC_INVALID_STRING||kind==MARVEL_ORIGINAL_LOC_INVALID_PREFIX);*out=R(kind==MARVEL_ORIGINAL_LOC_INVALID_STRING?invalid:prefix);return true;}
static bool concat(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef*out){F*f=v;assert(a.object==prefix&&same(b,f->last_key));FAIL('C');*out=R(concat_result);return true;}
static const MarvelOriginalLocManagerLookupOps ops={.owns_loc_manager=owns,.source_string_is_null_or_empty=empty,.read_loc_ids=ids,.index_of=index_of,.read_strings=strings,.read_current_language=language,.get_language_strings=get_list,.get_count=count,.get_string_item=item,.get_invalid_literal=literal,.source_string_concat=concat};
static unsigned checks;
static void idx_expect(F f,MarvelOriginalRepresentativeRef key,const char*t,MarvelOriginalRepresentativeResult status,int32_t value){MarvelOriginalLocManagerLookupOps o=ops;o.ctx=&f;int32_t out=999;assert(marvel_original_loc_manager_get_string_index(R(&manager_obj),&o,key,&out)==status&&!strcmp(f.trace,t)&&out==value);++checks;}
static void text_expect(F f,bool by_name,MarvelOriginalRepresentativeRef key,const char*t,MarvelOriginalRepresentativeResult status,const void*value){MarvelOriginalLocManagerLookupOps o=ops;o.ctx=&f;MarvelOriginalRepresentativeRef out=R(&sentinel);MarvelOriginalRepresentativeResult got=by_name?marvel_original_loc_manager_get_string_by_name(R(&manager_obj),&o,key,&out):marvel_original_loc_manager_get_string_by_index(R(&manager_obj),&o,f.index,&out);assert(got==status&&!strcmp(f.trace,t)&&same(out,R(value)));++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    F f={.index=1,.count=3,.first_lang=4,.second_lang=7};
    idx_expect(f,R(name_key),"eix",yes,1);idx_expect(f,R(NULL),"e",yes,-1);idx_expect(f,R(empty_name),"e",yes,-1);
    text_expect(f,false,R(NULL),"slgcslgt",yes,text);
    f.null_text=true;text_expect(f,false,R(NULL),"slgcslgt",yes,NULL);f.null_text=false;
    f.item_failure=true;text_expect(f,false,R(NULL),"slgcslgt",no,&sentinel);f.item_failure=false;
    text_expect((F){.index=-1},false,R(NULL),"L",yes,invalid);
    text_expect((F){.index=3,.count=3},false,R(NULL),"slgcL",yes,invalid);
    text_expect((F){.index=1,.null_all=true},false,R(NULL),"sl",no,&sentinel);
    text_expect((F){.index=1,.null_list=true},false,R(NULL),"slg",no,&sentinel);
    const char*full="eixslgcslgt";text_expect(f,true,R(name_key),full,yes,text);
    text_expect((F){.index=-1},true,R(name_key),"eixLC",yes,concat_result);
    text_expect((F){.index=3,.count=3},true,R(name_key),"eixslgcLC",yes,concat_result);
    text_expect((F){0},true,R(NULL),"eLC",yes,concat_result);
    text_expect((F){0},true,R(empty_name),"eLC",yes,concat_result);
    for(size_t i=1;i<=strlen(full);++i){char p[32]={0};memcpy(p,full,i);f.fail=i;text_expect(f,true,R(name_key),p,no,&sentinel);}
    const char*miss="eixLC";for(size_t i=1;i<=strlen(miss);++i){char p[32]={0};memcpy(p,miss,i);text_expect((F){.index=-1,.fail=i},true,R(name_key),p,no,&sentinel);}
    f=(F){.first_lang=-42};MarvelOriginalLocManagerLookupOps o=ops;o.ctx=&f;int32_t lang=0;assert(marvel_original_loc_manager_get_current_language(R(&manager_obj),&o,&lang)==yes&&lang==-42&&!strcmp(f.trace,"l"));++checks;
    printf("PASS %u shared LocManager lookup checks\n",checks);return 0;
}

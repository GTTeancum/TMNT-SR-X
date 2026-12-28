#include "marvel_original_stage_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int stage_obj=1,next_obj=2,pre_obj=3,loc_obj=4,type_obj=5,box_obj=6,provider_obj=7,stage_list=8,items_obj=9,enum_obj=10,result_list=11,sentinel=12;
static const int rows[]={20,21,22};static const char stage_name[]="Test source",test_prefix[]="Test",format_literal[]="[{0}] {1}",formatted[]="test formatted",duplicate_name[]="same";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[64];size_t n,fail;unsigned i,count,adds,disposed;bool null_name,debug;MarvelOriginalRepresentativeRef appended[4];}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define STAGE assert(same(o,R(&stage_obj)))
static bool owns_stage(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&stage_obj));}
static bool owns_list(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&stage_list));}
static bool owns_provider(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&provider_obj));}
static bool read_name(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;FAIL('n');*out=R(f->null_name?NULL:stage_name);return true;}
static bool read_index(void*v,MarvelOriginalRepresentativeRef o,int32_t*out){F*f=v;STAGE;FAIL('i');*out=-37;return true;}
static bool literal(void*v,MarvelOriginalStageMetadataLiteral k,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('L');*out=R(k==MARVEL_ORIGINAL_STAGE_METADATA_TEST_PREFIX?test_prefix:format_literal);return true;}
static bool starts_with(void*v,MarvelOriginalRepresentativeRef n,MarvelOriginalRepresentativeRef p,bool*out){F*f=v;assert(n.object==stage_name&&p.object==test_prefix);FAIL('s');*out=f->debug;return true;}
static bool type(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;FAIL('T');*out=R(&type_obj);return true;}
static bool box(void*v,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(i==-37);FAIL('b');*out=R(&box_obj);return true;}
static bool format(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef n,MarvelOriginalRepresentativeRef*out){F*f=v;assert(l.object==format_literal&&b.object==&box_obj&&n.object==(f->null_name?NULL:stage_name));FAIL('f');*out=R(formatted);return true;}
#define FIELD(fn,token,ch) static bool fn(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;FAIL(ch);*out=R(&token);return true;}
FIELD(next,next_obj,'N') FIELD(pre,pre_obj,'P') FIELD(loc,loc_obj,'K')
static bool new_values(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('V');*out=R(&result_list);return true;}
static bool singleton(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('M');*out=R(&stage_list);return true;}
static bool items(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;assert(o.object==&stage_list);FAIL('I');*out=R(&items_obj);return true;}
static bool open(void*v,MarvelOriginalRepresentativeRef p,MarvelOriginalRepresentativeRef*out){F*f=v;assert(p.object==&items_obj);FAIL('O');*out=R(&enum_obj);return true;}
static bool move(void*v,MarvelOriginalRepresentativeRef e,bool*out){F*f=v;assert(e.object==&enum_obj);FAIL('m');*out=f->i++<f->count;return true;}
static bool current(void*v,MarvelOriginalRepresentativeRef e,MarvelOriginalRepresentativeRef*out){F*f=v;assert(e.object==&enum_obj&&f->i>0&&f->i<=3);FAIL('c');*out=R(&rows[f->i-1]);return true;}
static bool get_stage_name(void*v,MarvelOriginalRepresentativeRef s,MarvelOriginalRepresentativeRef*out){F*f=v;assert(s.object==&rows[f->i-1]);FAIL('g');*out=R(f->i==2?NULL:duplicate_name);return true;}
static bool add(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef s){F*f=v;assert(l.object==&result_list&&f->adds<4);FAIL('a');f->appended[f->adds++]=s;return true;}
static bool dispose(void*v,MarvelOriginalRepresentativeRef e){F*f=v;assert(e.object==&enum_obj);++f->disposed;return visit(f,'D');}
static const MarvelOriginalStageMetadataOps meta={.lifecycle={.owns_stage=owns_stage,.get_next_list=next,.get_pre_list=pre,.get_stage_loc_id=loc},.read_name_field=read_name,.read_index_field=read_index,.get_metadata_literal=literal,.source_starts_with=starts_with,.source_object_get_type=type,.source_box_int32=box,.source_format=format};
static const MarvelOriginalStageIdProviderValuesOps provider={.stages={.owns_stage_list=owns_list,.get_items=items,.get_stage_name=get_stage_name,.get_enumerator=open,.move_next=move,.get_current=current,.dispose=dispose},.owns_id_provider=owns_provider,.new_string_list=new_values,.get_stage_list_singleton=singleton,.add_string=add};
static unsigned checks;
typedef MarvelOriginalRepresentativeResult (*Query)(MarvelOriginalRepresentativeRef,const MarvelOriginalStageMetadataOps*,MarvelOriginalRepresentativeRef*);
static void query_expect(F f,Query q,const char*t,MarvelOriginalRepresentativeResult status,const void*value){MarvelOriginalStageMetadataOps o=meta;o.lifecycle.ctx=&f;MarvelOriginalRepresentativeRef out=R(&sentinel);assert(q(R(&stage_obj),&o,&out)==status&&!strcmp(f.trace,t)&&same(out,R(value)));++checks;}
static void debug_expect(F f,const char*t,MarvelOriginalRepresentativeResult status,bool initial,bool value){MarvelOriginalStageMetadataOps o=meta;o.lifecycle.ctx=&f;bool out=initial;assert(marvel_original_stage_data_is_debug_only(R(&stage_obj),&o,&out)==status&&!strcmp(f.trace,t)&&out==value);++checks;}
static void values_expect(F f,const char*t,MarvelOriginalRepresentativeResult status,const void*value,unsigned added,unsigned disposed){MarvelOriginalStageIdProviderValuesOps o=provider;o.stages.ctx=&f;MarvelOriginalRepresentativeRef out=R(&sentinel);assert(marvel_original_stage_id_provider_get_values(R(&provider_obj),&o,&out)==status&&!strcmp(f.trace,t)&&same(out,R(value))&&f.adds==added&&f.disposed==disposed);for(unsigned i=0;i<added;++i)assert(f.appended[i].object==(i==1?NULL:duplicate_name));++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    const Query q[]={marvel_original_stage_data_get_name,marvel_original_stage_data_get_id,marvel_original_stage_data_get_item_label};for(unsigned i=0;i<3;++i){query_expect((F){0},q[i],"n",yes,stage_name);query_expect((F){.null_name=true},q[i],"n",yes,NULL);}
    query_expect((F){0},marvel_original_stage_data_get_class,"T",yes,&type_obj);
    query_expect((F){0},marvel_original_stage_data_get_next_stage_ids,"N",yes,&next_obj);
    query_expect((F){0},marvel_original_stage_data_get_prerequisite_stage_ids,"P",yes,&pre_obj);
    query_expect((F){0},marvel_original_stage_data_get_stage_name,"K",yes,&loc_obj);
    debug_expect((F){.debug=true},"nLs",yes,false,true);debug_expect((F){0},"nLs",yes,true,false);debug_expect((F){.null_name=true},"nL",no,true,true);
    query_expect((F){.null_name=true},marvel_original_stage_data_to_string,"Libnf",yes,formatted);
    for(size_t i=1;i<=5;++i){char p[16]={0};memcpy(p,"Libnf",i);query_expect((F){.fail=i},marvel_original_stage_data_to_string,p,no,&sentinel);}
    for(size_t i=1;i<=3;++i){char p[16]={0};memcpy(p,"nLs",i);debug_expect((F){.fail=i},p,no,true,true);}
    const char*full="VMIOmcgamcgamcgamD";values_expect((F){.count=3},full,yes,&result_list,3,1);values_expect((F){0},"VMIOmD",yes,&result_list,0,1);
    for(size_t i=1;i<=strlen(full);++i){char p[64]={0};memcpy(p,full,i);unsigned d=0,added=0;bool opened=false;for(size_t j=0;j<i;++j){if(p[j]=='O'&&j+1<i)opened=true;if(p[j]=='D'){opened=false;++d;}if(p[j]=='a'&&j+1<i)++added;}if(opened){strcat(p,"D");++d;}values_expect((F){.count=3,.fail=i},p,no,&sentinel,added,d);}
    F f={0};MarvelOriginalStageMetadataOps o=meta;o.lifecycle.ctx=&f;int32_t i=0;assert(marvel_original_stage_data_get_index(R(&stage_obj),&o,&i)==yes&&i==-37&&!strcmp(f.trace,"i"));++checks;
    printf("PASS %u shared stage metadata checks\n",checks);return 0;
}

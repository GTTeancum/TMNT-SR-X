#include "marvel_original_collection_index.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int id_obj=1,typed_id=2,typed_default=3,field_addr=4,local_addr=5,boxed_id=6,boxed_default=7,stage_obj=8,sentinel=9;
static const int managers[2]={10,11};static const char text_name[]="name result",text_index[]="index result",empty_text[]="";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[64];size_t n,fail;int32_t index,resolved;unsigned boxes,managers,writes;bool empty,null_manager,deny_target,null_result;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define ID assert(same(id,R(&id_obj)))
static bool owns(void*v,MarvelOriginalRepresentativeRef id){(void)v;return same(id,R(&id_obj));}
static bool target(void*v,MarvelOriginalRepresentativeRef id){F*f=v;return !f->deny_target&&same(id,R(&id_obj));}
static bool read_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;FAIL('r');out->token=R(&typed_id);return true;}
static bool box(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue x,MarvelOriginalRepresentativeRef*out){F*f=v;ID;FAIL('b');if(f->boxes==0){assert(x.token.object==&typed_id);*out=R(f->empty?NULL:&boxed_id);}else if(f->boxes==1){assert(x.token.object==&local_addr);*out=R(NULL);}else{assert(f->boxes==2&&x.token.object==&typed_default);*out=R(&boxed_default);}++f->boxes;return true;}
static bool addr(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){F*f=v;ID;FAIL('a');out->token=R(&field_addr);return true;}
static bool local(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){F*f=v;ID;FAIL('l');out->token=R(&local_addr);return true;}
static bool read_addr(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalCollectionValue*out){F*f=v;ID;assert(a.token.object==&local_addr);FAIL('v');out->token=R(&local_addr);return true;}
static bool copy(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalCollectionAddress b){F*f=v;ID;assert(a.token.object==&field_addr&&b.token.object==&local_addr);return visit(f,'c');}
static bool def(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;FAIL('d');out->token=R(&typed_default);return true;}
static bool compare(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalRepresentativeRef b,int32_t*out){F*f=v;ID;assert(a.token.object==&local_addr&&b.object==&boxed_default);FAIL('q');*out=1;return true;}
static bool read_index(void*v,MarvelOriginalRepresentativeRef id,int32_t*out){F*f=v;ID;FAIL('i');*out=f->index;return true;}
static bool write_index(void*v,MarvelOriginalRepresentativeRef id,int32_t x){F*f=v;ID;assert(x==f->resolved);FAIL('W');f->index=x;++f->writes;return true;}
static bool get_manager(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('M');assert(f->managers<2);*out=R(f->null_manager?NULL:&managers[f->managers]);++f->managers;return true;}
static bool name_index(void*v,MarvelOriginalRepresentativeRef m,MarvelOriginalCollectionValue name,int32_t*out){F*f=v;assert(m.object==&managers[f->managers-1]&&name.token.object==&typed_id);FAIL('N');*out=f->resolved;return true;}
static bool get_stage(void*v,MarvelOriginalRepresentativeRef m,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(m.object==&managers[f->managers-1]&&i==f->index);FAIL('S');*out=R(f->null_result?NULL:&stage_obj);return true;}
static bool get_name(void*v,MarvelOriginalRepresentativeRef m,MarvelOriginalCollectionValue name,MarvelOriginalRepresentativeRef*out){F*f=v;assert(m.object==&managers[f->managers-1]&&name.token.object==&typed_id);FAIL('F');*out=R(f->null_result?NULL:text_name);return true;}
static bool get_index_text(void*v,MarvelOriginalRepresentativeRef m,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(m.object==&managers[f->managers-1]&&i==f->index);FAIL('X');*out=R(f->null_result?NULL:text_index);return true;}
static bool empty_literal(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('E');*out=R(empty_text);return true;}
static const MarvelOriginalIndexedIdOps indexed={.collection={.owns_collection_id=owns,.read_id_value=read_id,.source_box=box,.get_id_address=addr,.init_default_local=local,.read_address_value=read_addr,.copy_value_to_local=copy,.get_default_value=def,.source_compare_to=compare},.owns_indexed_id=owns,.owns_inherited_get_id=target,.read_index=read_index,.write_index=write_index};
static unsigned checks;
static void expect(F f,bool stage,const char*trace,MarvelOriginalRepresentativeResult status,const void*value,unsigned writes){MarvelOriginalStageIdOps s={indexed,get_manager,name_index,get_stage};MarvelOriginalLocIdOps l={indexed,get_manager,name_index,get_name,get_index_text,empty_literal};s.indexed.collection.ctx=l.indexed.collection.ctx=&f;MarvelOriginalRepresentativeRef out=R(&sentinel);MarvelOriginalRepresentativeResult got=stage?marvel_original_stage_id_get_stage(R(&id_obj),&s,&out):marvel_original_loc_id_get_string(R(&id_obj),&l,&out);assert(got==status&&!strcmp(f.trace,trace)&&same(out,R(value))&&f.writes==writes);++checks;}
static void valid_expect(F f,const char*trace,MarvelOriginalRepresentativeResult status,bool initial,bool value){MarvelOriginalLocIdOps l={indexed,get_manager,name_index,get_name,get_index_text,empty_literal};l.indexed.collection.ctx=&f;bool out=initial;assert(marvel_original_loc_id_is_valid(R(&id_obj),&l,&out)==status&&!strcmp(f.trace,trace)&&out==value);++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    expect((F){.empty=true},true,"rb",yes,NULL,0);
    expect((F){.index=4},true,"rbalvbcdbqiMiS",yes,&stage_obj,0);
    const char*st="rbalvbcdbqiMrNWMiS";expect((F){.index=-1,.resolved=-1,.null_result=true},true,st,yes,NULL,1);
    expect((F){.empty=true},false,"rbE",yes,empty_text,0);
    expect((F){.index=-2},false,"rbalvbcdbqiiMiX",yes,text_index,0);
    const char*loc="rbalvbcdbqiMrNWiMrF";expect((F){.index=-1,.resolved=-1},false,loc,yes,text_name,1);
    expect((F){.index=-1,.resolved=9},false,"rbalvbcdbqiMrNWiMiX",yes,text_index,1);
    expect((F){.index=-1,.null_manager=true},false,"rbalvbcdbqiMr",no,&sentinel,0);
    expect((F){.index=-1,.deny_target=true},false,"rbalvbcdbqiM",no,&sentinel,0);
    valid_expect((F){.index=-2},"ii",yes,false,true);
    valid_expect((F){.index=-1,.empty=true},"irbi",yes,true,false);
    valid_expect((F){.index=-1,.resolved=-1},"irbalvbcdbqMrNWi",yes,true,false);
    valid_expect((F){.index=-1,.resolved=-2},"irbalvbcdbqMrNWi",yes,false,true);
    const char*traces[]={st,loc};for(unsigned k=0;k<2;++k)for(size_t i=1;i<=strlen(traces[k]);++i){char p[64]={0};memcpy(p,traces[k],i);unsigned writes=0;for(size_t j=0;j+1<i;++j)writes+=p[j]=='W';expect((F){.index=-1,.resolved=-1,.fail=i},k==0,p,no,&sentinel,writes);}
    F f={.index=-37};MarvelOriginalIndexedIdOps o=indexed;o.collection.ctx=&f;int32_t out=0;assert(marvel_original_indexed_get_index(R(&id_obj),&o,&out)==yes&&out==-37&&!strcmp(f.trace,"i"));++checks;
    printf("PASS %u shared StageID/LocID indexed queries\n",checks);return 0;
}

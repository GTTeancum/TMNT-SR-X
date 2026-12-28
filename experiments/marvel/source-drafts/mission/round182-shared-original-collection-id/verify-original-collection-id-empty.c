#include "marvel_original_collection_id.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int id_obj=1;
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct V{int value;bool null_box;}V;
typedef struct F{char trace[32];size_t n,fail;unsigned boxes;bool local_null,default_null,init_null,expect_local,mutate;int init,changed,default_v,compare;V field,local,snapshot,def,box[3];}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define ID assert(same(id,R(&id_obj)))
static bool owns(void*v,MarvelOriginalRepresentativeRef id){(void)v;return same(id,R(&id_obj));}
static bool read_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;FAIL('r');f->field=(V){f->init,f->init_null};f->snapshot=f->field;out->token=R(&f->snapshot);return true;}
static bool box(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue x,MarvelOriginalRepresentativeRef*out){F*f=v;ID;assert(f->boxes<3);FAIL('b');const V*p=x.token.object;assert(p==&f->snapshot||p==&f->local||p==&f->def);f->box[f->boxes]=*p;*out=R(p->null_box?NULL:&f->box[f->boxes]);++f->boxes;return true;}
static bool get_addr(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){F*f=v;ID;FAIL('a');out->token=R(&f->field);return true;}
static bool init_local(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){F*f=v;ID;FAIL('l');f->local=(V){0,f->local_null};out->token=R(&f->local);return true;}
static bool read_addr(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress p,MarvelOriginalCollectionValue*out){F*f=v;ID;assert(p.token.object==&f->local);FAIL('v');out->token=R(&f->local);return true;}
static bool copy_local(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress src,MarvelOriginalCollectionAddress dst){F*f=v;ID;assert(src.token.object==&f->field&&dst.token.object==&f->local);FAIL('c');f->local=f->field;return true;}
static bool get_default(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;FAIL('d');f->def=(V){f->default_v,f->default_null};if(f->mutate)f->field.value=f->changed;out->token=R(&f->def);return true;}
static bool compare(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalRepresentativeRef b,int32_t*out){F*f=v;ID;assert(a.token.object==(f->expect_local?&f->local:&f->field));assert(b.object==(f->default_null?NULL:&f->box[2]));const V*p=a.token.object;assert(p->value==(f->expect_local||!f->mutate?f->init:f->changed));FAIL('q');*out=f->compare;return true;}
static const MarvelOriginalCollectionIdEmptyOps ops={.owns_collection_id=owns,.read_id_value=read_id,.source_box=box,.get_id_address=get_addr,.init_default_local=init_local,.read_address_value=read_addr,.copy_value_to_local=copy_local,.get_default_value=get_default,.source_compare_to=compare};
static unsigned checks;
static void expect(F f,const char*trace,MarvelOriginalRepresentativeResult result,bool initial,bool value){MarvelOriginalCollectionIdEmptyOps o=ops;o.ctx=&f;bool out=initial;assert(marvel_original_collection_id_is_empty(R(&id_obj),&o,&out)==result);assert(!strcmp(f.trace,trace)&&out==value);++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    expect((F){.init_null=true},"rb",yes,false,true);
    F f={.init=5,.changed=7,.default_v=7,.mutate=true};const char*val="rbalvbdbq";
    expect(f,val,yes,false,true);
    f.local_null=true;f.expect_local=true;f.compare=-1;const char*ref="rbalvbcdbq";
    expect(f,ref,yes,true,false);
    f.default_null=true;f.compare=4;expect(f,ref,yes,true,false);
    f.default_null=false;f.compare=0;expect(f,ref,yes,false,true);
    for(unsigned j=0;j<2;++j){const char*t=j?ref:val;F g={.init=5,.changed=7,.default_v=7,.mutate=true,.local_null=j!=0,.expect_local=j!=0};for(size_t i=1;i<=strlen(t);++i){char p[32]={0};memcpy(p,t,i);g.fail=i;expect(g,p,no,true,true);expect(g,p,no,false,false);}}
    bool out=true;assert(marvel_original_collection_id_is_empty(R(NULL),&ops,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&out);++checks;
    printf("PASS %u shared CollectionID.IsEmpty checks\n",checks);return 0;
}

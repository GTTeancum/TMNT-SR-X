#include "marvel_original_stage_list_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int owner_obj=1,list_obj=2,enum_obj=3,sentinel=4;
static const char a[]="Alpha",b[]="Beta",b2[]="Beta",input_b[]="Beta",input_missing[]="beta";
typedef struct Stage{int32_t index;const char*name;}Stage;
static const Stage rows[]={{40,a},{-1,b},{40,b2},{0,NULL}};
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct Closure{int32_t index;MarvelOriginalRepresentativeRef name;MarvelOriginalStageFindKind kind;}Closure;
typedef struct Pred{MarvelOriginalRepresentativeRef owner,closure;const MarvelOriginalStageListLookupOps*ops;MarvelOriginalStagePredicateFn fn;}Pred;
typedef struct F{char trace[128];size_t n,fail;unsigned i,count,disposed;bool null_list,null_row;Closure closure;Pred pred;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
static bool owns(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&owner_obj));}
static bool items(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(o,R(&owner_obj)));FAIL('I');*out=R(f->null_list?NULL:&list_obj);return true;}
static bool name(void*v,MarvelOriginalRepresentativeRef s,MarvelOriginalRepresentativeRef*out){F*f=v;const Stage*p=s.object;assert(p>=rows&&p<rows+4);FAIL('n');*out=R(p->name);return true;}
static bool index_get(void*v,MarvelOriginalRepresentativeRef s,int32_t*out){F*f=v;const Stage*p=s.object;assert(p>=rows&&p<rows+4);FAIL('x');*out=p->index;return true;}
static bool equal(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){F*f=v;FAIL('e');*out=same(a,b)||(a.object&&b.object&&!strcmp(a.object,b.object));return true;}
static bool open(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(l,R(&list_obj)));FAIL('O');*out=R(&enum_obj);return true;}
static bool move(void*v,MarvelOriginalRepresentativeRef e,bool*out){F*f=v;assert(same(e,R(&enum_obj)));FAIL('m');*out=f->i++<f->count;return true;}
static bool current(void*v,MarvelOriginalRepresentativeRef e,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(e,R(&enum_obj))&&f->i>0&&f->i<=4);FAIL('c');*out=R(f->null_row?NULL:&rows[f->i-1]);return true;}
static bool dispose(void*v,MarvelOriginalRepresentativeRef e){F*f=v;assert(same(e,R(&enum_obj)));++f->disposed;return visit(f,'D');}
static bool new_closure(void*v,MarvelOriginalStageFindKind k,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('C');f->closure.kind=k;*out=R(&f->closure);return true;}
static bool write_index(void*v,MarvelOriginalRepresentativeRef c,int32_t x){F*f=v;assert(same(c,R(&f->closure))&&f->closure.kind==MARVEL_ORIGINAL_STAGE_FIND_INDEX);FAIL('W');f->closure.index=x;return true;}
static bool write_name(void*v,MarvelOriginalRepresentativeRef c,MarvelOriginalRepresentativeRef n){F*f=v;assert(same(c,R(&f->closure))&&f->closure.kind==MARVEL_ORIGINAL_STAGE_FIND_NAME);FAIL('N');f->closure.name=n;return true;}
static bool read_index(void*v,MarvelOriginalRepresentativeRef c,int32_t*out){F*f=v;assert(same(c,R(&f->closure)));FAIL('r');*out=f->closure.index;return true;}
static bool read_name(void*v,MarvelOriginalRepresentativeRef c,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(c,R(&f->closure)));FAIL('h');*out=f->closure.name;return true;}
static bool new_pred(void*v,MarvelOriginalStageFindKind k,MarvelOriginalRepresentativeRef c,const MarvelOriginalStageListLookupOps*o,MarvelOriginalRepresentativeRef owner,MarvelOriginalStagePredicateFn fn,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(c,R(&f->closure))&&f->closure.kind==k&&same(owner,R(&owner_obj))&&fn);FAIL('P');f->pred=(Pred){owner,c,o,fn};*out=R(&f->pred);return true;}
static bool find(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef p,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(l,R(&list_obj))&&same(p,R(&f->pred)));FAIL('F');*out=R(NULL);for(unsigned i=0;i<f->count;++i){bool match;MarvelOriginalRepresentativeRef s=R(f->null_row?NULL:&rows[i]);if(!f->pred.fn(f->pred.owner,f->pred.ops,f->pred.closure,s,&match))return false;if(match){*out=s;break;}}return true;}
static const MarvelOriginalStageListLookupOps ops={.owns_stage_list=owns,.get_items=items,.get_stage_name=name,.get_stage_index=index_get,.source_string_equal=equal,.get_enumerator=open,.move_next=move,.get_current=current,.dispose=dispose,.new_closure=new_closure,.write_captured_index=write_index,.write_captured_name=write_name,.read_captured_index=read_index,.read_captured_name=read_name,.new_predicate=new_pred,.list_find=find};
static unsigned checks;
static void index_expect(F f,MarvelOriginalRepresentativeRef n,const char*t,MarvelOriginalRepresentativeResult status,int32_t value,unsigned disposed){MarvelOriginalStageListLookupOps o=ops;o.ctx=&f;int32_t out=999;assert(marvel_original_stage_list_get_index_by_name(R(&owner_obj),&o,n,&out)==status&&!strcmp(f.trace,t)&&out==value&&f.disposed==disposed);++checks;}
static void data_expect(F f,bool by_name,int32_t i,MarvelOriginalRepresentativeRef n,const char*t,MarvelOriginalRepresentativeResult status,const void*value){MarvelOriginalStageListLookupOps o=ops;o.ctx=&f;MarvelOriginalRepresentativeRef out=R(&sentinel);MarvelOriginalRepresentativeResult got=by_name?marvel_original_stage_list_get_data_by_name(R(&owner_obj),&o,n,&out):marvel_original_stage_list_get_data_by_index(R(&owner_obj),&o,i,&out);assert(got==status&&!strcmp(f.trace,t)&&same(out,R(value))&&f.disposed==0);++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    F f={.count=4};const char*enum_trace="IOmcnemcnexD";
    index_expect(f,R(input_b),enum_trace,yes,-1,1);
    index_expect(f,R(a),"IOmcnexD",yes,40,1);
    index_expect(f,R(input_missing),"IOmcnemcnemcnemcnemD",yes,-1,1);
    index_expect(f,R(NULL),"IOmcnemcnemcnemcnexD",yes,0,1);
    index_expect((F){.count=1,.null_row=true},R(a),"IOmcD",no,999,1);
    const char*it="CWIPFxrxr";data_expect(f,false,-1,R(NULL),it,yes,&rows[1]);
    data_expect(f,false,40,R(NULL),"CWIPFxr",yes,&rows[0]);
    data_expect(f,false,1,R(NULL),"CWIPFxrxrxrxr",yes,NULL);
    const char*nt="CNIPFnhenhe";data_expect(f,true,0,R(input_b),nt,yes,&rows[1]);
    data_expect(f,true,0,R(NULL),"CNIPFnhenhenhenhe",yes,&rows[3]);
    data_expect((F){.null_list=true},false,-1,R(NULL),"CWIP",no,&sentinel);
    data_expect((F){.null_row=true,.count=1},false,-1,R(NULL),"CWIPF",no,&sentinel);
    for(size_t i=1;i<=strlen(enum_trace);++i){char p[128]={0};memcpy(p,enum_trace,i);unsigned d=0;bool opened=i>2;if(opened){d=1;if(enum_trace[i-1]!='D')strcat(p,"D");}f.fail=i;index_expect(f,R(input_b),p,no,999,d);}
    const char*traces[]={it,nt};for(unsigned j=0;j<2;++j)for(size_t i=1;i<=strlen(traces[j]);++i){char p[128]={0};memcpy(p,traces[j],i);f.fail=i;data_expect(f,j!=0,-1,R(input_b),p,no,&sentinel);}
    printf("PASS %u shared StageList lookups\n",checks);return 0;
}

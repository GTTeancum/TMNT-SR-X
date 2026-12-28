#include "marvel_original_collection_index.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int id_obj=1,typed_name=2,typed_default=3,field=4,local_addr=5,box_name=6,box_default=7,manager_obj=8,items_obj=9,enum_obj=10,stage_obj=11,ids_obj=12,language_list=13,all_obj=14,sentinel=15;
static const char name[]="Key",actual_name[]="Key",invalid_prefix[]="INVALID STRING: ",diagnostic[]="test diagnostic",text[]="test text",empty_literal[]="";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[128];size_t n,fail;int32_t index,loc_resolved,captured;unsigned boxes,writes,enum_disposed,moves;bool empty;const MarvelOriginalStageListLookupOps*pred_ops;MarvelOriginalStagePredicateFn pred_fn;int closure,pred;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define ID assert(same(id,R(&id_obj)))
#define OWNER assert(same(owner,R(&manager_obj)))
static bool own_id(void*v,MarvelOriginalRepresentativeRef id){(void)v;return same(id,R(&id_obj));}
static bool own_manager(void*v,MarvelOriginalRepresentativeRef owner){(void)v;return same(owner,R(&manager_obj));}
static bool read_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;FAIL('r');out->token=R(&typed_name);return true;}
static bool box(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue x,MarvelOriginalRepresentativeRef*out){F*f=v;ID;FAIL('b');if(f->boxes==0){assert(x.token.object==&typed_name);*out=R(f->empty?NULL:&box_name);}else if(f->boxes==1){assert(x.token.object==&local_addr);*out=R(NULL);}else{assert(f->boxes==2&&x.token.object==&typed_default);*out=R(&box_default);}++f->boxes;return true;}
static bool addr(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){F*f=v;ID;FAIL('a');out->token=R(&field);return true;}
static bool local(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){F*f=v;ID;FAIL('l');out->token=R(&local_addr);return true;}
static bool read_addr(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalCollectionValue*out){F*f=v;ID;assert(a.token.object==&local_addr);FAIL('v');out->token=R(&local_addr);return true;}
static bool copy(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalCollectionAddress b){F*f=v;ID;assert(a.token.object==&field&&b.token.object==&local_addr);return visit(f,'c');}
static bool def(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;FAIL('d');out->token=R(&typed_default);return true;}
static bool compare(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalRepresentativeRef b,int32_t*out){F*f=v;ID;assert(a.token.object==&local_addr&&b.object==&box_default);FAIL('q');*out=1;return true;}
static bool read_index(void*v,MarvelOriginalRepresentativeRef id,int32_t*out){F*f=v;ID;FAIL('i');*out=f->index;return true;}
static bool write_index(void*v,MarvelOriginalRepresentativeRef id,int32_t x){F*f=v;ID;FAIL('W');f->index=x;++f->writes;return true;}
static bool manager(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('M');*out=R(&manager_obj);return true;}
static bool unwrap(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue x,MarvelOriginalRepresentativeRef*out){F*f=v;ID;assert(x.token.object==&typed_name);FAIL('U');*out=R(name);return true;}
static bool old_index(void*v,MarvelOriginalRepresentativeRef m,MarvelOriginalCollectionValue x,int32_t*out){(void)v;(void)m;(void)x;(void)out;assert(0);return false;}
static bool old_data(void*v,MarvelOriginalRepresentativeRef m,int32_t x,MarvelOriginalRepresentativeRef*out){(void)v;(void)m;(void)x;(void)out;assert(0);return false;}
static bool old_name(void*v,MarvelOriginalRepresentativeRef m,MarvelOriginalCollectionValue x,MarvelOriginalRepresentativeRef*out){(void)v;(void)m;(void)x;(void)out;assert(0);return false;}
static bool items(void*v,MarvelOriginalRepresentativeRef owner,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;FAIL('I');*out=R(&items_obj);return true;}
static bool stage_name(void*v,MarvelOriginalRepresentativeRef s,MarvelOriginalRepresentativeRef*out){F*f=v;assert(s.object==&stage_obj);FAIL('n');*out=R(actual_name);return true;}
static bool stage_index(void*v,MarvelOriginalRepresentativeRef s,int32_t*out){F*f=v;assert(s.object==&stage_obj);FAIL('x');*out=40;return true;}
static bool equal(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){F*f=v;assert(a.object==actual_name&&b.object==name);FAIL('e');*out=!strcmp(a.object,b.object);return true;}
static bool open(void*v,MarvelOriginalRepresentativeRef i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(i.object==&items_obj);FAIL('O');*out=R(&enum_obj);return true;}
static bool move(void*v,MarvelOriginalRepresentativeRef e,bool*out){F*f=v;assert(e.object==&enum_obj);FAIL('m');*out=f->moves++==0;return true;}
static bool current(void*v,MarvelOriginalRepresentativeRef e,MarvelOriginalRepresentativeRef*out){F*f=v;assert(e.object==&enum_obj);FAIL('c');*out=R(&stage_obj);return true;}
static bool dispose(void*v,MarvelOriginalRepresentativeRef e){F*f=v;assert(e.object==&enum_obj);++f->enum_disposed;return visit(f,'D');}
static bool closure(void*v,MarvelOriginalStageFindKind k,MarvelOriginalRepresentativeRef*out){F*f=v;assert(k==MARVEL_ORIGINAL_STAGE_FIND_INDEX);FAIL('C');*out=R(&f->closure);return true;}
static bool capture(void*v,MarvelOriginalRepresentativeRef c,int32_t x){F*f=v;assert(c.object==&f->closure);FAIL('K');f->captured=x;return true;}
static bool read_capture(void*v,MarvelOriginalRepresentativeRef c,int32_t*out){F*f=v;assert(c.object==&f->closure);FAIL('z');*out=f->captured;return true;}
static bool pred(void*v,MarvelOriginalStageFindKind k,MarvelOriginalRepresentativeRef c,const MarvelOriginalStageListLookupOps*o,MarvelOriginalRepresentativeRef owner,MarvelOriginalStagePredicateFn fn,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;assert(k==MARVEL_ORIGINAL_STAGE_FIND_INDEX&&c.object==&f->closure);FAIL('P');f->pred_ops=o;f->pred_fn=fn;*out=R(&f->pred);return true;}
static bool find(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef p,MarvelOriginalRepresentativeRef*out){F*f=v;assert(l.object==&items_obj&&p.object==&f->pred);FAIL('F');bool match;if(!f->pred_fn(R(&manager_obj),f->pred_ops,R(&f->closure),R(&stage_obj),&match))return false;*out=R(match?&stage_obj:NULL);return true;}
static bool null_empty(void*v,MarvelOriginalRepresentativeRef n,bool*out){F*f=v;assert(n.object==name);FAIL('e');*out=false;return true;}
static bool loc_ids(void*v,MarvelOriginalRepresentativeRef owner,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;FAIL('j');*out=R(&ids_obj);return true;}
static bool index_of(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef n,int32_t*out){F*f=v;assert(l.object==&ids_obj&&n.object==name);FAIL('f');*out=f->loc_resolved;return true;}
static bool strings(void*v,MarvelOriginalRepresentativeRef owner,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;FAIL('s');*out=R(&all_obj);return true;}
static bool language(void*v,MarvelOriginalRepresentativeRef owner,int32_t*out){F*f=v;OWNER;FAIL('l');*out=0;return true;}
static bool get_list(void*v,MarvelOriginalRepresentativeRef l,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(l.object==&all_obj&&i==0);FAIL('g');*out=R(&language_list);return true;}
static bool count(void*v,MarvelOriginalRepresentativeRef l,int32_t*out){F*f=v;assert(l.object==&language_list);FAIL('c');*out=1;return true;}
static bool text_item(void*v,MarvelOriginalRepresentativeRef l,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(l.object==&language_list&&i==0);FAIL('t');*out=R(text);return true;}
static bool invalid(void*v,MarvelOriginalLocInvalidLiteral k,MarvelOriginalRepresentativeRef*out){F*f=v;assert(k==MARVEL_ORIGINAL_LOC_INVALID_PREFIX);FAIL('L');*out=R(invalid_prefix);return true;}
static bool concat(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef*out){F*f=v;assert(a.object==invalid_prefix&&b.object==name);FAIL('+');*out=R(diagnostic);return true;}
static bool empty_text(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('E');*out=R(empty_literal);return true;}
static const MarvelOriginalIndexedIdOps indexed={.collection={.owns_collection_id=own_id,.read_id_value=read_id,.source_box=box,.get_id_address=addr,.init_default_local=local,.read_address_value=read_addr,.copy_value_to_local=copy,.get_default_value=def,.source_compare_to=compare},.owns_indexed_id=own_id,.owns_inherited_get_id=own_id,.read_index=read_index,.write_index=write_index};
static const MarvelOriginalStageListLookupOps stage_ops={.owns_stage_list=own_manager,.get_items=items,.get_stage_name=stage_name,.get_stage_index=stage_index,.source_string_equal=equal,.get_enumerator=open,.move_next=move,.get_current=current,.dispose=dispose,.new_closure=closure,.write_captured_index=capture,.read_captured_index=read_capture,.new_predicate=pred,.list_find=find};
static const MarvelOriginalLocManagerLookupOps loc_ops={.owns_loc_manager=own_manager,.source_string_is_null_or_empty=null_empty,.read_loc_ids=loc_ids,.index_of=index_of,.read_strings=strings,.read_current_language=language,.get_language_strings=get_list,.get_count=count,.get_string_item=text_item,.get_invalid_literal=invalid,.source_string_concat=concat};
static unsigned checks;
static void expect(F f,bool stage,const char*trace,MarvelOriginalRepresentativeResult status,const void*value,unsigned writes,unsigned disposed){MarvelOriginalStageIdOps s={indexed,manager,old_index,old_data};MarvelOriginalLocIdOps l={indexed,manager,old_index,old_name,old_data,empty_text};MarvelOriginalStageListLookupOps a=stage_ops;MarvelOriginalLocManagerLookupOps b=loc_ops;s.indexed.collection.ctx=l.indexed.collection.ctx=a.ctx=b.ctx=&f;MarvelOriginalRepresentativeRef out=R(&sentinel);MarvelOriginalRepresentativeResult got=stage?marvel_original_stage_id_get_stage_composed(R(&id_obj),&s,&a,unwrap,&out):marvel_original_loc_id_get_string_composed(R(&id_obj),&l,&b,unwrap,&out);assert(got==status&&!strcmp(f.trace,trace)&&same(out,R(value))&&f.writes==writes&&f.enum_disposed==disposed);++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    const char*st="rbalvbcdbqiMrUIOmcnexDWMiCKIPFxz";expect((F){.index=-1},true,st,yes,&stage_obj,1,1);
    expect((F){.index=40},true,"rbalvbcdbqiMiCKIPFxz",yes,&stage_obj,0,0);
    const char*loc="rbalvbcdbqiMrUejfWiMrUejfL+";expect((F){.index=-1,.loc_resolved=-1},false,loc,yes,diagnostic,1,0);
    expect((F){.index=-1,.loc_resolved=0},false,"rbalvbcdbqiMrUejfWiMislgcslgt",yes,text,1,0);
    expect((F){.empty=true},false,"rbE",yes,empty_literal,0,0);
    const char*traces[]={st,loc};for(unsigned k=0;k<2;++k)for(size_t i=1;i<=strlen(traces[k]);++i){char p[128]={0};memcpy(p,traces[k],i);unsigned w=0,d=0;bool opened=false;for(size_t j=0;j<i;++j){char c=p[j];if(c=='W'&&j+1<i)++w;if(c=='O'&&j+1<i)opened=true;if(c=='D'){opened=false;++d;}}if(opened){strcat(p,"D");++d;}expect((F){.index=-1,.loc_resolved=-1,.fail=i},k==0,p,no,&sentinel,w,d);}
    F f={.index=-1,.loc_resolved=0};MarvelOriginalLocIdOps l={indexed,manager,old_index,old_name,old_data,empty_text};MarvelOriginalLocManagerLookupOps b=loc_ops;l.indexed.collection.ctx=b.ctx=&f;bool ok=false;assert(marvel_original_loc_id_is_valid_composed(R(&id_obj),&l,&b,unwrap,&ok)==yes&&ok&&!strcmp(f.trace,"irbalvbcdbqMrUejfWi"));++checks;
    F other={0};b.ctx=&other;MarvelOriginalRepresentativeRef out=R(&sentinel);size_t old=f.n;assert(marvel_original_loc_id_get_string_composed(R(&id_obj),&l,&b,unwrap,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&same(out,R(&sentinel))&&f.n==old&&other.n==0);++checks;
    printf("PASS %u shared indexed-ID/manager composition checks\n",checks);return 0;
}

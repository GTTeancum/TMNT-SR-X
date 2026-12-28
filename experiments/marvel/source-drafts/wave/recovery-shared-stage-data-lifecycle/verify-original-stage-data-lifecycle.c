#include "marvel_original_stage_data_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int owner_obj=1,loc_obj=2,next_old=3,pre_old=4,char_arr=5,string_arr=6,sentinel=7;
static const char stage_literal[]="Stage",prologue_literal[]="Prologue",prefix[]="lvl",name[]="Stage7",suffix[]="7",loc_text[]="test loc",next_text[]="A,, B",pre_text[]="",a[]="A",b[]="",c[]=" B";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[128];size_t n,fail,throw_at;int32_t index;unsigned names,clears,lists,ids,adds,writes,prologues,episodes;bool null_third,prologue;int32_t episode;int newlists[2],newids[3];}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define OWNER assert(same(o,R(&owner_obj)))
#define SCALL(ch) if(!visit(f,ch))return MARVEL_ORIGINAL_STAGE_CALL_INCOMPLETE;else if(f->n==f->throw_at)return MARVEL_ORIGINAL_STAGE_CALL_THREW
static bool owns(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&owner_obj));}
static bool literal(void*v,MarvelOriginalStageLiteral k,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('L');*out=R(k==MARVEL_ORIGINAL_STAGE_LITERAL_STAGE?stage_literal:k==MARVEL_ORIGINAL_STAGE_LITERAL_PROLOGUE?prologue_literal:prefix);return true;}
static MarvelOriginalStageCallResult get_name(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;SCALL('g');++f->names;*out=R(f->null_third&&f->names==3?NULL:f->prologue?prologue_literal:name);return MARVEL_ORIGINAL_STAGE_CALL_RETURNED;}
static bool equal(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){F*f=v;assert(b.object==prologue_literal);FAIL('q');*out=a.object==prologue_literal;return true;}
static bool prologue(void*v,MarvelOriginalRepresentativeRef o,bool x){F*f=v;OWNER;assert(x==f->prologue);FAIL('p');++f->prologues;return true;}
static bool index_of(void*v,MarvelOriginalRepresentativeRef n,MarvelOriginalRepresentativeRef term,int32_t*out){F*f=v;assert(n.object==(f->prologue?prologue_literal:name)&&term.object==stage_literal);FAIL('i');*out=f->index;return true;}
static MarvelOriginalStageCallResult length(void*v,MarvelOriginalRepresentativeRef x,int32_t*out){F*f=v;assert(x.object==stage_literal);SCALL('l');*out=5;return MARVEL_ORIGINAL_STAGE_CALL_RETURNED;}
static MarvelOriginalStageCallResult substring(void*v,MarvelOriginalRepresentativeRef n,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(n.object==name&&i==f->index+5);SCALL('s');*out=R(suffix);return MARVEL_ORIGINAL_STAGE_CALL_RETURNED;}
static MarvelOriginalStageCallResult convert(void*v,MarvelOriginalRepresentativeRef p,int32_t*out){F*f=v;assert(p.object==suffix);SCALL('v');*out=7;return MARVEL_ORIGINAL_STAGE_CALL_RETURNED;}
static MarvelOriginalStageCallResult set_episode(void*v,MarvelOriginalRepresentativeRef o,int32_t x){F*f=v;OWNER;assert(x==7);SCALL('E');f->episode=x;++f->episodes;return MARVEL_ORIGINAL_STAGE_CALL_RETURNED;}
static bool loc(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;FAIL('a');*out=R(&loc_obj);return true;}
static bool concat(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef*out){F*f=v;assert(a.object==prefix&&b.object==name);FAIL('+');*out=R(loc_text);return true;}
static bool set_loc(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef s){F*f=v;assert(l.object==&loc_obj&&s.object==loc_text);return visit(f,'S');}
static bool next_list(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;FAIL('N');*out=R(&next_old);return true;}
static bool pre_list(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;assert(f->writes==1);FAIL('P');*out=R(&pre_old);return true;}
static bool clear(void*v,MarvelOriginalRepresentativeRef l){F*f=v;assert(l.object==(f->clears?&pre_old:&next_old));FAIL('C');++f->clears;return true;}
static bool get_next(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;assert(f->clears==1);FAIL('n');*out=R(next_text);return true;}
static bool get_pre(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;OWNER;assert(f->clears==2);FAIL('p');*out=R(pre_text);return true;}
static bool write_next(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef l){F*f=v;OWNER;assert(l.object==&f->newlists[0]&&f->adds==3);FAIL('W');++f->writes;return true;}
static bool write_pre(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef l){F*f=v;OWNER;assert(l.object==&f->newlists[1]&&f->adds==3);FAIL('V');++f->writes;return true;}
static bool new_list(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;assert(f->lists<2);FAIL('O');*out=R(&f->newlists[f->lists++]);return true;}
static bool empty(void*v,MarvelOriginalRepresentativeRef s,bool*out){F*f=v;FAIL('e');*out=!s.object||!*((const char*)s.object);return true;}
static bool chars(void*v,int32_t n,MarvelOriginalRepresentativeRef*out){F*f=v;assert(n==1);FAIL('A');*out=R(&char_arr);return true;}
static bool set_char(void*v,MarvelOriginalRepresentativeRef arr,int32_t i,uint16_t ch){F*f=v;assert(arr.object==&char_arr&&i==0&&ch==44);return visit(f,'k');}
static bool split(void*v,MarvelOriginalRepresentativeRef s,MarvelOriginalRepresentativeRef arr,MarvelOriginalRepresentativeRef*out){F*f=v;assert(s.object==next_text&&arr.object==&char_arr);FAIL('T');*out=R(&string_arr);return true;}
static bool arr_len(void*v,MarvelOriginalRepresentativeRef arr,int32_t*out){F*f=v;assert(arr.object==&string_arr);FAIL('z');*out=3;return true;}
static bool arr_item(void*v,MarvelOriginalRepresentativeRef arr,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;const void*parts[]={a,b,c};assert(arr.object==&string_arr&&i>=0&&i<3);FAIL('t');*out=R(parts[i]);return true;}
static bool new_id(void*v,MarvelOriginalRepresentativeRef s,MarvelOriginalRepresentativeRef*out){F*f=v;const void*parts[]={a,b,c};assert(f->ids<3&&s.object==parts[f->ids]);FAIL('D');*out=R(&f->newids[f->ids++]);return true;}
static bool add(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef s){F*f=v;assert(l.object==&f->newlists[0]&&f->adds<3&&s.object==&f->newids[f->adds]);FAIL('d');++f->adds;return true;}
static const MarvelOriginalStageDataLifecycleOps ops={.owns_stage=owns,.get_literal=literal,.get_name=get_name,.source_string_equal=equal,.set_is_prologue=prologue,.source_string_index_of=index_of,.source_string_length=length,.source_string_substring=substring,.source_convert_to_int32=convert,.set_episode_number=set_episode,.get_stage_loc_id=loc,.source_string_concat=concat,.virtual_set_loc_id=set_loc,.get_next_list=next_list,.get_pre_list=pre_list,.clear_stage_ids=clear,.get_next_stages=get_next,.get_prerequisites=get_pre,.write_next_list=write_next,.write_pre_list=write_pre,.new_stage_id_list=new_list,.source_is_null_or_empty=empty,.new_char_array=chars,.set_char=set_char,.source_split=split,.get_array_length=arr_len,.get_array_string=arr_item,.new_stage_id=new_id,.add_stage_id=add};
static unsigned checks;
static void setup_expect(F f,const char*t,MarvelOriginalRepresentativeResult status,unsigned episodes){MarvelOriginalStageDataLifecycleOps o=ops;o.ctx=&f;assert(marvel_original_stage_data_setup(R(&owner_obj),&o)==status&&!strcmp(f.trace,t)&&f.episodes==episodes);++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    const char*st="LgLqpgiglsvE";setup_expect((F){0},st,yes,1);
    setup_expect((F){.index=-1,.prologue=true},"LgLqpgi",yes,0);
    setup_expect((F){.null_third=true},"LgLqpgigl",yes,0);
    for(size_t i=1;i<=strlen(st);++i){char p[128]={0};memcpy(p,st,i);setup_expect((F){.fail=i},p,no,0);}
    for(size_t i=1;i<=strlen(st);++i)if(strchr("glsvE",st[i-1])){char p[128]={0};memcpy(p,st,i);setup_expect((F){.throw_at=i},p,i>=8?yes:no,0);}
    const char*it="aLg+SNCnOeAkTztDdztDdztDdzWPCpOeV";
    F f={0};MarvelOriginalStageDataLifecycleOps o=ops;o.ctx=&f;assert(marvel_original_stage_data_init(R(&owner_obj),&o)==yes&&!strcmp(f.trace,it)&&f.clears==2&&f.adds==3&&f.writes==2);++checks;
    for(size_t i=1;i<=strlen(it);++i){f=(F){.fail=i};assert(marvel_original_stage_data_init(R(&owner_obj),&o)==no&&f.n==i&&!memcmp(f.trace,it,i));++checks;}
    f=(F){0};MarvelOriginalRepresentativeRef out=R(&sentinel);assert(marvel_original_stage_data_get_list_stages(R(&owner_obj),&o,R(NULL),&out)==yes&&!strcmp(f.trace,"Oe")&&out.object==&f.newlists[0]&&!f.ids);++checks;
    printf("PASS %u shared StageData lifecycle checks\n",checks);return 0;
}

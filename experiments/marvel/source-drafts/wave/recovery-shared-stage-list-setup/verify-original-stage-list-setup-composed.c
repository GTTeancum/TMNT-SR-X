#include "marvel_original_stage_list_setup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int owner_obj=1,list_obj=2,enum_obj=3,debug_obj=4,stage_obj=5,loc_obj=6,next_old=7,pre_old=8,challenges_obj=30,challenge_obj=31,challenge_enum=32;
static const char test_name[]="Test fixture",normal_name[]="Prologue",test_prefix[]="Test",stage_literal[]="Stage",prologue_literal[]="Prologue",loc_prefix[]="lvl",loc_text[]="fixture loc",empty[]="";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[128];size_t n,fail;const void*rows[2];int32_t count,i;unsigned removed,clears,lists,writes,disposed,prologue_writes;int newlists[2];bool game_init,game_setup,missing_derived;unsigned challenge_inits,challenge_resets,challenge_moves,challenge_disposes;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define STAGE assert(same(o,R(&stage_obj)))
static bool owns_list(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&owner_obj));}
static bool owns_stage(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&stage_obj))||same(o,R(&debug_obj));}
static bool items(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(o,R(&owner_obj)));FAIL('I');*out=R(&list_obj);return true;}
static bool count(void*v,MarvelOriginalRepresentativeRef l,int32_t*out){F*f=v;assert(same(l,R(&list_obj)));FAIL('c');*out=f->count;return true;}
static bool item(void*v,MarvelOriginalRepresentativeRef l,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(l,R(&list_obj))&&i>=0&&i<f->count);FAIL('a');*out=R(f->rows[i]);return true;}
static bool remove_at(void*v,MarvelOriginalRepresentativeRef l,int32_t i){F*f=v;assert(same(l,R(&list_obj))&&i==0&&f->rows[0]==&debug_obj);FAIL('r');f->rows[0]=f->rows[1];--f->count;++f->removed;return true;}
static bool open(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(l,R(&list_obj))&&f->removed==1);FAIL('O');*out=R(&enum_obj);return true;}
static bool move(void*v,MarvelOriginalRepresentativeRef e,bool*out){F*f=v;assert(same(e,R(&enum_obj)));FAIL('m');*out=f->i++<f->count;return true;}
static bool current(void*v,MarvelOriginalRepresentativeRef e,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(e,R(&enum_obj))&&f->i==1);FAIL('v');*out=R(f->rows[0]);return true;}
static bool dispose(void*v,MarvelOriginalRepresentativeRef e){F*f=v;assert(same(e,R(&enum_obj)));++f->disposed;return visit(f,'D');}
static bool old_debug(void*v,MarvelOriginalRepresentativeRef s,bool*out){(void)v;(void)s;(void)out;assert(0);return false;}
static bool old_row(void*v,MarvelOriginalRepresentativeRef s){(void)v;(void)s;assert(0);return false;}
static bool read_name(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;assert(owns_stage(v,o));FAIL('n');*out=R(o.object==&debug_obj?test_name:normal_name);return true;}
static bool metadata_literal(void*v,MarvelOriginalStageMetadataLiteral k,MarvelOriginalRepresentativeRef*out){F*f=v;assert(k==MARVEL_ORIGINAL_STAGE_METADATA_TEST_PREFIX);FAIL('L');*out=R(test_prefix);return true;}
static bool starts_with(void*v,MarvelOriginalRepresentativeRef s,MarvelOriginalRepresentativeRef p,bool*out){F*f=v;assert(p.object==test_prefix&&(s.object==test_name||s.object==normal_name));FAIL('s');*out=s.object==test_name;return true;}
static bool literal(void*v,MarvelOriginalStageLiteral k,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('L');*out=R(k==MARVEL_ORIGINAL_STAGE_LITERAL_STAGE?stage_literal:k==MARVEL_ORIGINAL_STAGE_LITERAL_PROLOGUE?prologue_literal:loc_prefix);return true;}
static MarvelOriginalStageCallResult get_name(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;if(!visit(f,'g'))return MARVEL_ORIGINAL_STAGE_CALL_INCOMPLETE;*out=R(normal_name);return MARVEL_ORIGINAL_STAGE_CALL_RETURNED;}
static bool loc(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;FAIL('l');*out=R(&loc_obj);return true;}
static bool concat(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef*out){F*f=v;assert(a.object==loc_prefix&&b.object==normal_name);FAIL('+');*out=R(loc_text);return true;}
static bool set_loc(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef s){F*f=v;assert(l.object==&loc_obj&&s.object==loc_text);return visit(f,'S');}
static bool get_next_list(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;FAIL('N');*out=R(&next_old);return true;}
static bool get_pre_list(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;assert(f->writes==1);FAIL('P');*out=R(&pre_old);return true;}
static bool clear(void*v,MarvelOriginalRepresentativeRef l){F*f=v;assert(l.object==(f->clears?&pre_old:&next_old));FAIL('C');++f->clears;return true;}
static bool get_next(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;FAIL('n');*out=R(empty);return true;}
static bool get_pre(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;FAIL('p');*out=R(empty);return true;}
static bool new_list(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;assert(f->lists<2);FAIL('A');*out=R(&f->newlists[f->lists++]);return true;}
static bool is_empty(void*v,MarvelOriginalRepresentativeRef s,bool*out){F*f=v;assert(s.object==empty);FAIL('e');*out=true;return true;}
static bool write_next(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef l){F*f=v;STAGE;assert(l.object==&f->newlists[0]);FAIL('W');++f->writes;return true;}
static bool write_pre(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef l){F*f=v;STAGE;assert(l.object==&f->newlists[1]);FAIL('V');++f->writes;return true;}
static bool eq(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){F*f=v;assert(a.object==normal_name&&b.object==prologue_literal);FAIL('q');*out=true;return true;}
static bool set_prologue(void*v,MarvelOriginalRepresentativeRef o,bool x){F*f=v;STAGE;assert(x&&f->writes==2&&f->disposed==1);FAIL('p');++f->prologue_writes;return true;}
static bool index_of(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,int32_t*out){F*f=v;assert(a.object==normal_name&&b.object==stage_literal);FAIL('i');*out=-1;return true;}
static const MarvelOriginalStageListSetupOps list_ops={.lookup={.owns_stage_list=owns_list,.get_items=items,.get_enumerator=open,.move_next=move,.get_current=current,.dispose=dispose},.get_count=count,.get_item=item,.get_is_debug_only=old_debug,.remove_at=remove_at,.stage_init=old_row,.stage_setup=old_row};
static const MarvelOriginalStageMetadataOps row_ops={.lifecycle={.owns_stage=owns_stage,.get_literal=literal,.get_name=get_name,.source_string_equal=eq,.set_is_prologue=set_prologue,.source_string_index_of=index_of,.get_stage_loc_id=loc,.source_string_concat=concat,.virtual_set_loc_id=set_loc,.get_next_list=get_next_list,.get_pre_list=get_pre_list,.clear_stage_ids=clear,.get_next_stages=get_next,.get_prerequisites=get_pre,.write_next_list=write_next,.write_pre_list=write_pre,.new_stage_id_list=new_list,.source_is_null_or_empty=is_empty},.read_name_field=read_name,.get_metadata_literal=metadata_literal,.source_starts_with=starts_with};
static bool resolve_init(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalStageRowTarget*out){F*f=v;STAGE;FAIL('Y');*out=f->game_init?MARVEL_ORIGINAL_STAGE_ROW_GAME:MARVEL_ORIGINAL_STAGE_ROW_BASE;return true;}
static bool resolve_setup(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalStageRowTarget*out){F*f=v;STAGE;FAIL('Z');*out=f->game_setup?MARVEL_ORIGINAL_STAGE_ROW_GAME:MARVEL_ORIGINAL_STAGE_ROW_BASE;return true;}
static bool owns_game(void*v,MarvelOriginalRepresentativeRef o){F*f=v;return same(o,R(&stage_obj))&&(f->game_init||f->game_setup);}
static bool challenges(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef*out){F*f=v;STAGE;FAIL('h');*out=R(&challenges_obj);return true;}
static bool challenge_count(void*v,MarvelOriginalRepresentativeRef l,int32_t*out){F*f=v;assert(l.object==&challenges_obj);FAIL('k');*out=1;return true;}
static bool challenge_item(void*v,MarvelOriginalRepresentativeRef l,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(l.object==&challenges_obj&&i==0);FAIL('t');*out=R(&challenge_obj);return true;}
static bool challenge_init(void*v,MarvelOriginalRepresentativeRef c,int32_t i){F*f=v;assert(c.object==&challenge_obj&&i==0&&f->writes==2);FAIL('J');++f->challenge_inits;return true;}
static bool open_challenges(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef*out){F*f=v;assert(l.object==&challenges_obj&&f->prologue_writes==1);FAIL('o');*out=R(&challenge_enum);return true;}
static bool move_challenge(void*v,MarvelOriginalRepresentativeRef e,bool*out){F*f=v;assert(e.object==&challenge_enum);FAIL('u');*out=f->challenge_moves++==0;return true;}
static bool current_challenge(void*v,MarvelOriginalRepresentativeRef e,MarvelOriginalRepresentativeRef*out){F*f=v;assert(e.object==&challenge_enum);FAIL('j');*out=R(&challenge_obj);return true;}
static bool reset_challenge(void*v,MarvelOriginalRepresentativeRef c){F*f=v;assert(c.object==&challenge_obj);FAIL('R');++f->challenge_resets;return true;}
static bool dispose_challenges(void*v,MarvelOriginalRepresentativeRef e){F*f=v;assert(e.object==&challenge_enum);++f->challenge_disposes;return visit(f,'d');}
static const MarvelOriginalGameStageDataLifecycleOps derived_template={.owns_game_stage_data=owns_game,.get_challenges=challenges,.get_count=challenge_count,.get_item=challenge_item,.challenge_init=challenge_init,.get_enumerator=open_challenges,.move_next=move_challenge,.get_current=current_challenge,.dispose=dispose_challenges,.challenge_reset=reset_challenge};
static MarvelOriginalRepresentativeResult run(F*f){MarvelOriginalStageListSetupOps a=list_ops;MarvelOriginalStageMetadataOps b=row_ops;a.lookup.ctx=b.lifecycle.ctx=f;MarvelOriginalGameStageDataLifecycleOps d=derived_template;d.base=&b.lifecycle;const MarvelOriginalStageListVirtualRowsOps rows={&b,f->missing_derived?NULL:&d,resolve_init,resolve_setup};return marvel_original_stage_list_setup_composed(R(&owner_obj),&a,&rows);}
int main(void){
    const F original={.rows={&debug_obj,&stage_obj},.count=2};
    const char*base="IcIanLsIanLsIrIOmvYlLg+SNCnAeWPCpAeVmDIcIaZLgLqpgiIc";
    const char*full="IcIanLsIanLsIrIOmvYlLg+SNCnAeWPCpAeVhkhtJhkmDIcIaZLgLqpgihoujRudIc";
    unsigned checks=0;F f=original;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,base)&&f.removed==1&&f.writes==2&&!f.challenge_inits&&!f.challenge_resets&&f.disposed==1);++checks;
    f=original;f.game_init=f.game_setup=true;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,full)&&f.removed==1&&f.writes==2&&f.challenge_inits==1&&f.challenge_resets==1&&f.disposed==1&&f.challenge_disposes==1);++checks;
    f=original;f.game_init=true;f.missing_derived=true;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.trace,"IcIanLsIanLsIrIOmvYD")&&!f.writes&&f.disposed==1&&!f.challenge_inits);++checks;
    f=original;f.game_setup=true;f.missing_derived=true;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.trace,"IcIanLsIanLsIrIOmvYlLg+SNCnAeWPCpAeVmDIcIaZ")&&f.writes==2&&!f.prologue_writes);++checks;
    for(size_t i=1;i<=strlen(full);++i){f=original;f.game_init=f.game_setup=true;f.fail=i;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);char p[128]={0};memcpy(p,full,i);unsigned d=0,cd=0;bool opened=false,co=false;for(size_t j=0;j<i;++j){if(p[j]=='O'&&j+1<i)opened=true;if(p[j]=='D'){opened=false;++d;}if(p[j]=='o'&&j+1<i)co=true;if(p[j]=='d'&&co){co=false;++cd;}}if(opened){strcat(p,"D");++d;}if(co){strcat(p,"d");++cd;}assert(!strcmp(f.trace,p)&&f.disposed==d&&f.challenge_disposes==cd);++checks;}
    F other={0};f=original;MarvelOriginalStageListSetupOps a=list_ops;MarvelOriginalStageMetadataOps b=row_ops;a.lookup.ctx=&f;b.lifecycle.ctx=&other;MarvelOriginalStageListVirtualRowsOps rows={&b,NULL,resolve_init,resolve_setup};assert(marvel_original_stage_list_setup_composed(R(&owner_obj),&a,&rows)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&f.n==0&&other.n==0);++checks;
    printf("PASS %u shared StageList virtual row composition checks\n",checks);return 0;
}

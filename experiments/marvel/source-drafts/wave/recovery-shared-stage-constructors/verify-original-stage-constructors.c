#include "marvel_original_stage_constructors.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int stage_obj=1,list_obj=2,editor_items=3;static const char empty_string[]="",arg_name[]="input name",items_literal[]="Items";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
static const MarvelOriginalStageRefField fields[]={MARVEL_ORIGINAL_STAGE_FIELD_NAME,MARVEL_ORIGINAL_STAGE_FIELD_LOC_ID,MARVEL_ORIGINAL_STAGE_FIELD_PRE_LIST,MARVEL_ORIGINAL_STAGE_FIELD_NEXT_LIST,MARVEL_ORIGINAL_STAGE_FIELD_SCENE_PATHS,MARVEL_ORIGINAL_STAGE_FIELD_RECOMMENDED,MARVEL_ORIGINAL_STAGE_FIELD_INTRO,MARVEL_ORIGINAL_STAGE_FIELD_ENDING,MARVEL_ORIGINAL_STAGE_FIELD_TITLE_VO,MARVEL_ORIGINAL_STAGE_FIELD_LOCATION,MARVEL_ORIGINAL_STAGE_FIELD_PREREQUISITES,MARVEL_ORIGINAL_STAGE_FIELD_NEXT,MARVEL_ORIGINAL_STAGE_FIELD_TAGS,MARVEL_ORIGINAL_STAGE_FIELD_NAME};
typedef struct F{char trace[64];size_t n,fail;unsigned refs,locs,lists,base,stage_set;int loc[2],list[2],sound,strings;MarvelOriginalRepresentativeRef argument,written_items;bool deny_target;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
static bool owns_stage(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&stage_obj));}
static bool empty(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('e');*out=R(empty_string);return true;}
static bool loc(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;assert(f->locs<2);FAIL('L');*out=R(&f->loc[f->locs++]);return true;}
static bool list(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;assert(f->lists<2);FAIL('P');*out=R(&f->list[f->lists++]);return true;}
static bool strings(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('S');*out=R(&f->strings);return true;}
static bool sound(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('A');*out=R(&f->sound);return true;}
static bool write_ref(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalStageRefField field,MarvelOriginalRepresentativeRef value){F*f=v;assert(same(o,R(&stage_obj))&&f->refs<14&&field==fields[f->refs]);const void*expected=NULL;switch(f->refs){case 1:expected=&f->loc[0];break;case 2:expected=&f->list[0];break;case 3:expected=&f->list[1];break;case 4:expected=&f->strings;break;case 8:expected=&f->sound;break;case 9:expected=&f->loc[1];break;case 13:assert(f->base==1);expected=f->argument.object;break;default:expected=empty_string;break;}assert(same(value,R(expected)));FAIL('w');++f->refs;return true;}
static bool delay(void*v,MarvelOriginalRepresentativeRef o,float x){F*f=v;assert(same(o,R(&stage_obj))&&f->refs==8&&x==2.0f);return visit(f,'d');}
static bool score(void*v,MarvelOriginalRepresentativeRef o,int32_t x){F*f=v;assert(same(o,R(&stage_obj))&&f->refs==10&&x==20);return visit(f,'q');}
static bool object_ctor(void*v,MarvelOriginalRepresentativeRef o){F*f=v;assert(same(o,R(&stage_obj))&&f->refs==13);FAIL('B');++f->base;return true;}
static const MarvelOriginalStageDataCtorOps data_ops={.lifecycle={.owns_stage=owns_stage,.new_stage_id_list=list},.get_empty_string_literal=empty,.new_loc_id=loc,.new_sound_id=sound,.new_string_list=strings,.write_ref_field=write_ref,.write_post_boss_delay=delay,.write_score_reward=score,.base_object_ctor=object_ctor};
static bool owns_list(void*v,MarvelOriginalRepresentativeRef o){(void)v;return same(o,R(&list_obj));}
static bool owns_target(void*v,MarvelOriginalRepresentativeRef o){F*f=v;return !f->deny_target&&same(o,R(&list_obj));}
static bool list_ctor(void*v,MarvelOriginalRepresentativeRef o){F*f=v;assert(same(o,R(&list_obj)));return visit(f,'O');}
static bool new_items(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('N');*out=R(&editor_items);return true;}
static bool old_set(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef l){F*f=v;assert(same(o,R(&list_obj))&&same(l,R(&editor_items)));return visit(f,'V');}
static bool write_items(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef l){F*f=v;assert(same(o,R(&list_obj)));FAIL('W');f->written_items=l;++f->stage_set;return true;}
static bool get_literal(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('I');*out=R(items_literal);return true;}
static bool notify(void*v,MarvelOriginalRepresentativeRef o,MarvelOriginalRepresentativeRef p){F*f=v;assert(same(o,R(&list_obj))&&p.object==items_literal&&f->stage_set==1);return visit(f,'n');}
static const MarvelOriginalStageListCtorOps list_ops={.editor={.owns_editor_list=owns_list,.base_object_ctor=list_ctor,.new_items_list=new_items,.virtual_set_items=old_set},.lookup={.owns_stage_list=owns_list},.owns_actual_stage_set_items=owns_target,.write_items=write_items,.get_items_literal=get_literal,.virtual_notify_property_changed=notify};
static unsigned checks;
static void data_expect(F f,bool named,const char*t,MarvelOriginalRepresentativeResult status,unsigned refs){MarvelOriginalStageDataCtorOps o=data_ops;o.lifecycle.ctx=&f;MarvelOriginalRepresentativeResult got=named?marvel_original_stage_data_ctor_name(R(&stage_obj),&o,f.argument):marvel_original_stage_data_ctor(R(&stage_obj),&o);assert(got==status&&!strcmp(f.trace,t)&&f.refs==refs);++checks;}
static void list_expect(F f,const char*t,MarvelOriginalRepresentativeResult status,unsigned writes){MarvelOriginalStageListCtorOps o=list_ops;o.editor.ctx=o.lookup.ctx=&f;assert(marvel_original_stage_list_ctor(R(&list_obj),&o)==status&&!strcmp(f.trace,t)&&f.stage_set==writes);++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,unavailable=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    const char*full="ewLwPwPwSwewewewdAwLwqewewewB";data_expect((F){0},false,full,yes,13);
    char named[64];strcpy(named,full);strcat(named,"w");data_expect((F){.argument=R(arg_name)},true,named,yes,14);data_expect((F){0},true,named,yes,14);
    for(size_t i=1;i<=strlen(named);++i){char p[64]={0};memcpy(p,named,i);unsigned refs=0;for(size_t j=0;j+1<i;++j)refs+=p[j]=='w';data_expect((F){.fail=i,.argument=R(arg_name)},true,p,no,refs);}
    list_expect((F){0},"ONWIn",yes,1);list_expect((F){.deny_target=true},"",unavailable,0);
    for(size_t i=1;i<=5;++i){char p[16]={0};memcpy(p,"ONWIn",i);list_expect((F){.fail=i},p,no,i>3);}
    F f={0};MarvelOriginalStageListCtorOps o=list_ops;o.editor.ctx=o.lookup.ctx=&f;assert(marvel_original_editor_list_ctor(R(&list_obj),&o.editor)==yes&&!strcmp(f.trace,"ONV")&&!f.stage_set);++checks;
    f=(F){0};assert(marvel_original_stage_list_set_items(R(&list_obj),&o,R(NULL))==yes&&!strcmp(f.trace,"WIn")&&f.stage_set==1&&!f.written_items.object);++checks;
    printf("PASS %u shared stage constructor checks\n",checks);return 0;
}

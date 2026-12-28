#include "marvel_source_input_id_provider_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarId{int n;};
struct MarvelSourceInputActionSetHandleValue{int n;};
struct MarvelSourceScalarRepeatMap{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetEnumerator{int n;};
static const MarvelSourceScalarId id={1};
static const MarvelSourceInputActionSetHandleValue handle={1};
static MarvelSourceScalarRepeatMap map={1};
static const MarvelSourceInputSetName names[]={{0},{1}};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceInputActionSetList list={1};
static MarvelSourceInputSetEnumerator en={1};
typedef struct F{
    unsigned calls,fail,action_writes,set_writes;
    bool null_handle,missing_tail,handle_written,map_written,tail_called;
    const MarvelSourceInputSetName *name;
    char trace[128]; unsigned set_reads,values_adds,values_ctor,enum_moves,disposed; bool typed,null_set,wrong_cast,null_action,null_direction,create_mode; const MarvelSourceInputActionSet *copied;
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool convert(void*ctx,uint64_t n,const MarvelSourceInputActionSetHandleValue**h){F*f=ctx;assert(n==0);if(!v(f,'H'))return false;*h=f->null_handle?0:&handle;return true;}
static bool write_handle(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputActionSetHandleValue*h){F*f=ctx;assert(i==&id&&h==&handle);if(!v(f,'P'))return false;f->handle_written=true;return true;}
static bool construct_map(void*ctx,MarvelSourceScalarRepeatMap**m){F*f=ctx;assert(f->handle_written);if(!v(f,'n'))return false;*m=&map;return true;}
static bool write_map(void*ctx,const MarvelSourceScalarId*i,MarvelSourceScalarRepeatMap*m){F*f=ctx;assert(i==&id&&m==&map&&f->handle_written);if(!v(f,'m'))return false;f->map_written=true;return true;}
static bool object(void*ctx,const MarvelSourceScalarId*i){F*f=ctx;assert(i==&id&&f->map_written);return v(f,'o');}
static bool default_body(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputDefaultStringBody*b){F*f=ctx;assert(i==&id);if(!v(f,'d'))return false;*b=MARVEL_SOURCE_INPUT_DEFAULT_COLLECTION_STRING;return true;}
static bool empty(void*ctx,const MarvelSourceInputSetName**n){F*f=ctx;if(!v(f,'Z'))return false;*n=&names[0];return true;}
static bool set_body(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputSetIdBody*b){F*f=ctx;assert(i==&id&&f->map_written);if(!v(f,'V'))return false;*b=MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE;return true;}
static bool write_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName*n){F*f=ctx;assert(i==&id);if(!v(f,'W'))return false;f->name=n;return true;}
static bool read_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**n){F*f=ctx;assert(i==&id);if(!v(f,'G'))return false;*n=f->name;return true;}
static bool raise(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*b){F*f=ctx;assert(i==&id);if(!v(f,"IEP"[p]))return false;*b=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;return true;}
static bool singleton(void*ctx,const MarvelSourceInputActionManager**m){F*f=ctx;if(!v(f,'M'))return false;*m=&manager;return true;}
static bool cast(void*ctx,const MarvelSourceScalarId*i){F*f=ctx;assert(i==&id);return v(f,'K');}
static bool read_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**l){F*f=ctx;assert(m==&manager);if(!v(f,'L'))return false;*l=&list;return true;}
static bool begin(void*ctx,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**e){F*f=ctx;assert(l==&list);if(!v(f,'B'))return false;*e=&en;return true;}
static bool next(void*ctx,MarvelSourceInputSetEnumerator*e,bool*b){F*f=ctx;assert(e==&en);if(!v(f,'N'))return false;*b=false;return true;}
static bool dispose(void*ctx,MarvelSourceInputSetEnumerator*e){F*f=ctx;assert(e==&en);return v(f,'X');}
static bool write_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction*a){F*f=ctx;assert(i==&id&&!a);if(!v(f,'A'))return false;++f->action_writes;return true;}
static bool read_action(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**a){F*f=ctx;assert(i==&id);if(!v(f,'J'))return false;*a=0;return true;}
static bool write_set(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*s){F*f=ctx;assert(i==&id);if(!v(f,'S'))return false;++f->set_writes;f->copied=s;return true;}
/* Qualified abstract source tail completion only; no actual platform. */
static bool tail(void*ctx,const MarvelSourceScalarId*i){F*f=ctx;assert(i==&id&&f->map_written&&f->action_writes==f->set_writes&&f->set_writes>0);if(!v(f,'T'))return false;f->tail_called=true;return true;}

struct MarvelSourceInputIdValueList{int n;};
struct MarvelSourceInputIdProvider{int n;};
struct MarvelSourceGenericCollectionId{int n;};
struct MarvelSourceInputIdRuntimeType{int n;};
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputActionCollection{int n;};
struct MarvelSourceInputActionEnumerator{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceDirectionId{int n;};
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceLogicalSteamInputHandle{int n;};
struct MarvelSourceInputActionNameModifierMap{int n;};
static MarvelSourceInputIdValueList values={1};
static const MarvelSourceInputIdProvider provider={1};
static const MarvelSourceGenericCollectionId generic={1};
static const MarvelSourceInputIdRuntimeType type={1},query={2};
static const MarvelSourceScalarId old={2};
static const MarvelSourceInputActionSet sets[]={{1},{2}};
static const MarvelSourceInputActionCollection collection={1};
static MarvelSourceInputActionEnumerator actions_en={1};
static const MarvelSourceScalarAction actions[]={{1},{2}};
static const MarvelSourceDirectionId did={1};
static const MarvelSourceDirectionAction da={1};
static const MarvelSourceLogicalSteamInputHandle logical={1};
static const MarvelSourceInputActionNameModifierMap modifiers={1};
static bool get_set(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet**out){F*f=x;assert(i==&old);if(!v(f,'s'))return false;*out=f->null_set?0:&sets[f->set_reads?1:0];++f->set_reads;return true;}
static bool new_values(void*x,MarvelSourceInputIdValueList**out){F*f=x;if(!v(f,'n'))return false;++f->values_ctor;*out=&values;return true;}
static bool get_actions(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**out){F*f=x;assert(s==&sets[1]);if(!v(f,'c'))return false;*out=&collection;return true;}
static bool begin_actions(void*x,const MarvelSourceInputActionCollection*c,MarvelSourceInputActionEnumerator**out){F*f=x;assert(c==&collection);if(!v(f,'b'))return false;*out=&actions_en;return true;}
static bool move_action(void*x,MarvelSourceInputActionEnumerator*e,bool*out){F*f=x;assert(e==&actions_en);if(!v(f,'m'))return false;*out=f->enum_moves++<2;return true;}
static bool current_action(void*x,MarvelSourceInputActionEnumerator*e,const MarvelSourceScalarAction**out){F*f=x;assert(e==&actions_en&&f->enum_moves<=2);if(!v(f,'a'))return false;*out=&actions[f->enum_moves-1];return true;}
static bool action_name(void*x,const MarvelSourceScalarAction*a,const MarvelSourceInputSetName**out){F*f=x;assert(a==&actions[f->enum_moves-1]);if(!v(f,'N'))return false;*out=f->enum_moves==1?&names[1]:0;return true;}
static bool dispose_actions(void*x,MarvelSourceInputActionEnumerator*e){F*f=x;assert(e==&actions_en);++f->disposed;return v(f,'x');}
static bool add(void*x,MarvelSourceInputIdValueList*l,const MarvelSourceInputSetName*n){F*f=x;assert(l==&values&&n==(f->values_adds?0:&names[1]));if(!v(f,'+'))return false;++f->values_adds;return true;}
static bool reserve(void*x,const MarvelSourceScalarId**out){F*f=x;if(!v(f,'r'))return false;*out=&id;return true;}
static bool isinst(void*x,const MarvelSourceGenericCollectionId*i,bool*out){F*f=x;assert(i==&generic||!i);if(!v(f,'i'))return false;*out=i&&f->typed;return true;}
static bool cast_old(void*x,const MarvelSourceGenericCollectionId*i,const MarvelSourceScalarId**out){F*f=x;assert(i==&generic);if(!v(f,'k')||f->wrong_cast)return false;*out=&old;return true;}
static bool get_type(void*x,const MarvelSourceInputIdRuntimeType**out){F*f=x;if(!v(f,'t'))return false;*out=&type;return true;}
static bool assignable(void*x,const MarvelSourceInputIdRuntimeType*a,const MarvelSourceInputIdRuntimeType*b,bool*out){F*f=x;assert(a==&type&&(b==&query||!b));if(!v(f,'q'))return false;*out=b!=0;return true;}
static bool object_provider(void*x,const MarvelSourceInputIdProvider*p){F*f=x;assert(p==&provider);return v(f,'o');}
static bool read_scalar_action(void*x,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**out){F*f=x;if(f->create_mode)return read_action(x,i,out);assert(i==&old);if(!v(f,'a'))return false;*out=f->null_action?0:&actions[0];return true;}
static bool read_dir_action(void*x,const MarvelSourceDirectionId*i,const MarvelSourceDirectionAction**out){F*f=x;assert(i==&did);if(!v(f,'d'))return false;*out=f->null_direction?0:&da;return true;}
static bool read_logical(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;assert(i==&id);if(!v(f,'u'))return false;*out=0;return true;}
static bool isempty(void*x,const MarvelSourceScalarId*i,bool*out){F*f=x;assert(i==&id);if(!v(f,'e'))return false;*out=false;return true;}
static bool lower(void*x,const MarvelSourceInputSetName*p,const MarvelSourceInputSetName**out){F*f=x;assert(p==&names[1]);if(!v(f,'l'))return false;*out=p;return true;}
static bool read_mods(void*x,const MarvelSourceInputActionNameModifierMap**out){F*f=x;if(!v(f,'m'))return false;*out=&modifiers;return true;}
static bool has_mod(void*x,const MarvelSourceInputActionNameModifierMap*m,const MarvelSourceInputSetName*n,bool*out){F*f=x;assert(m==&modifiers&&n==&names[1]);if(!v(f,'c'))return false;*out=false;return true;}
static bool reserve_child(void*x,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;if(!v(f,'R'))return false;*out=&logical;return true;}
static bool child_obj(void*x,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;assert(h==&logical);return v(f,'o');}
static bool child_name(void*x,const MarvelSourceLogicalSteamInputHandle*h,const MarvelSourceInputSetName*n){F*f=x;assert(h==&logical&&n==&names[1]);return v(f,'p');}
static bool child_source(void*x,const MarvelSourceLogicalSteamInputHandle*h,int32_t n){F*f=x;assert(h==&logical&&n==3);return v(f,'z');}
static bool child_write(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;assert(i==&id&&h==&logical);return v(f,'Y');}
static unsigned checks;
static void run(F f,int route,bool expected,const char*trace,unsigned adds,unsigned reads,unsigned writes,const MarvelSourceInputActionSet *copied,bool expected_valid){
    f.create_mode=route==0;
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=read_scalar_action;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin;owner.move_next_set=next;owner.dispose_sets=dispose;owner.get_actions=get_actions;owner.begin_actions=begin_actions;owner.move_next_action=move_action;owner.current_action=current_action;owner.dispose_actions=dispose_actions;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.read_id_name=read_name;lookup.get_scalar_name=action_name;
    MarvelSourceInputIdBindingOps binding={&lookup,write_name,raise,empty,set_body,singleton,cast,write_action,write_set};
    MarvelSourceScalarIdCtorOps base={&binding,construct_map,write_map,object,default_body};
    MarvelSourceInputActionIdCtorOps ctor={&base,convert,write_handle,tail};
    MarvelSourceLogicalSteamInputHandleOps h={&owner,child_obj,lower,0,child_name,0,child_source};
    MarvelSourceScalarLogicalHandleUpdateOps u={&binding,&h,read_logical,isempty,0,0,read_mods,has_mod,0,0,0,reserve_child,child_write};
    MarvelSourceInputDirectionOps d={0};d.ctx=&f;d.read_direction_action=read_dir_action;
    MarvelSourceInputIdProviderMetadataOps o={&binding,&d,&ctor,&u,get_set,new_values,add,reserve,isinst,cast_old,get_type,assignable,object_provider};
    const MarvelSourceScalarId *id_out=&old;
    MarvelSourceInputIdValueList *list_out=0;
    bool valid=false;
    bool ok=route==0?marvel_source_input_id_provider_create(&o,&provider,&generic,&names[1],&id_out):
         route==1?marvel_source_scalar_id_get_values(&o,&old,&list_out):
         route==2?marvel_source_input_id_provider_get_values(&o,&provider,&generic,&list_out):
         route==3?marvel_source_input_id_provider_get_values(&o,&provider,0,&list_out):
         route==4?marvel_source_scalar_id_get_valid(&o,&old,&valid):
         route==5?marvel_source_direction_id_get_valid(&o,&did,&valid):
         route==6?marvel_source_input_id_provider_is_type_supported(&o,&provider,&query,&valid):
                  marvel_source_input_id_provider_ctor(&o,&provider);
    assert(ok==expected&&!strcmp(f.trace,trace)&&f.values_adds==adds&&f.set_reads==reads&&f.set_writes==writes&&f.copied==copied&&!f.tail_called);
    if(route==0)assert(id_out==(expected?&id:&old));
    if(route>=1&&route<=3)assert(list_out==(expected?&values:0));
    if(route>=4&&route<=6)assert(valid==expected_valid);
    ++checks;
}
int main(void){
    F f={0};
    run(f,1,true,"nsscbmaN+maN+mx",2,2,0,0,false);
    run(f,2,true,"knsscbmaN+maN+mx",2,2,0,0,false);
    f.null_set=true;run(f,1,true,"ns",0,1,0,0,false);f.null_set=false;
    run(f,3,true,"n",0,0,0,0,false);
    f.fail=9;run(f,1,false,"nsscbmaN+x",0,2,0,0,false);f.fail=0;
    f.wrong_cast=true;run(f,2,false,"k",0,0,0,0,false);f.wrong_cast=false;
    run(f,4,true,"a",0,0,0,0,true);f.null_action=true;run(f,4,true,"a",0,0,0,0,false);
    run(f,5,true,"d",0,0,0,0,true);f.null_direction=true;run(f,5,true,"d",0,0,0,0,false);
    run(f,6,true,"tq",0,0,0,0,true);run(f,7,true,"o",0,0,0,0,false);
    const char *prefix="rHPnmoVWIGEMKGLBNXAMJLBNXSPIGueGlJmcRolpzYi";
    run(f,0,true,prefix,0,0,1,0,false);
    char typed[128];strcpy(typed,prefix);strcat(typed,"ksSP");
    f.typed=true;run(f,0,true,typed,0,1,2,&sets[0],false);
    f.null_set=true;run(f,0,true,typed,0,1,2,0,false);
    f.null_set=false;f.wrong_cast=true;char badcast[128];strcpy(badcast,prefix);strcat(badcast,"k");run(f,0,false,badcast,0,0,1,0,false);
    printf("PASS %u original typed ID provider metadata checks\n",checks);
}

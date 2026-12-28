#include "marvel_source_menu_controller_id_metadata.h"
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
    const MarvelSourceInputSetName *name; unsigned field; bool null_field; const MarvelSourceScalarId *stored; const MarvelSourceDirectionId *stored_dir;
    char trace[80];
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
static bool write_set(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*s){F*f=ctx;assert(i==&id&&!s);if(!v(f,'S'))return false;++f->set_writes;return true;}
/* Qualified abstract source tail completion only; no actual platform. */
static bool tail(void*ctx,const MarvelSourceScalarId*i){F*f=ctx;assert(i==&id&&f->map_written&&f->action_writes==f->set_writes&&f->set_writes>0);if(!v(f,'T'))return false;f->tail_called=true;return true;}

struct MarvelSourceScalarController{int n;};
struct MarvelSourceDirectionId{int n;};
static const MarvelSourceScalarController ctrl={1};
static const MarvelSourceScalarId field_id={2};
static const MarvelSourceDirectionId dir={1};
static bool reserve(void*x,const MarvelSourceScalarId**p){F*f=x;if(!v(f,'R'))return false;*p=&id;return true;}
static bool read_field(void*x,const MarvelSourceScalarController*c,MarvelSourceMenuScalarIdField field,const MarvelSourceScalarId**p){F*f=x;assert(c==&ctrl);if(!v(f,'F'))return false;f->field=(unsigned)field;*p=f->null_field?0:&field_id;return true;}
static bool write_field(void*x,const MarvelSourceScalarController*c,MarvelSourceMenuScalarIdField field,const MarvelSourceScalarId*p){F*f=x;assert(c==&ctrl);if(!v(f,'f'))return false;f->field=(unsigned)field;f->stored=p;return true;}
static bool read_dir(void*x,const MarvelSourceScalarController*c,MarvelSourceMenuDirectionIdField field,const MarvelSourceDirectionId**p){F*f=x;assert(c==&ctrl);if(!v(f,'Q'))return false;f->field=(unsigned)field;*p=f->null_field?0:&dir;return true;}
static bool write_dir(void*x,const MarvelSourceScalarController*c,MarvelSourceMenuDirectionIdField field,const MarvelSourceDirectionId*p){F*f=x;assert(c==&ctrl);if(!v(f,'q'))return false;f->field=(unsigned)field;f->stored_dir=p;return true;}
static unsigned checks;
static void run(F f,int route,int32_t arg,const char*trace,bool ok,unsigned actual_field,const MarvelSourceScalarId *ret,bool hw,bool mw,unsigned binds){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=read_action;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.read_action_sets=read_sets;owner.begin_sets=begin;owner.move_next_set=next;owner.dispose_sets=dispose;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.read_id_name=read_name;
    MarvelSourceInputIdBindingOps binding={&lookup,write_name,raise,empty,set_body,singleton,cast,write_action,write_set};
    MarvelSourceScalarIdCtorOps base={&binding,construct_map,write_map,object,default_body};
    MarvelSourceInputActionIdCtorOps ops={&base,convert,write_handle,tail};
    MarvelSourceControllerBaseMetadataOps b={0};b.owner=&owner;
    MarvelSourceMenuControllerIdMetadataOps m={&b,&ops,read_field,write_field,read_dir,write_dir,reserve};
    const MarvelSourceScalarId *got_id=&field_id;
    const MarvelSourceDirectionId *got_dir=&dir;
    bool got=route==0?marvel_source_menu_controller_get_action_id_from_menu_action(&m,&ctrl,arg,&got_id):
         route==1?marvel_source_menu_controller_get_scalar_id(&m,&ctrl,(MarvelSourceMenuScalarIdField)arg,&got_id):
         route==2?marvel_source_menu_controller_set_scalar_id(&m,&ctrl,(MarvelSourceMenuScalarIdField)arg,f.null_field?0:&id):
         route==3?marvel_source_menu_controller_get_direction_id(&m,&ctrl,(MarvelSourceMenuDirectionIdField)arg,&got_dir):
                  marvel_source_menu_controller_set_direction_id(&m,&ctrl,(MarvelSourceMenuDirectionIdField)arg,f.null_field?0:&dir);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.field==actual_field&&got_id==ret&&f.handle_written==hw&&f.map_written==mw&&f.action_writes==binds&&f.set_writes==binds&&!f.tail_called);
    assert(got_dir==(route==3&&ok&&f.null_field?0:&dir));
    if(route==2&&ok)assert(f.stored==(f.null_field?0:&id));
    if(route==4&&ok)assert(f.stored_dir==(f.null_field?0:&dir));
    ++checks;
}
int main(void){
    const char*noarg="RHPnmodZVWIGEMKGLBNXAMJLBNXSPIG";
    F f={0};
    unsigned fields[]={MARVEL_SOURCE_MENU_ACCEPT,MARVEL_SOURCE_MENU_CANCEL,MARVEL_SOURCE_MENU_PAUSE,MARVEL_SOURCE_MENU_START,MARVEL_SOURCE_MENU_BACK,MARVEL_SOURCE_MENU_X,MARVEL_SOURCE_MENU_Y,0,MARVEL_SOURCE_MENU_LB,MARVEL_SOURCE_MENU_RB};
    for(int32_t i=0;i<10;++i){if(i==7)run(f,0,i,noarg,true,0,&id,true,true,1);else run(f,0,i,"F",true,fields[i],&field_id,false,false,0);}
    run(f,0,-1,noarg,true,0,&id,true,true,1);run(f,0,99,noarg,true,0,&id,true,true,1);
    f.null_field=true;run(f,0,2,"F",true,MARVEL_SOURCE_MENU_PAUSE,0,false,false,0);
    run(f,2,MARVEL_SOURCE_MENU_LEFT,"f",true,MARVEL_SOURCE_MENU_LEFT,&field_id,false,false,0);
    run(f,3,MARVEL_SOURCE_MENU_MOVE_SECONDARY,"Q",true,MARVEL_SOURCE_MENU_MOVE_SECONDARY,&field_id,false,false,0);
    run(f,4,MARVEL_SOURCE_MENU_MOVE,"q",true,MARVEL_SOURCE_MENU_MOVE,&field_id,false,false,0);
    f.null_field=false;run(f,1,MARVEL_SOURCE_MENU_UP,"F",true,MARVEL_SOURCE_MENU_UP,&field_id,false,false,0);
    run(f,2,MARVEL_SOURCE_MENU_RIGHT,"f",true,MARVEL_SOURCE_MENU_RIGHT,&field_id,false,false,0);
    run(f,3,MARVEL_SOURCE_MENU_MOVE,"Q",true,MARVEL_SOURCE_MENU_MOVE,&field_id,false,false,0);
    f.fail=3;run(f,0,7,"RHP",false,0,&field_id,false,false,0);f.fail=1;run(f,0,7,"R",false,0,&field_id,false,false,0);
    printf("PASS %u original MenuController retained ID checks\n",checks);
}

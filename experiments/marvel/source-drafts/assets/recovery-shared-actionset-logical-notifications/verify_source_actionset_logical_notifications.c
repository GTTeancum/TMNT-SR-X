#include "marvel_source_actionset_logical_notifications.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputActionCollection{int n;};
struct MarvelSourceInputActionEnumerator{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceDirectionScalarId{int n;};
struct MarvelSourceScalarId{int n;};
struct MarvelSourceInputPlayerManager{int n;};
struct MarvelSourceInputPlayerList{int n;};
struct MarvelSourceInputPlayerInfo{int n;};
struct MarvelSourceScalarController{int n;};
struct MarvelSourceInputManager{int n;};
struct MarvelSourceActionCustomInputArray{int n;};
struct MarvelSourceDirectionInputs{int n;};
static const MarvelSourceInputActionSet set={1};
static const MarvelSourceInputActionCollection actions={1};
static MarvelSourceInputActionEnumerator en={1};
static const MarvelSourceScalarAction scalar[]={{0},{1},{2},{3}};
static const MarvelSourceDirectionAction direction={1};
static const MarvelSourceDirectionScalarId axis_ids[]={{0},{1},{2},{3}};
static const MarvelSourceScalarId scalar_ids[]={{0},{1},{2},{3}};
static const MarvelSourceDirectionAxis order[]={MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT};
static const MarvelSourceInputPlayerManager pm={1};
static const MarvelSourceInputPlayerList pl={1};
static const MarvelSourceInputPlayerInfo pi={1};
static const MarvelSourceScalarController ctl={1};
static const MarvelSourceInputManager im={1};
static const MarvelSourceActionCustomInputArray arr={1};
static const MarvelSourceDirectionInputs list={1};
typedef struct F{
    unsigned calls,fail,rows,pos,axes,body_calls,clears,resets;
    unsigned null_axis_at,null_child_at,bad_body_at;
    bool no_host,null_row;
    char trace[96];
} F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool get_actions(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**a){F*f=ctx;assert(s==&set);if(!v(f,'A'))return false;*a=&actions;return true;}
static bool begin(void*ctx,const MarvelSourceInputActionCollection*a,MarvelSourceInputActionEnumerator**e){F*f=ctx;assert(a==&actions);if(!v(f,'B'))return false;*e=&en;return true;}
static bool next(void*ctx,MarvelSourceInputActionEnumerator*e,bool*b){F*f=ctx;assert(e==&en);if(!v(f,'N'))return false;*b=f->pos<f->rows;return true;}
static bool current(void*ctx,MarvelSourceInputActionEnumerator*e,const MarvelSourceScalarAction**a){F*f=ctx;assert(e==&en&&f->pos<f->rows);if(!v(f,'C'))return false;*a=f->null_row?0:&scalar[f->pos];++f->pos;return true;}
static bool dispose(void*ctx,MarvelSourceInputActionEnumerator*e){F*f=ctx;assert(e==&en);return v(f,'X');}
static bool resolve(void*ctx,const MarvelSourceScalarAction*a,MarvelSourceScalarButtonTypeChangedBody*b){F*f=ctx;assert(a==&scalar[f->axes?f->axes-1:f->pos-1]);if(!v(f,'V'))return false;++f->body_calls;*b=f->body_calls==f->bad_body_at?0:MARVEL_SOURCE_SCALAR_BUTTON_TYPE_CHANGED_INPUT_ACTION;return true;}
static bool get_axis(void*ctx,const MarvelSourceDirectionAction*a,MarvelSourceDirectionAxis x,const MarvelSourceDirectionScalarId**i){F*f=ctx;assert(a==&direction&&x==order[f->axes]);if(!v(f,'D'))return false;++f->axes;*i=f->axes==f->null_axis_at?0:&axis_ids[f->axes-1];return true;}
static bool qualify(void*ctx,const MarvelSourceDirectionScalarId*a,const MarvelSourceScalarId**i){F*f=ctx;assert(a==&axis_ids[f->axes-1]);if(!v(f,'Q'))return false;*i=&scalar_ids[a->n];return true;}
static bool read_id(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**a){F*f=ctx;assert(i==&scalar_ids[f->axes-1]);if(!v(f,'R'))return false;*a=f->axes==f->null_child_at?0:&scalar[i->n];return true;}
static bool player_manager(void*ctx,const MarvelSourceInputPlayerManager**m){F*f=ctx;if(!v(f,'P'))return false;*m=&pm;return true;}
static bool players(void*ctx,const MarvelSourceInputPlayerManager*m,const MarvelSourceInputPlayerList**p){F*f=ctx;assert(m==&pm);if(!v(f,'L'))return false;*p=&pl;return true;}
static bool count(void*ctx,const MarvelSourceInputPlayerList*p,int32_t*n){F*f=ctx;assert(p==&pl);if(!v(f,'K'))return false;*n=f->no_host?0:1;return true;}
static bool item(void*ctx,const MarvelSourceInputPlayerList*p,int32_t i,const MarvelSourceInputPlayerInfo**q){F*f=ctx;assert(p==&pl&&i==0);if(!v(f,'I'))return false;*q=&pi;return true;}
static bool local(void*ctx,const MarvelSourceInputPlayerInfo*p,bool*b){F*f=ctx;assert(p==&pi);if(!v(f,'J'))return false;*b=true;return true;}
static bool controller(void*ctx,const MarvelSourceInputPlayerInfo*p,const MarvelSourceScalarController**c){F*f=ctx;assert(p==&pi);if(!v(f,'H'))return false;*c=&ctl;return true;}
static bool type(void*ctx,const MarvelSourceScalarController*c,int32_t*t){F*f=ctx;assert(c==&ctl);if(!v(f,'T'))return false;*t=0;return true;}
static bool input_manager(void*ctx,const MarvelSourceInputManager**m){F*f=ctx;if(!v(f,'M'))return false;*m=&im;return true;}
static bool button_type(void*ctx,const MarvelSourceInputManager*m,int32_t t,int32_t*b){F*f=ctx;assert(m==&im&&t==0);if(!v(f,'Y'))return false;*b=7;return true;}
static bool array(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray**p){F*f=ctx;assert(a==&scalar[f->pos-1]);if(!v(f,'U'))return false;*p=&arr;return true;}
static bool at(void*ctx,const MarvelSourceActionCustomInputArray*a,int32_t b,const MarvelSourceDirectionInputs**p){F*f=ctx;assert(a==&arr&&b==7);if(!v(f,'F'))return false;*p=&list;return true;}
static bool clear(void*ctx,const MarvelSourceDirectionInputs*p){F*f=ctx;assert(p==&list);if(!v(f,'Z'))return false;++f->clears;return true;}
static bool reset(void*ctx,const MarvelSourceScalarAction*a,bool b){F*f=ctx;assert(a==&scalar[f->pos-1]&&b);if(!v(f,'S'))return false;++f->resets;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,unsigned bodies,unsigned clears,unsigned resets){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.get_controller_type=type;s.read_id_action=read_id;
    MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;life.set_was_just_reset=reset;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;owner.get_actions=get_actions;owner.begin_actions=begin;owner.move_next_action=next;owner.current_action=current;owner.dispose_actions=dispose;owner.get_manager_singleton=input_manager;
    MarvelSourceActionInputBindingsOps bindings={0};bindings.owner=&owner;bindings.get_button_type=button_type;bindings.read_custom_array=array;bindings.get_custom_at=at;bindings.list_clear=clear;
    MarvelSourceActionDefaultControllerOps defaults={&bindings,player_manager,players,count,item,local,controller};
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;
    MarvelSourceInputIdBindingOps id={0};id.lookup=&lookup;MarvelSourceInputDirectionOps d={0};d.ctx=&f;d.get_axis_id=get_axis;
    MarvelSourceDirectionActionSetBindingOps db={&d,&id,0,0,qualify};
    MarvelSourceActionSetLogicalOps ops={&owner,&defaults,&db,resolve};
    bool got=route==0?marvel_source_input_action_set_clear_all_customizations(&ops,&set):
        route==1?marvel_source_input_action_set_on_button_type_changed(&ops,&set):
        marvel_source_direction_action_on_button_type_changed(&ops,&direction);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.body_calls==bodies&&f.clears==clears&&f.resets==resets);++checks;
}
int main(void){
    F f={0};f.rows=2;f.no_host=true;run(f,0,"ABNCPLKNCPLKNX",true,0,0,0);
    f.no_host=false;run(f,0,"ABNCPLKLIJLIHTMYUFZSNCPLKLIJLIHTMYUFZSNX",true,0,2,2);
    run(f,1,"ABNCVNCVNX",true,2,0,0);f.bad_body_at=2;run(f,1,"ABNCVNCVX",false,2,0,0);f.bad_body_at=0;
    f.null_row=true;run(f,1,"ABNCX",false,0,0,0);f.null_row=false;
    f.rows=0;run(f,0,"ABNX",true,0,0,0);run(f,1,"ABNX",true,0,0,0);f.rows=2;
    run(f,2,"DQRVDQRVDQRVDQRV",true,4,0,0);
    f.null_axis_at=3;run(f,2,"DQRVDQRVD",false,2,0,0);f.null_axis_at=0;
    f.null_child_at=2;run(f,2,"DQRVDQR",false,1,0,0);f.null_child_at=0;
    f.fail=22;run(f,0,"ABNCPLKLIJLIHTMYUFZSNCX",false,0,1,1);
    printf("PASS %u representative original action set logical notification checks\n",checks);
}

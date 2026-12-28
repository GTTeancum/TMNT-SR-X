#include "marvel_source_direction_action_ctor.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceDirectionScalarId{int n;};
struct MarvelSourceBaseInputAction{int n;};
struct MarvelSourceInputActionLocId{int n;};
struct MarvelSourceDirectionContextManager{int n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceDirectionActionNameArray{int n;};
struct MarvelSourceInputSetName{int n;};
static const MarvelSourceDirectionAction action={1};
static const MarvelSourceDirectionScalarId ids[]={{0},{1},{2},{3}};
static const MarvelSourceBaseInputAction base={1};
static const MarvelSourceInputActionLocId loc={1};
static const MarvelSourceDirectionContextManager context={1};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceDirectionActionNameArray arrays[]={{0},{1},{2},{3},{4}};
static const MarvelSourceInputSetName empty={1};
static const MarvelSourceDirectionAxis order[]={MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT};
typedef struct F{
    unsigned calls,fail,constructs,axis_writes,array_reads,item_writes,item_reads,null_array_at;
    bool editor,serializing,setter_route,null_arg,array_written;
    const MarvelSourceDirectionActionNameArray *last_array;
    char trace[64];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool new_id(void*ctx,const MarvelSourceDirectionScalarId**i){F*f=ctx;assert(f->constructs<4);if(!v(f,'N'))return false;*i=&ids[f->constructs++];return true;}
static bool write_axis(void*ctx,const MarvelSourceDirectionAction*a,MarvelSourceDirectionAxis axis,const MarvelSourceDirectionScalarId*i){F*f=ctx;assert(a==&action&&axis==order[f->axis_writes]&&i==&ids[f->axis_writes]);if(!v(f,'W'))return false;++f->axis_writes;return true;}
static bool qualify_base(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceBaseInputAction**b){F*f=ctx;assert(a==&action&&f->axis_writes==4);if(!v(f,'Q'))return false;*b=&base;return true;}
static bool loc_ctor(void*ctx,const MarvelSourceInputActionLocId**l){F*f=ctx;if(!v(f,'L'))return false;*l=&loc;return true;}
static bool loc_store(void*ctx,const MarvelSourceBaseInputAction*b,const MarvelSourceInputActionLocId*l){F*f=ctx;assert(b==&base&&l==&loc);return v(f,'F');}
static bool object(void*ctx,const MarvelSourceBaseInputAction*b){F*f=ctx;assert(b==&base);return v(f,'O');}
static bool get_context(void*ctx,const MarvelSourceDirectionContextManager**c){F*f=ctx;if(!v(f,'C'))return false;*c=&context;return true;}
static bool get_editor(void*ctx,const MarvelSourceDirectionContextManager*c,bool*b){F*f=ctx;assert(c==&context);if(!v(f,'E'))return false;*b=f->editor;return true;}
static bool new_names(void*ctx,int32_t n,const MarvelSourceDirectionActionNameArray**a){F*f=ctx;assert(n==4);if(!v(f,'A'))return false;*a=&arrays[0];return true;}
static bool write_names(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceDirectionActionNameArray*x){F*f=ctx;assert(a==&action&&x==(f->setter_route&&f->null_arg?0:&arrays[0]));if(!v(f,'D'))return false;f->array_written=true;return true;}
static bool read_names(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceDirectionActionNameArray**x){F*f=ctx;assert(a==&action&&f->array_reads<4&&f->array_written);if(!v(f,'R'))return false;
    f->last_array=&arrays[++f->array_reads];*x=(f->null_arg||f->array_reads==f->null_array_at)?0:f->last_array;return true;}
static bool empty_string(void*ctx,const MarvelSourceInputSetName**n){F*f=ctx;if(!v(f,'Z'))return false;*n=&empty;return true;}
static bool write_name(void*ctx,const MarvelSourceDirectionActionNameArray*a,int32_t i,const MarvelSourceInputSetName*n){F*f=ctx;assert(a==f->last_array&&i==(int32_t)f->item_writes&&n==&empty);if(!v(f,'S'))return false;++f->item_writes;return true;}
static bool get_manager(void*ctx,const MarvelSourceInputActionManager**m){F*f=ctx;if(!v(f,'M'))return false;*m=&manager;return true;}
static bool get_serial(void*ctx,const MarvelSourceInputActionManager*m,bool*b){F*f=ctx;assert(m==&manager);if(!v(f,'T'))return false;*b=f->serializing;return true;}
static bool get_item(void*ctx,const MarvelSourceDirectionActionNameArray*a,int32_t i,const MarvelSourceInputSetName**n){F*f=ctx;assert(a==f->last_array&&i==(int32_t)f->item_reads);if(!v(f,'I'))return false;++f->item_reads;*n=0;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,unsigned made,unsigned written,bool array_written,unsigned item_writes,unsigned item_reads){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;
    MarvelSourceInputIdBindingOps id={0};id.lookup=&lookup;id.get_empty_id_string=empty_string;id.get_action_manager_singleton=get_manager;
    MarvelSourceInputDirectionOps direction={0};direction.ctx=&f;MarvelSourceDirectionActionSetBindingOps b={0};b.direction=&direction;b.scalar_binding=&id;
    MarvelSourceDirectionInitOps init={0};init.binding=&b;init.read_action_names=read_names;init.get_action_name_at=get_item;init.write_action_name_at=write_name;init.write_axis_id=write_axis;init.get_context_manager=get_context;init.get_editor_mode=get_editor;init.get_serializing=get_serial;
    MarvelSourceBaseInputActionCtorOps common={&owner,loc_ctor,loc_store,object,0};
    MarvelSourceDirectionActionCtorOps ops={&init,&common,new_id,qualify_base,new_names,write_names};
    f.setter_route=route==2;
    bool got=route==0?marvel_source_direction_action_ctor(&ops,&action):
        route==1?marvel_source_recordable_direction_action_ctor(&ops,&action):
        marvel_source_direction_action_set_actions(&ops,&action,f.null_arg?0:&arrays[0]);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.constructs==made&&f.axis_writes==written&&f.array_written==array_written&&f.item_writes==item_writes&&f.item_reads==item_reads);++checks;
}
int main(void){
    F f={0};run(f,0,"NWNWNWNWQLFOCE",true,4,4,false,0,0);
    run(f,1,"NWNWNWNWQLFOCE",true,4,4,false,0,0);
    f.editor=true;run(f,0,"NWNWNWNWQLFOCEADRZSRZSRZSRZS",true,4,4,true,4,0);
    f.null_array_at=2;run(f,0,"NWNWNWNWQLFOCEADRZSRZ",false,4,4,true,1,0);f.null_array_at=0;
    f.fail=8;run(f,0,"NWNWNWNW",false,4,3,false,0,0);
    f.fail=12;run(f,0,"NWNWNWNWQLFO",false,4,4,false,0,0);
    f.fail=16;run(f,0,"NWNWNWNWQLFOCEAD",false,4,4,false,0,0);f.fail=0;
    f.editor=false;f.null_arg=true;run(f,2,"DCE",true,0,0,true,0,0);f.null_arg=false;
    f.editor=true;run(f,2,"DCEMT",true,0,0,true,0,0);
    f.serializing=true;run(f,2,"DCEMTRIRIRIRI",true,0,0,true,0,4);
    f.null_arg=true;run(f,2,"DCEMTR",false,0,0,true,0,0);f.null_arg=false;
    f.fail=5;run(f,2,"DCEMT",false,0,0,true,0,0);
    printf("PASS %u representative original direction action constructor checks\n",checks);
}

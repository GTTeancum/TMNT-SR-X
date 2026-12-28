#include "marvel_source_input_data_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionInputData{int n;};
struct MarvelSourceDirectionContextManager{int n;};
struct MarvelSourceInputActionManager{int n;};
static const MarvelSourceDirectionInputData data={1};
static const MarvelSourceDirectionContextManager contexts[]={{0},{1}};
static const MarvelSourceInputActionManager manager={1};
typedef struct F{
    unsigned calls,fail,context_reads,source_reads;
    bool editor,context_serializing,private_serializing,change_second_source;
    int32_t source,id,fields[4],source_override,argument;
    MarvelSourceInputDataEditorField field;
    char trace[40];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool get_source(void*ctx,const MarvelSourceDirectionInputData*d,int32_t*p){F*f=ctx;assert(d==&data);if(!v(f,'A'))return false;
    ++f->source_reads;*p=f->change_second_source&&f->source_reads==2?f->source_override:f->source;return true;}
static bool get_id(void*ctx,const MarvelSourceDirectionInputData*d,int32_t*p){F*f=ctx;assert(d==&data);if(!v(f,'I'))return false;*p=f->id;return true;}
static bool write_source(void*ctx,const MarvelSourceDirectionInputData*d,int32_t x){F*f=ctx;assert(d==&data);if(!v(f,'w'))return false;f->source=x;return true;}
static bool write_id(void*ctx,const MarvelSourceDirectionInputData*d,int32_t x){F*f=ctx;assert(d==&data);if(!v(f,'W'))return false;f->id=x;return true;}
static bool read_field(void*ctx,const MarvelSourceDirectionInputData*d,MarvelSourceInputDataEditorField field,int32_t*x){F*f=ctx;assert(d==&data&&(unsigned)field<4);if(!v(f,'R'))return false;*x=f->fields[field];return true;}
static bool write_field(void*ctx,const MarvelSourceDirectionInputData*d,MarvelSourceInputDataEditorField field,int32_t x){F*f=ctx;assert(d==&data&&(unsigned)field<4);if(!v(f,'F'))return false;f->fields[field]=x;return true;}
static bool get_context(void*ctx,const MarvelSourceDirectionContextManager**c){F*f=ctx;assert(f->context_reads<2);if(!v(f,'C'))return false;*c=&contexts[f->context_reads++];return true;}
static bool editor(void*ctx,const MarvelSourceDirectionContextManager*c,bool*b){F*f=ctx;assert(c==&contexts[0]);if(!v(f,'E'))return false;*b=f->editor;return true;}
static bool singleton(void*ctx,const MarvelSourceInputActionManager**m){F*f=ctx;if(!v(f,'S'))return false;*m=&manager;return true;}
static bool context_serial(void*ctx,const MarvelSourceDirectionContextManager*c,bool*b){F*f=ctx;assert(c==&contexts[1]);if(!v(f,'B'))return false;*b=f->context_serializing;return true;}
static bool private_serial(void*ctx,const MarvelSourceInputActionManager*m,bool*b){F*f=ctx;assert(m==&manager);if(!v(f,'P'))return false;*b=f->private_serializing;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool ok,int32_t source,int32_t id,int32_t field_index,int32_t field_value){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;
    MarvelSourceActionInputBindingsOps b={0};b.owner=&owner;
    MarvelSourceInputActionEdgeOps edge={0};edge.owner=&owner;edge.get_input_source=get_source;edge.get_input_id=get_id;
    MarvelSourceInputButtonMappingOps map={&b,&edge,0,0};
    MarvelSourceInputActionManagerCtorOps mgr={0};mgr.owner=&owner;mgr.read_singleton_field=singleton;mgr.get_context_manager=get_context;mgr.get_context_serializing=context_serial;mgr.read_serializing_field=private_serial;
    MarvelSourceInputDataMetadataOps ops={&map,&mgr,editor,write_source,write_id,read_field,write_field};
    bool got=route==0?marvel_source_input_data_set_input_id(&ops,&data,f.argument):
        route==1?marvel_source_input_data_set_source(&ops,&data,f.argument):
        route==2?marvel_source_input_data_apply_source_to_editor(&ops,&data):
        route==3?marvel_source_input_data_set_editor_field(&ops,&data,f.field,f.argument):
        route==4?marvel_source_input_data_apply_keyboard(&ops,&data):marvel_source_input_data_apply_mouse(&ops,&data);
    assert(got==ok&&!strcmp(trace,f.trace)&&f.source==source&&f.id==id);
    if(field_index>=0)assert(f.fields[field_index]==field_value);
    ++checks;
}
int main(void){
    F f={0};f.source=1;f.id=0;f.argument=8;run(f,0,"WCE",true,1,8,-1,0);
    f.editor=true;run(f,0,"WCESCBP",true,1,8,-1,0);
    f.context_serializing=true;f.change_second_source=true;f.source_override=0;run(f,0,"WCESCBAAIF",true,1,8,0,8);
    f.change_second_source=false;f.context_serializing=false;f.private_serializing=true;run(f,0,"WCESCBPAAIF",true,1,8,1,0);
    f.source=4;run(f,0,"WCESCBPA",true,4,8,-1,0);
    f.source=1;f.argument=1;run(f,1,"A",true,1,0,-1,0);
    f.argument=0;f.editor=false;run(f,1,"AwCE",true,0,0,-1,0);
    f.editor=true;f.private_serializing=false;f.fields[0]=14;
    run(f,1,"AwCESCBPARW",true,0,22,-1,0);
    f.change_second_source=true;f.source_override=1;f.fields[1]=3;
    run(f,1,"AwCESCBPARW",true,0,14,-1,0);f.change_second_source=false;
    f.private_serializing=true;f.id=-1;run(f,1,"AwCESCBPI",true,0,-1,-1,0);
    f.id=22;run(f,1,"AwCESCBPIAIF",true,0,22,0,14);
    f.source=1;f.id=14;run(f,2,"AIF",true,1,14,1,3);f.source=4;run(f,2,"A",true,4,14,-1,0);
    f.source=1;f.field=MARVEL_SOURCE_INPUT_DATA_AXIS;f.argument=9;run(f,3,"FARW",true,1,20,1,9);
    f.source=0;run(f,3,"FA",true,0,14,1,9);
    f.field=MARVEL_SOURCE_INPUT_DATA_BUTTON;f.argument=16;run(f,3,"FARW",true,0,24,0,16);
    f.source=2;f.field=MARVEL_SOURCE_INPUT_DATA_KEY;f.argument=123;run(f,3,"FARW",true,2,123,2,123);
    f.source=3;f.field=MARVEL_SOURCE_INPUT_DATA_MOUSE;f.argument=5;run(f,3,"FARW",true,3,5,3,5);
    f.fields[2]=77;f.fields[3]=6;run(f,4,"RW",true,3,77,-1,0);run(f,5,"RW",true,3,6,-1,0);
    f.fail=2;f.argument=8;run(f,0,"WC",false,3,8,-1,0);f.fail=0;
    f.field=MARVEL_SOURCE_INPUT_DATA_MOUSE;f.argument=9;f.fail=4;run(f,3,"FARW",false,3,14,3,9);
    printf("PASS %u representative original InputData logical metadata checks\n",checks);

}

#include "marvel_source_input_data_description.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionInputData{int n;};
struct MarvelSourceInputSetName{int n;};
static const MarvelSourceDirectionInputData data={1};
static const MarvelSourceInputSetName literals[]={{0},{1},{2}};
static const MarvelSourceInputSetName format[]={ {3},{4} };
static const MarvelSourceInputSetName enum_text[]={ {5},{6},{7},{8} };
static const MarvelSourceInputSetName result={9},sentinel={10};
typedef struct F{
    unsigned calls,fail,reads;
    int32_t sources[2],field_value;
    bool to_string,null_format;
    const MarvelSourceInputSetName *prefix,*part;
    char trace[16];
}F;
static bool v(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool source(void*ctx,const MarvelSourceDirectionInputData*d,int32_t*s){F*f=ctx;assert(d==&data&&f->reads<2);if(!v(f,'S'))return false;*s=f->sources[f->reads++];return true;}
static bool get_literal(void*ctx,MarvelSourceInputDataLiteral l,const MarvelSourceInputSetName**p){F*f=ctx;assert((unsigned)l<3);if(!v(f,"?NE"[l]))return false;
    *p=&literals[l];if(l==MARVEL_SOURCE_INPUT_DATA_LITERAL_NAME)f->prefix=*p;else f->part=*p;return true;}
static bool format_source(void*ctx,MarvelSourceInputDataSourceFormat form,int32_t s,const MarvelSourceInputSetName**p){F*f=ctx;assert(form==(f->to_string?MARVEL_SOURCE_INPUT_DATA_FORMAT_TOSTRING:MARVEL_SOURCE_INPUT_DATA_FORMAT_DESCRIPTION));assert(s==f->sources[f->reads-1]);
    if(!v(f,'F'))return false;
    *p=f->null_format?0:&format[form];if(f->to_string)f->part=*p;else f->prefix=*p;return true;}
static bool get_field(void*ctx,const MarvelSourceDirectionInputData*d,MarvelSourceInputDataEditorField field,int32_t*i){F*f=ctx;assert(d==&data&&field==(MarvelSourceInputDataEditorField)f->sources[1]);if(!v(f,'R'))return false;*i=f->field_value;return true;}
static bool enum_format(void*ctx,MarvelSourceInputDataEditorField field,int32_t val,const MarvelSourceInputSetName**p){F*f=ctx;assert(field==(MarvelSourceInputDataEditorField)f->sources[1]&&val==f->field_value);if(!v(f,'T'))return false;f->part=*p=&enum_text[field];return true;}
static bool concat(void*ctx,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,const MarvelSourceInputSetName**p){F*f=ctx;assert(a==f->prefix&&b==f->part&&a&&b);if(!v(f,'C'))return false;*p=&result;return true;}
static unsigned checks;
static void run(F f,const char*trace,bool ok){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;MarvelSourceActionInputBindingsOps b={0};b.owner=&o;
    MarvelSourceInputActionEdgeOps e={0};e.owner=&o;e.get_input_source=source;
    MarvelSourceInputButtonMappingOps map={0};map.bindings=&b;map.edges=&e;
    MarvelSourceInputActionManagerCtorOps mgr={0};mgr.owner=&o;
    MarvelSourceInputDataMetadataOps m={0};m.mapping=&map;m.manager=&mgr;m.read_editor_field=get_field;
    MarvelSourceInputDataDescriptionOps ops={&m,get_literal,format_source,enum_format,concat};
    const MarvelSourceInputSetName *out=&sentinel;
    bool got=f.to_string?marvel_source_input_data_to_string(&ops,&data,&out):marvel_source_input_data_description(&ops,&data,&out);
    assert(got==ok&&!strcmp(f.trace,trace)&&out==(ok?&result:&sentinel));++checks;
}
static void all(F f,const char*trace){
    run(f,trace,true);
    for(unsigned i=0;trace[i];++i){char prefix[16]={0};memcpy(prefix,trace,i+1);f.fail=i+1;run(f,prefix,false);}
}
int main(void){
    F f={0};f.sources[0]=4;f.field_value=-9;
    for(int i=0;i<4;i++){f.sources[1]=i;all(f,"SFSRTC");}
    f.sources[1]=-1;all(f,"SFS?C");f.sources[1]=4;run(f,"SFS?C",true);
    f.null_format=true;run(f,"SF",false);f.null_format=false;
    f.to_string=true;f.sources[0]=4;all(f,"NSEC");
    f.sources[0]=0;f.sources[1]=4;all(f,"NSSFC");f.sources[1]=1;run(f,"NSSFC",true);
    printf("PASS %u representative original InputData description checks\n",checks);
}

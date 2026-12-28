#include "marvel_source_input_manager_ctor_metadata_prefix.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputManager{int n;};
struct MarvelSourceInputPlatformHandleArray{int n;};
struct MarvelSourceInputButtonPressStateJaggedArray{int n;};
struct MarvelSourceInputActiveSetArray{int n;};
struct MarvelSourceInputRumbleInfoArray{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceLogicalSteamInputHandle{int n;};
struct MarvelSourceInputLogicalHandleArray{int n;};
struct MarvelSourceInputLogicalActionSetDictionary{int n;};
static const MarvelSourceInputManager manager={1};
static const MarvelSourceInputPlatformHandleArray handles={1};
static const MarvelSourceInputButtonPressStateJaggedArray states={1};
static const MarvelSourceInputActiveSetArray active={1};
static const MarvelSourceInputRumbleInfoArray rumble={1};
static const MarvelSourceInputSetName names[]={{0},{1},{2},{3},{4},{5}},lower[]={{6},{7},{8},{9},{10},{11}};
static const MarvelSourceLogicalSteamInputHandle h[]={{0},{1},{2},{3},{4},{5},{6},{7}};
static MarvelSourceInputLogicalHandleArray arrays[]={{0},{1}};
static const MarvelSourceInputLogicalActionSetDictionary dictionary={1};
typedef struct F{unsigned n,fail,literal_reads,children,reserved,arrays,stores,field_stores;bool pressed,a_array,s_array,dict;unsigned null_child_at;char trace[128];}F;
static bool v(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define MAKE(fn,T,token,ch) static bool fn(void*x,int32_t n,const T **out){F*f=x;assert(n==16);if(!v(f,ch))return false;*out=&token;return true;}
#define WRITE(fn,T,token,ch) static bool fn(void*x,const MarvelSourceInputManager*m,const T *p){F*f=x;assert(m==&manager&&p==&token);if(!v(f,ch))return false;++f->field_stores;return true;}
MAKE(new_handles,MarvelSourceInputPlatformHandleArray,handles,'H')
WRITE(write_handles,MarvelSourceInputPlatformHandleArray,handles,'h')
MAKE(new_states,MarvelSourceInputButtonPressStateJaggedArray,states,'S')
WRITE(write_states,MarvelSourceInputButtonPressStateJaggedArray,states,'s')
MAKE(new_active,MarvelSourceInputActiveSetArray,active,'A')
WRITE(write_active,MarvelSourceInputActiveSetArray,active,'a')
MAKE(new_rumble,MarvelSourceInputRumbleInfoArray,rumble,'R')
WRITE(write_rumble,MarvelSourceInputRumbleInfoArray,rumble,'r')
static const unsigned sequence[]={0,0,1,2,3,4,5,4};
static bool literal(void*x,MarvelSourceInputManagerCtorName l,const MarvelSourceInputSetName**out){F*f=x;assert(f->literal_reads<8&&(unsigned)l==sequence[f->literal_reads]);if(!v(f,'L'))return false;++f->literal_reads;*out=&names[l];return true;}
static bool reserve(void*x,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;assert(f->reserved<8&&f->literal_reads==f->reserved+1);if(!v(f,'Q'))return false;*out=f->null_child_at==f->reserved+1?0:&h[f->reserved];++f->reserved;return true;}
static bool object(void*x,const MarvelSourceLogicalSteamInputHandle*p){F*f=x;assert(p==&h[f->reserved-1]);return v(f,'O');}
static bool lowercase(void*x,const MarvelSourceInputSetName*p,const MarvelSourceInputSetName**out){F*f=x;assert(p==&names[sequence[f->literal_reads-1]]);if(!v(f,'l'))return false;*out=&lower[sequence[f->literal_reads-1]];return true;}
static bool set_name(void*x,const MarvelSourceLogicalSteamInputHandle*p,const MarvelSourceInputSetName*n){F*f=x;assert(p==&h[f->reserved-1]&&n==&lower[sequence[f->literal_reads-1]]);return v(f,'n');}
static bool set_source(void*x,const MarvelSourceLogicalSteamInputHandle*p,int32_t source){F*f=x;assert(p==&h[f->reserved-1]&&source==0);if(!v(f,'t'))return false;++f->children;return true;}
static bool write_a(void*x,const MarvelSourceInputManager*m,const MarvelSourceLogicalSteamInputHandle*p){F*f=x;assert(m==&manager&&p==&h[0]&&f->children==1);if(!v(f,'P'))return false;f->pressed=true;return true;}
static bool new_array(void*x,int32_t n,MarvelSourceInputLogicalHandleArray**out){F*f=x;assert(f->arrays<2&&n==(f->arrays?2:5));if(!v(f,'N'))return false;*out=&arrays[f->arrays++];return true;}
static bool store(void*x,MarvelSourceInputLogicalHandleArray*a,int32_t i,const MarvelSourceLogicalSteamInputHandle*p){F*f=x;assert(a==&arrays[f->arrays-1]&&i==(int32_t)(f->stores-(f->arrays==2?5u:0u))&&p==&h[f->children-1]&&f->children==f->stores+2);if(!v(f,'x'))return false;++f->stores;return true;}
static bool write_pressed(void*x,const MarvelSourceInputManager*m,const MarvelSourceInputLogicalHandleArray*a){F*f=x;assert(m==&manager&&a==&arrays[0]&&f->stores==5&&f->children==6);if(!v(f,'B'))return false;f->a_array=true;return true;}
static bool write_start(void*x,const MarvelSourceInputManager*m,const MarvelSourceInputLogicalHandleArray*a){F*f=x;assert(m==&manager&&a==&arrays[1]&&f->stores==7&&f->children==8);if(!v(f,'C'))return false;f->s_array=true;return true;}
static bool new_dict(void*x,const MarvelSourceInputLogicalActionSetDictionary**out){F*f=x;assert(f->pressed&&f->a_array&&f->s_array);if(!v(f,'D'))return false;*out=&dictionary;return true;}
static bool write_dict(void*x,const MarvelSourceInputManager*m,const MarvelSourceInputLogicalActionSetDictionary*p){F*f=x;assert(m==&manager&&p==&dictionary);if(!v(f,'d'))return false;f->dict=true;return true;}
static unsigned checks;
static void run(F f,const char*trace,bool expected,unsigned fields,unsigned children,unsigned stores,bool pressed,bool a_array,bool s_array,bool dict){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;
    MarvelSourceLogicalSteamInputHandleOps h_ops={&o,object,lowercase,0,set_name,0,set_source};
    MarvelSourceInputManagerCtorMetadataPrefixOps p={&o,&h_ops,new_handles,write_handles,new_states,write_states,new_active,write_active,new_rumble,write_rumble,literal,reserve,write_a,new_array,store,write_pressed,write_start,new_dict,write_dict};
    bool ok=marvel_source_input_manager_ctor_metadata_prefix(&p,&manager);
    assert(ok==expected&&!strcmp(f.trace,trace)&&f.field_stores==fields&&f.children==children&&f.stores==stores&&f.pressed==pressed&&f.a_array==a_array&&f.s_array==s_array&&f.dict==dict);++checks;
}
int main(void){
    F f={0};
    const char*all="HhSsAaRrLQOlntPNLQOlntxLQOlntxLQOlntxLQOlntxLQOlntxBNLQOlntxLQOlntxCDd";
    run(f,all,true,4,8,7,true,true,true,true);
    f.fail=4;run(f,"HhSs",false,1,0,0,false,false,false,false);
    f.fail=15;run(f,"HhSsAaRrLQOlntP",false,4,1,0,false,false,false,false);
    f.fail=23;run(f,"HhSsAaRrLQOlntPNLQOlntx",false,4,2,0,true,false,false,false);
    f.fail=0;f.null_child_at=3;run(f,"HhSsAaRrLQOlntPNLQOlntxLQ",false,4,2,1,true,false,false,false);
    f.null_child_at=0;f.fail=(unsigned)strlen(all)-3;char prefix[128]={0};memcpy(prefix,all,f.fail);run(f,prefix,false,4,8,6,true,true,false,false);
    f.fail=(unsigned)strlen(all);run(f,all,false,4,8,7,true,true,true,false);
    printf("PASS %u original InputManager bounded retained constructor checks\n",checks);
}

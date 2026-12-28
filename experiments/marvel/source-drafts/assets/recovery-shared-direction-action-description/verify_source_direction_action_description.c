#include "marvel_source_direction_action_description.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceDirectionActionNameArray{int n;};
struct MarvelSourceDirectionDescriptionArgs{int n;};
static const MarvelSourceDirectionAction action={1};
static const MarvelSourceInputSetName literals[]={{0},{1},{2}};
static const MarvelSourceInputSetName names[]={{3},{4},{5},{6},{7}};
static const MarvelSourceInputSetName empty_string={8},result={9},sentinel={10};
static const MarvelSourceDirectionActionNameArray arrays[]={{0},{1},{2},{3},{4},{5},{6},{7}};
static MarvelSourceDirectionDescriptionArgs args={1};
typedef struct F{
    unsigned calls,fail,name_reads,array_reads,item_reads[4],stored,next_arg;
    const MarvelSourceInputSetName *name[2],*axis[4][2],*expected[6],*actual[6];
    const MarvelSourceDirectionActionNameArray *last_array;
    unsigned null_array_at;
    int32_t type;
    char trace[64];
}F;
static bool v(F*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool literal(void*ctx,MarvelSourceDirectionDescriptionLiteral l,const MarvelSourceInputSetName**x){F*f=ctx;assert((unsigned)l<3);if(!v(f,"FLK"[l]))return false;*x=&literals[l];return true;}
static bool make_args(void*ctx,int32_t n,MarvelSourceDirectionDescriptionArgs**a){F*f=ctx;assert(n==6);if(!v(f,'A'))return false;*a=&args;return true;}
static bool name(void*ctx,const MarvelSourceDirectionAction*d,const MarvelSourceInputSetName**n){F*f=ctx;assert(d==&action&&f->name_reads<2);if(!v(f,'N'))return false;*n=f->name[f->name_reads++];return true;}
static bool empty(void*ctx,const MarvelSourceInputSetName*n,bool*b){F*f=ctx;if(!v(f,'E'))return false;*b=!n||n==&empty_string;return true;}
static bool store(void*ctx,MarvelSourceDirectionDescriptionArgs*a,int32_t i,const MarvelSourceInputSetName*n){F*f=ctx;assert(a==&args&&i==(int32_t)f->next_arg&&n==f->expected[i]);if(!v(f,'S'))return false;f->actual[i]=n;++f->stored;++f->next_arg;return true;}
static bool action_type(void*ctx,const MarvelSourceDirectionAction*d,int32_t*t){F*f=ctx;assert(d==&action&&f->next_arg==1);if(!v(f,'T'))return false;*t=f->type;return true;}
static bool store_type(void*ctx,MarvelSourceDirectionDescriptionArgs*a,int32_t i,int32_t t){F*f=ctx;assert(a==&args&&i==1&&f->next_arg==1&&t==f->type);if(!v(f,'B'))return false;++f->stored;++f->next_arg;return true;}
static bool read_array(void*ctx,const MarvelSourceDirectionAction*d,const MarvelSourceDirectionActionNameArray**a){F*f=ctx;assert(d==&action&&f->array_reads<8);if(!v(f,'R'))return false;f->last_array=&arrays[f->array_reads++];*a=f->array_reads==f->null_array_at?0:f->last_array;return true;}
static bool get_item(void*ctx,const MarvelSourceDirectionActionNameArray*a,int32_t i,const MarvelSourceInputSetName**n){F*f=ctx;assert(a==f->last_array&&i>=0&&i<4&&i+2==(int32_t)f->next_arg&&f->item_reads[i]<2);
    if(!v(f,'I'))return false;
    *n=f->axis[i][f->item_reads[i]++];return true;}
static bool format(void*ctx,const MarvelSourceInputSetName*p,MarvelSourceDirectionDescriptionArgs*a,const MarvelSourceInputSetName**o){F*f=ctx;assert(p==&literals[0]&&a==&args&&f->stored==6);if(!v(f,'Z'))return false;*o=&result;return true;}
static unsigned checks;
static void run(F f,const char*trace,bool ok,unsigned stores){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_direction_name=name;
    MarvelSourceInputIdBindingOps id={0};id.lookup=&lookup;MarvelSourceInputDirectionOps d={0};d.ctx=&f;d.get_action_type=action_type;
    MarvelSourceDirectionActionSetBindingOps bind={&d,&id,0,0,0};
    MarvelSourceDirectionInitOps init={0};init.binding=&bind;init.read_action_names=read_array;init.get_action_name_at=get_item;
    MarvelSourceDirectionDescriptionOps ops={&init,literal,make_args,empty,store,store_type,format};
    const MarvelSourceInputSetName *out=&sentinel;assert(marvel_source_direction_action_description(&ops,&action,&out)==ok);
    assert(!strcmp(trace,f.trace)&&out==(ok?&result:&sentinel)&&f.stored==stores);++checks;
}
int main(void){
    F f={0};f.name[0]=&names[0];f.name[1]=0;f.expected[0]=0;f.type=17;
    f.axis[0][0]=&names[1];f.axis[0][1]=&names[2];f.expected[2]=&names[2];
    f.axis[1][0]=0;f.expected[3]=&literals[2];f.axis[2][0]=&empty_string;f.expected[4]=&literals[2];
    f.axis[3][0]=&names[4];f.axis[3][1]=0;f.expected[5]=0;
    const char *trace="FANENSTBRIERIS RIEKS RIEKS RIERISZ";
    char full[64];unsigned j=0;for(unsigned i=0;trace[i];++i)if(trace[i]!=' ')full[j++]=trace[i];full[j]=0;
    run(f,full,true,6);
    unsigned stores=0;for(unsigned i=0;full[i];++i){char prefix[64]={0};memcpy(prefix,full,i+1);f.fail=i+1;run(f,prefix,false,stores);if(full[i]=='S'||full[i]=='B')++stores;}
    f.fail=0;f.name[0]=&empty_string;f.expected[0]=&literals[1];run(f,"FANELSTBRIERISRIEKSRIEKSRIERISZ",true,6);
    f.null_array_at=2;run(f,"FANELSTBRIER",false,2);
    printf("PASS %u representative original direction description checks\n",checks);
}

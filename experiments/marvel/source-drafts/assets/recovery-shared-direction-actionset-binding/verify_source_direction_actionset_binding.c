#include "marvel_source_direction_actionset_binding.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceDirectionScalarId{int n;};
struct MarvelSourceScalarId{int n;};
struct MarvelSourceInputActionSet{int n;};
static const MarvelSourceDirectionAction action={1};
static const MarvelSourceDirectionScalarId axis_ids[]={{0},{1},{2},{3}};
static const MarvelSourceScalarId scalar_ids[]={{0},{1},{2},{3}};
static const MarvelSourceInputActionSet sets[]={{0},{1},{2},{3},{4}};
static const MarvelSourceDirectionAxis order[]={MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT};
typedef struct F{
    unsigned calls,fail,axis_reads,set_reads,completed_writes,completed_raises,null_axis_at;
    bool null_set_arg,duplicate;
    const MarvelSourceInputActionSet *current[4],*last,*written;
    const MarvelSourceDirectionScalarId *axis;
    const MarvelSourceScalarId *scalar;
    char trace[32];
}F;
static bool visit(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool set_direction(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceInputActionSet*s){
    F*f=ctx;assert(a==&action&&s==(f->null_set_arg?0:&sets[0]));if(!visit(f,'S'))return false;f->written=s;return true;}
static bool axis_get(void*ctx,const MarvelSourceDirectionAction*a,MarvelSourceDirectionAxis axis,const MarvelSourceDirectionScalarId**i){
    F*f=ctx;assert(a==&action&&f->axis_reads<4&&axis==order[f->axis_reads]);if(!visit(f,'A'))return false;
    unsigned n=f->axis_reads++;f->axis=*i=(f->axis_reads==f->null_axis_at?0:&axis_ids[f->duplicate?0:n]);return true;}
static bool set_read(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceInputActionSet**s){
    F*f=ctx;assert(a==&action&&f->set_reads<4);if(!visit(f,'R'))return false;f->last=*s=f->current[f->set_reads++];return true;}
static bool qualify(void*ctx,const MarvelSourceDirectionScalarId*a,const MarvelSourceScalarId**i){
    F*f=ctx;assert(a==f->axis&&a);if(!visit(f,'Q'))return false;f->scalar=*i=&scalar_ids[a->n];return true;}
static bool set_id(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*s){
    F*f=ctx;assert(i==f->scalar&&s==f->last);if(!visit(f,'W'))return false;++f->completed_writes;return true;}
static bool raise(void*ctx,const MarvelSourceScalarId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*b){
    F*f=ctx;assert(i==f->scalar&&p==MARVEL_SOURCE_INPUT_PROPERTY_SET);if(!visit(f,'P'))return false;
    *b=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;++f->completed_raises;return true;}
static unsigned checks;
static void run(F f,const char*trace,bool ok,unsigned writes,unsigned raises){
    MarvelSourceInputScalarOps scalar={0};scalar.ctx=&f;MarvelSourceInputRepeatLifecycleOps life={0};life.scalar=&scalar;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&life;MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;
    MarvelSourceInputIdBindingOps binding={0};binding.lookup=&lookup;binding.write_id_set=set_id;binding.resolve_raise_body=raise;
    MarvelSourceInputDirectionOps direction={0};direction.ctx=&f;direction.get_axis_id=axis_get;
    MarvelSourceDirectionActionSetBindingOps ops={&direction,&binding,set_direction,set_read,qualify};
    f.written=&sets[4];
    assert(marvel_source_direction_action_set_set(&ops,&action,f.null_set_arg?0:&sets[0])==ok);
    assert(!strcmp(trace,f.trace)&&f.completed_writes==writes&&f.completed_raises==raises);
    assert(f.written==(f.fail==1?&sets[4]:f.null_set_arg?0:&sets[0]));++checks;
}
int main(void){
    const char *trace="SARQWPARQWPARQWPARQWP";
    F f={0};f.current[0]=&sets[1];f.current[1]=0;f.current[2]=&sets[2];f.current[3]=&sets[3];
    run(f,trace,true,4,4);f.null_set_arg=true;f.duplicate=true;run(f,trace,true,4,4);
    unsigned writes=0,raises=0;
    for(unsigned n=0;trace[n];++n){char prefix[32]={0};memcpy(prefix,trace,n+1);f.fail=n+1;run(f,prefix,false,writes,raises);if(trace[n]=='W')++writes;if(trace[n]=='P')++raises;}
    f.fail=0;f.null_axis_at=1;run(f,"SAR",false,0,0);
    f.null_axis_at=3;run(f,"SARQWPARQWPAR",false,2,2);
    printf("PASS %u representative original direction Set propagation checks\n",checks);
}

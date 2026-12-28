#include "marvel_source_input_manager_registration.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetName{int n;};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceInputActionSet sets[]={{0},{1},{2},{3}};
static const MarvelSourceInputActionSetList lists[]={{0},{1},{2}};
static const MarvelSourceInputSetName names[]={{0},{1},{2}};
typedef struct F {
    unsigned calls,fail,list_reads,candidates,incoming_reads,removed,added,null_list_at;
    bool incoming_null,null_candidate,remove_result;
    const MarvelSourceInputSetName *candidate_names[3],*incoming_names[3];
    const MarvelSourceInputActionSetList *last;
    const MarvelSourceInputActionSet *found;
    char trace[48];
} F;
static bool visit(F*f,char c){f->trace[f->calls++]=c;return f->calls!=f->fail;}
static bool read_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**l){
    F*f=ctx;assert(m==&manager&&f->list_reads<3);if(!visit(f,'L'))return false;
    f->last=&lists[f->list_reads++];*l=f->list_reads==f->null_list_at?0:f->last;return true;
}
static bool get_name(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputSetName**n){
    F*f=ctx;assert(s&&s==&sets[s->n]);
    if(!visit(f,s==&sets[3]?'I':'N'))return false;
    *n=s==&sets[3]?f->incoming_names[f->incoming_reads++]:f->candidate_names[s->n];return true;
}
static bool equals(void*ctx,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool*e){
    F*f=ctx;assert(f->incoming_reads&&b==f->incoming_names[f->incoming_reads-1]);
    if(!visit(f,'E'))return false;
    /* Abstract actual String.op_Equality provider result on supplied source refs. */
    *e=a==b;return true;
}
static bool find(void*ctx,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetFindPredicate pred,void*p,const MarvelSourceInputActionSet**out){
    F*f=ctx;assert(l==&lists[0]);if(!visit(f,'F'))return false;
    *out=0;for(unsigned i=0;i<f->candidates;i++){
        const MarvelSourceInputActionSet *candidate=f->null_candidate?0:&sets[i];bool match;
        if(!pred(p,candidate,&match))return false;
        if(match){f->found=*out=candidate;return true;}
    }
    return true;
}
static bool remove_set(void*ctx,const MarvelSourceInputActionSetList*l,const MarvelSourceInputActionSet*s,bool*b){
    F*f=ctx;assert(l==f->last&&l==&lists[1]&&s==f->found&&s);if(!visit(f,'R'))return false;
    ++f->removed;*b=f->remove_result;return true;
}
static bool add_set(void*ctx,const MarvelSourceInputActionSetList*l,const MarvelSourceInputActionSet*s){
    F*f=ctx;assert(l==f->last&&l==&lists[f->found?2:1]&&s==(f->incoming_null?0:&sets[3]));if(!visit(f,'A'))return false;
    ++f->added;return true;
}
static unsigned checks;
static void run(F f,const char*trace,bool ok,unsigned removed,unsigned added){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;owner.read_action_sets=read_sets;
    MarvelSourceInputActionLookupOps lookup={0};lookup.actionset=&owner;lookup.get_set_name=get_name;lookup.string_equals=equals;
    MarvelSourceInputManagerRegistrationOps ops={&lookup,find,remove_set,add_set};
    assert(marvel_source_input_manager_add_action_set(&ops,&manager,f.incoming_null?0:&sets[3])==ok);
    assert(!strcmp(trace,f.trace)&&f.removed==removed&&f.added==added);++checks;
}
static void all(F f,const char*trace){
    unsigned removed=strchr(trace,'R')!=0;run(f,trace,true,removed,1);removed=0;
    for(unsigned i=0;trace[i];i++){char prefix[48]={0};memcpy(prefix,trace,i+1);f.fail=i+1;run(f,prefix,false,removed,0);if(trace[i]=='R')removed=1;}
}
int main(void){
    F f={0};all(f,"LFLA");f.incoming_null=true;all(f,"LFLA");f.incoming_null=false;
    f.candidates=3;f.candidate_names[0]=&names[0];f.candidate_names[1]=&names[1];f.candidate_names[2]=&names[2];
    f.incoming_names[0]=&names[2];f.incoming_names[1]=&names[1];f.incoming_names[2]=&names[2];
    all(f,"LFNIENIELRLA");
    f.remove_result=true;all(f,"LFNIENIELRLA");
    f.incoming_names[0]=&names[0];all(f,"LFNIELRLA");
    f.incoming_names[0]=&names[1];f.incoming_names[1]=&names[2];f.incoming_names[2]=&names[0];all(f,"LFNIENIENIELA");
    f.candidate_names[0]=0;f.incoming_names[0]=0;all(f,"LFNIELRLA");
    f.incoming_null=true;run(f,"LFN",false,0,0);f.incoming_null=false;
    f.null_candidate=true;run(f,"LF",false,0,0);f.null_candidate=false;
    f.null_list_at=1;run(f,"L",false,0,0);f.null_list_at=2;run(f,"LFNIEL",false,0,0);
    f.null_list_at=3;run(f,"LFNIELRL",false,1,0);
    printf("PASS %u representative original registry registration checks\n",checks);
}

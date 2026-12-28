#include "marvel_original_status_list.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalStatusList { int opaque; };
struct MarvelOriginalStatusRow { int opaque; };
struct MarvelOriginalStatusOwner { int opaque; };
static MarvelOriginalStatusList list;
static MarvelOriginalStatusRow old_row,new_row;
static MarvelOriginalStatusOwner owners[4];
static unsigned cases;
typedef struct Fixture {
    bool ko,exiting,dead,existing,appended,null_ctor;
    int32_t target,old_type;
    unsigned n,fail,owner_reads,time_reads,writes,constructs,starts,max_calls;
    MarvelStatusNullableTime read[3],request,written;
    float max_result;
    char trace[64];
} Fixture;
static MarvelStatusNullableTime present(float v) { return (MarvelStatusNullableTime){true,v}; }
static bool bits(float a,float b) { return !memcmp(&a,&b,sizeof a); }
static Fixture fresh(void) { Fixture f={0}; f.existing=true; f.request=present(4.0f); f.read[0]=f.read[1]=f.read[2]=present(2.0f); f.max_result=4.0f; return f; }
static bool step(Fixture *f,char ch) { assert(f->n+1<sizeof f->trace); f->trace[f->n++]=ch; f->trace[f->n]=0; return f->n!=f->fail; }
static bool qualify(void *c,MarvelOriginalStatusList *l,MarvelStatusListMethod m) { Fixture *f=c; assert(l==&list&&m==MARVEL_STATUS_LIST_ADD); return step(f,'Q'); }
static bool count(void *c,MarvelOriginalStatusList *l,int32_t *v) { Fixture *f=c; assert(l==&list); if(!step(f,'C')) return false; *v=f->existing?1:0; return true; }
static bool item(void *c,MarvelOriginalStatusList *l,int32_t i,MarvelOriginalStatusRow **v) { Fixture *f=c; assert(l==&list&&i==0&&f->existing); if(!step(f,'I')) return false; *v=&old_row; return true; }
static bool type(void *c,MarvelOriginalStatusRow *r,int32_t *v) { Fixture *f=c; assert(r==&old_row); if(!step(f,'T')) return false; *v=f->old_type; return true; }
static bool owner(void *c,MarvelOriginalStatusList *l,MarvelOriginalStatusOwner **v) { Fixture *f=c; assert(l==&list&&f->owner_reads<4); if(!step(f,'O')) return false; *v=&owners[f->owner_reads++]; return true; }
#define OWNER_BOOL(name,field,ch) static bool name(void *c,MarvelOriginalStatusOwner *o,bool *v) { Fixture *f=c; assert(f->owner_reads&&o==&owners[f->owner_reads-1]); if(!step(f,ch)) return false; *v=f->field; return true; }
OWNER_BOOL(ko,ko,'K')
OWNER_BOOL(exiting,exiting,'X')
OWNER_BOOL(dead,dead,'D')
static bool time_remaining(void *c,MarvelOriginalStatusRow *r,MarvelStatusNullableTime *v) { Fixture *f=c; assert(r==&old_row&&f->time_reads<3); if(!step(f,'R')) return false; *v=f->read[f->time_reads++]; return true; }
static bool write_time(void *c,MarvelOriginalStatusRow *r,MarvelStatusNullableTime v) { Fixture *f=c; assert(r==(f->constructs?&new_row:&old_row)&&f->writes==0); if(!step(f,'W')) return false; f->written=v; ++f->writes; return true; }
static bool math_max(void *c,float a,float b,float *v) { Fixture *f=c; assert(f->time_reads==2&&bits(a,f->read[1].value)&&bits(b,f->request.value)); if(!step(f,'M')) return false; *v=f->max_result; ++f->max_calls; return true; }
static bool construct(void *c,MarvelOriginalStatusRow **v) { Fixture *f=c; if(!step(f,'N')) return false; ++f->constructs; *v=f->null_ctor?NULL:&new_row; return true; }
static bool parent(void *c,MarvelOriginalStatusRow *r,MarvelOriginalStatusList *l) { Fixture *f=c; assert(r==&new_row&&l==&list); return step(f,'P'); }
static bool set_type(void *c,MarvelOriginalStatusRow *r,int32_t v) { Fixture *f=c; assert(r==&new_row&&v==f->target); return step(f,'Y'); }
static bool append(void *c,MarvelOriginalStatusList *l,MarvelOriginalStatusRow *r) { Fixture *f=c; assert(l==&list&&r==&new_row&&f->writes==1); if(!step(f,'A')) return false; f->appended=true; return true; }
static bool started(void *c,MarvelOriginalStatusOwner *o,MarvelOriginalStatusRow *r) { Fixture *f=c; assert(f->owner_reads&&o==&owners[f->owner_reads-1]&&r==&new_row&&f->appended); if(!step(f,'S')) return false; ++f->starts; return true; }
static const MarvelStatusListOps base={.qualify=qualify,.count=count,.item=item,.virtual_type=type,.owner=owner};
static const MarvelStatusListAddOps add={ko,exiting,dead,time_remaining,write_time,math_max,construct,parent,set_type,append,started};
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
static void check(Fixture *f,const MarvelStatusListAddOps *a,const char *trace,MarvelStatusListResult expected) { MarvelStatusListResult r=marvel_original_status_list_add(&base,a,f,&list,f->target,f->request); if(r!=expected||strcmp(f->trace,trace)) fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,trace,(int)expected); assert(r==expected&&!strcmp(f->trace,trace)); ++cases; }
#define CHECK(t,r) check(&f,&add,t,r)
int main(void) {
    Fixture f=fresh(); CHECK("QOKODCITRRMW",DONE); assert(f.writes==1&&f.written.has_value&&bits(f.written.value,4.0f)&&f.max_calls==1&&!f.constructs);
    f=fresh(); f.read[1]=present(7.0f); f.max_result=7.0f; CHECK("QOKODCITRRMW",DONE); assert(bits(f.written.value,7.0f));
    f=fresh(); f.read[1]=present(NAN); f.max_result=NAN; CHECK("QOKODCITRRMW",DONE); assert(bits(f.written.value,f.max_result));
    f=fresh(); f.read[1].has_value=false; CHECK("QOKODCITRR",INC); assert(!f.writes&&!f.max_calls);
    f=fresh(); f.request.has_value=false; CHECK("QOKODCITRRW",DONE); assert(f.writes==1&&!f.written.has_value&&bits(f.written.value,0.0f));
    f=fresh(); f.read[0].has_value=f.read[1].has_value=f.read[2].has_value=false; CHECK("QOKODCITRRRW",DONE); assert(f.writes==1&&f.written.has_value&&bits(f.written.value,f.request.value));
    f=fresh(); f.read[0].has_value=f.read[1].has_value=f.read[2].has_value=f.request.has_value=false; CHECK("QOKODCITRRR",DONE); assert(!f.writes);
    f=fresh(); f.read[0].has_value=false; f.request.has_value=false; CHECK("QOKODCITRRW",DONE); assert(f.writes==1&&!f.written.has_value);
    f=fresh(); f.ko=true; CHECK("QOKOX",DONE); assert(!f.time_reads&&!f.writes);
    f=fresh(); f.ko=f.exiting=true; CHECK("QOKOXODCITRRMW",DONE); assert(f.owner_reads==3&&f.writes==1);
    f=fresh(); f.dead=true; CHECK("QOKOD",DONE); assert(!f.writes);
    f=fresh(); f.dead=true; f.target=f.old_type=1; CHECK("QOKODCITRRMW",DONE); assert(f.writes==1);
    f=fresh(); f.existing=false; CHECK("QOKODCNPYWAOS",DONE); assert(f.constructs==1&&f.appended&&f.starts==1&&f.owner_reads==3&&f.writes==1);
    f=fresh(); f.existing=false; f.request.has_value=false; CHECK("QOKODCNPYWAOS",DONE); assert(!f.written.has_value&&f.starts==1);
    f=fresh(); f.old_type=5; CHECK("QOKODCITCNPYWAOS",DONE); assert(f.constructs==1&&f.starts==1);
    f=fresh(); f.existing=false; f.null_ctor=true; CHECK("QOKODCN",INC); assert(!f.writes&&!f.appended&&!f.starts);
    { MarvelStatusListAddOps missing=add; missing.system_math_max_single=NULL; f=fresh(); check(&f,&missing,"QOKODCITRR",INC); assert(!f.writes); }
    { const char *t="QOKODCITRRMW"; unsigned i; char prefix[32]; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(); f.fail=i; CHECK(prefix,i==1?NS:INC); assert(!f.writes); } }
    { const char *t="QOKODCNPYWAOS"; unsigned i; char prefix[32]; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(); f.existing=false; f.fail=i; CHECK(prefix,i==1?NS:INC); assert(f.writes==(i>10?1u:0u)&&f.appended==(i>11)&&!f.starts); } }
    printf("PASS %u original StatusEffectList Add refresh cases\n",cases); return 0;
}

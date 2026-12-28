#include "marvel_original_status_list.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalStatusList { int opaque; };
struct MarvelOriginalStatusRow { int opaque; };
struct MarvelOriginalStatusOwner { int opaque; };
static MarvelOriginalStatusList lists[3];
static MarvelOriginalStatusOwner owners[3];
static MarvelOriginalStatusRow tick_row,other_row;
static unsigned cases;
typedef struct Fixture {
    bool can_update,override_third,missing_match,removed;
    unsigned n,fail,parent_reads,owner_reads,time_reads,updates,writes,ends,removes,null_parent_at,null_owner_at;
    float dt;
    int32_t type_id;
    MarvelStatusNullableTime read[3],written;
    char trace[64];
} Fixture;
static MarvelStatusNullableTime present(float v) { return (MarvelStatusNullableTime){true,v}; }
static bool bits(float a,float b) { return !memcmp(&a,&b,sizeof a); }
static Fixture fresh(void) { Fixture f={0}; f.can_update=true; f.dt=1.0f; f.read[0]=f.read[1]=present(4.0f); f.type_id=4; f.removed=true; return f; }
static bool step(Fixture *f,char ch) { assert(f->n+1<sizeof f->trace); f->trace[f->n++]=ch; f->trace[f->n]=0; return f->n!=f->fail; }
static bool qualify(void *c,MarvelOriginalStatusRow *r) { Fixture *f=c; assert(r==&tick_row); return step(f,'Q'); }
static bool parent(void *c,MarvelOriginalStatusRow *r,MarvelOriginalStatusList **v) { Fixture *f=c; assert(r==&tick_row&&f->parent_reads<3); if(!step(f,'P')) return false; ++f->parent_reads; *v=f->parent_reads==f->null_parent_at?NULL:&lists[f->parent_reads-1]; return true; }
static bool owner(void *c,MarvelOriginalStatusList *l,MarvelOriginalStatusOwner **v) { Fixture *f=c; assert(f->owner_reads<3&&l==&lists[f->owner_reads]); if(!step(f,'O')) return false; ++f->owner_reads; *v=f->owner_reads==f->null_owner_at?NULL:&owners[f->owner_reads-1]; return true; }
static bool can_update(void *c,MarvelOriginalStatusOwner *o,MarvelOriginalStatusRow *r,bool *v) { Fixture *f=c; assert(o==&owners[0]&&r==&tick_row); if(!step(f,'C')) return false; *v=f->can_update; return true; }
static bool update(void *c,MarvelOriginalStatusOwner *o,MarvelOriginalStatusRow *r,float dt) { Fixture *f=c; assert(o==&owners[1]&&r==&tick_row&&bits(dt,f->dt)); if(!step(f,'U')) return false; ++f->updates; return true; }
static bool read_time(void *c,MarvelOriginalStatusRow *r,MarvelStatusNullableTime *v) { Fixture *f=c; assert(r==&tick_row&&f->time_reads<3); if(!step(f,'R')) return false; if(f->time_reads==2&&!f->override_third) { assert(f->writes==1); *v=f->written; } else *v=f->read[f->time_reads]; ++f->time_reads; return true; }
static bool write_time(void *c,MarvelOriginalStatusRow *r,MarvelStatusNullableTime v) { Fixture *f=c; assert(r==&tick_row&&f->writes==0); if(!step(f,'W')) return false; f->written=v; ++f->writes; return true; }
static bool type(void *c,MarvelOriginalStatusRow *r,int32_t *v) { Fixture *f=c; assert(r==&tick_row||r==&other_row); if(!step(f,'T')) return false; *v=f->type_id; return true; }
static bool count(void *c,MarvelOriginalStatusList *l,int32_t *v) { Fixture *f=c; assert(l==&lists[2]); if(!step(f,'N')) return false; *v=f->missing_match?0:2; return true; }
static bool item(void *c,MarvelOriginalStatusList *l,int32_t i,MarvelOriginalStatusRow **v) { Fixture *f=c; assert(l==&lists[2]&&i==0&&!f->missing_match); if(!step(f,'I')) return false; *v=&other_row; return true; }
static bool ended(void *c,MarvelOriginalStatusOwner *o,MarvelOriginalStatusRow *r) { Fixture *f=c; assert(o==&owners[2]&&r==&other_row); if(!step(f,'E')) return false; ++f->ends; return true; }
static bool remove_row(void *c,MarvelOriginalStatusList *l,MarvelOriginalStatusRow *r,bool *v) { Fixture *f=c; assert(l==&lists[2]&&r==&other_row&&f->ends==1); if(!step(f,'D')) return false; *v=f->removed; ++f->removes; return true; }
static const MarvelStatusListOps base={.count=count,.item=item,.virtual_type=type,.owner=owner,.virtual_on_ended=ended,.remove=remove_row};
static const MarvelStatusRowTickOps tick={qualify,parent,can_update,update,read_time,write_time};
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
static void check(Fixture *f,const MarvelStatusRowTickOps *o,const char *trace,MarvelStatusListResult expected) { MarvelStatusListResult r=marvel_original_status_effect_tick(&base,o,f,&tick_row,f->dt); if(r!=expected||strcmp(f->trace,trace)) fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,trace,(int)expected); assert(r==expected&&!strcmp(f->trace,trace)); ++cases; }
#define CHECK(t,r) check(&f,&tick,t,r)
#define EXPIRE "QPOCPOURRWRPTNITOED"
int main(void) {
    Fixture f=fresh(); CHECK("QPOCPOURRWR",DONE); assert(f.updates==1&&f.writes==1&&f.written.has_value&&bits(f.written.value,3.0f)&&!f.ends);
    f=fresh(); f.can_update=false; CHECK("QPOC",DONE); assert(!f.updates&&!f.time_reads&&!f.writes);
    f=fresh(); f.read[0].has_value=false; CHECK("QPOCPOUR",DONE); assert(f.updates==1&&!f.writes);
    f=fresh(); f.read[1].has_value=false; CHECK("QPOCPOURRWR",DONE); assert(f.writes==1&&!f.written.has_value);
    f=fresh(); f.read[1]=present(9.0f); CHECK("QPOCPOURRWR",DONE); assert(bits(f.written.value,8.0f));
    f=fresh(); f.read[1]=present(1.0f); CHECK(EXPIRE,DONE); assert(f.written.has_value&&bits(f.written.value,0.0f)&&f.ends==1&&f.removes==1);
    f=fresh(); f.read[1]=present(0.5f); f.removed=false; CHECK(EXPIRE,DONE); assert(bits(f.written.value,-0.5f)&&f.ends==1&&f.removes==1);
    f=fresh(); f.read[1]=present(0.5f); f.missing_match=true; CHECK("QPOCPOURRWRPTN",DONE); assert(!f.ends&&!f.removes);
    f=fresh(); f.read[1]=present(0.5f); f.override_third=true; f.read[2]=present(2.0f); CHECK("QPOCPOURRWR",DONE); assert(bits(f.written.value,-0.5f)&&!f.ends);
    f=fresh(); f.read[1]=present(0.5f); f.override_third=true; f.read[2].has_value=false; CHECK("QPOCPOURRWR",DONE); assert(!f.ends);
    f=fresh(); f.dt=NAN; CHECK("QPOCPOURRWR",DONE); assert(f.written.has_value&&isnan(f.written.value)&&!f.ends);
    f=fresh(); f.dt=INFINITY; CHECK(EXPIRE,DONE); assert(isinf(f.written.value)&&signbit(f.written.value)&&f.ends==1);
    f=fresh(); f.dt=-2.0f; CHECK("QPOCPOURRWR",DONE); assert(bits(f.written.value,6.0f));
    f=fresh(); f.read[1]=present(-0.0f); f.dt=0.0f; CHECK(EXPIRE,DONE); assert(bits(f.written.value,-0.0f)&&f.ends==1);
    f=fresh(); f.null_parent_at=1; CHECK("QP",INC); assert(!f.updates);
    f=fresh(); f.null_owner_at=2; CHECK("QPOCPO",INC); assert(!f.updates);
    f=fresh(); f.read[1]=present(1.0f); f.null_parent_at=3; CHECK("QPOCPOURRWRPT",INC); assert(f.writes==1&&!f.ends);
    { MarvelStatusRowTickOps missing=tick; missing.set_time_remaining=NULL; f=fresh(); check(&f,&missing,"QPOCPOURR",INC); assert(!f.writes); }
    { const char *t=EXPIRE; unsigned i; char prefix[64]; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(); f.read[1]=present(1.0f); f.fail=i; CHECK(prefix,i==1?NS:INC); assert(f.updates==(i>7?1u:0u)&&f.writes==(i>10?1u:0u)&&f.ends==(i>18?1u:0u)&&!f.removes); } }
    printf("PASS %u original StatusEffect Tick cases\n",cases); return 0;
}

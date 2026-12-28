#include "marvel_original_status_list.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalStatusList { int opaque; };
struct MarvelOriginalStatusRow { int opaque; };
struct MarvelOriginalStatusOwner { int opaque; };
struct MarvelOriginalStatusExclusions { int opaque; };
static MarvelOriginalStatusList list;
static MarvelOriginalStatusRow rows[3];
static MarvelOriginalStatusOwner owner;
static MarvelOriginalStatusExclusions exclusion;
static unsigned cases;
typedef struct Fixture {
    MarvelStatusListMethod method;
    MarvelOriginalStatusRow *items[3],*ended[3],*ticked[3];
    int32_t types[3],length,exclude_type;
    unsigned n,fail,ends,ticks;
    bool ended_erases,ended_clears,tick_clears,null_owner;
    float delta;
    char trace[128];
} Fixture;
static Fixture fresh(MarvelStatusListMethod m) {
    Fixture f={0}; f.method=m; f.length=3; f.items[0]=&rows[0]; f.items[1]=&rows[1]; f.items[2]=&rows[2]; f.types[0]=f.types[2]=1; f.types[1]=4; f.exclude_type=1; f.delta=0.25f; return f;
}
static bool step(Fixture *f,char ch) { assert(f->n+1<sizeof f->trace); f->trace[f->n++]=ch; f->trace[f->n]=0; return f->n!=f->fail; }
static bool qualify(void *c,MarvelOriginalStatusList *l,MarvelStatusListMethod m) { Fixture *f=c; assert(l==&list&&m==f->method); return step(f,'Q'); }
static bool count(void *c,MarvelOriginalStatusList *l,int32_t *v) { Fixture *f=c; assert(l==&list); if(!step(f,'C')) return false; *v=f->length; return true; }
static bool item(void *c,MarvelOriginalStatusList *l,int32_t i,MarvelOriginalStatusRow **v) { Fixture *f=c; assert(l==&list); if(!step(f,'I')||i<0||i>=f->length) return false; *v=f->items[i]; return true; }
static bool type(void *c,MarvelOriginalStatusRow *r,int32_t *v) { Fixture *f=c; unsigned i; if(!step(f,'T')) return false; for(i=0;i<3;++i) if(r==&rows[i]) { *v=f->types[i]; return true; } assert(0); return false; }
static bool get_owner(void *c,MarvelOriginalStatusList *l,MarvelOriginalStatusOwner **v) { Fixture *f=c; assert(l==&list); if(!step(f,'O')) return false; *v=f->null_owner?NULL:&owner; return true; }
static bool erase(Fixture *f,MarvelOriginalStatusRow *r) { int32_t i,j; for(i=0;i<f->length;++i) if(r==f->items[i]) { for(j=i+1;j<f->length;++j) f->items[j-1]=f->items[j]; --f->length; return true; } return false; }
static bool ended(void *c,MarvelOriginalStatusOwner *o,MarvelOriginalStatusRow *r) { Fixture *f=c; assert(o==&owner&&f->ends<3); if(!step(f,'E')) return false; f->ended[f->ends++]=r; if(f->ended_erases) assert(erase(f,r)); if(f->ended_clears) f->length=0; return true; }
static bool remove_row(void *c,MarvelOriginalStatusList *l,MarvelOriginalStatusRow *r,bool *removed) { Fixture *f=c; assert(l==&list&&f->ends&&r==f->ended[f->ends-1]); if(!step(f,'R')) return false; *removed=erase(f,r); return true; }
static bool clear_storage(void *c,MarvelOriginalStatusList *l) { Fixture *f=c; assert(l==&list); if(!step(f,'X')) return false; f->length=0; return true; }
static bool contains(void *c,const MarvelOriginalStatusExclusions *e,int32_t type_id,bool *v) { Fixture *f=c; assert(e==&exclusion); if(!step(f,'K')) return false; *v=type_id==f->exclude_type; return true; }
static bool tick(void *c,MarvelOriginalStatusRow *r,float dt) { Fixture *f=c; assert(!memcmp(&dt,&f->delta,sizeof dt)&&f->ticks<3); if(!step(f,'V')) return false; f->ticked[f->ticks++]=r; if(f->tick_clears) f->length=0; return true; }
static const MarvelStatusListOps ops={qualify,count,item,type,get_owner,ended,remove_row,clear_storage,contains,tick};
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
static void check(Fixture *f,const char *trace,MarvelStatusListResult actual,MarvelStatusListResult expected) { if(actual!=expected||strcmp(f->trace,trace)) fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)actual,trace,(int)expected); assert(actual==expected&&!strcmp(f->trace,trace)); ++cases; }
#define FIND(t,id,r) check(&f,t,marvel_original_status_list_find(&ops,&f,&list,id,&out),r)
#define HAS(t,id,r) check(&f,t,marvel_original_status_list_has(&ops,&f,&list,id,&v),r)
#define REMOVE(t,id,r) check(&f,t,marvel_original_status_list_remove(&ops,&f,&list,id,&v),r)
#define CLEAR(t,e,r) check(&f,t,marvel_original_status_list_clear(&ops,&f,&list,e),r)
#define TICK(t,r) check(&f,t,marvel_original_status_list_tick(&ops,&f,&list,f.delta),r)
#define RESET(t,r) check(&f,t,marvel_original_status_list_reset(&ops,&f,&list),r)
int main(void) {
    Fixture f=fresh(MARVEL_STATUS_LIST_FIND); MarvelOriginalStatusRow *out=NULL; bool v=false;
    FIND("QCIT",1,DONE); assert(out==&rows[0]);
    f=fresh(MARVEL_STATUS_LIST_FIND); FIND("QCITCIT",4,DONE); assert(out==&rows[1]);
    f=fresh(MARVEL_STATUS_LIST_FIND); FIND("QCITCITCITC",9,DONE); assert(!out);
    f=fresh(MARVEL_STATUS_LIST_FIND); f.length=0; FIND("QC",1,DONE); assert(!out);
    f=fresh(MARVEL_STATUS_LIST_HAS); HAS("QCIT",1,DONE); assert(v);
    f=fresh(MARVEL_STATUS_LIST_HAS); HAS("QCITCITCITC",9,DONE); assert(!v);
    f=fresh(MARVEL_STATUS_LIST_REMOVE); REMOVE("QCITOER",1,DONE); assert(v&&f.length==2&&f.ended[0]==&rows[0]&&f.items[1]==&rows[2]);
    f=fresh(MARVEL_STATUS_LIST_REMOVE); REMOVE("QCITCITCITC",9,DONE); assert(!v&&f.ends==0&&f.length==3);
    f=fresh(MARVEL_STATUS_LIST_REMOVE); f.ended_erases=true; REMOVE("QCITOER",1,DONE); assert(!v&&f.ends==1&&f.length==2);
    f=fresh(MARVEL_STATUS_LIST_REMOVE); f.null_owner=true; v=true; REMOVE("QCITO",1,INC); assert(v&&f.ends==0);
    f=fresh(MARVEL_STATUS_LIST_RESET); RESET("QX",DONE); assert(f.length==0&&f.ends==0);
    f=fresh(MARVEL_STATUS_LIST_CLEAR); CLEAR("QCITCITOERITCITCITOERITCITOER",NULL,DONE); assert(f.length==0&&f.ends==3&&f.ended[0]==&rows[0]&&f.ended[1]==&rows[2]&&f.ended[2]==&rows[1]);
    f=fresh(MARVEL_STATUS_LIST_CLEAR); CLEAR("QCITKITKTCITCITOERITK",&exclusion,DONE); assert(f.length==2&&f.ends==1&&f.ended[0]==&rows[1]&&f.items[0]==&rows[0]&&f.items[1]==&rows[2]);
    f=fresh(MARVEL_STATUS_LIST_CLEAR); f.ended_clears=true; CLEAR("QCITCITOERI",NULL,INC); assert(f.length==0&&f.ends==1);
    f=fresh(MARVEL_STATUS_LIST_CLEAR); f.length=0; CLEAR("QC",NULL,DONE);
    f=fresh(MARVEL_STATUS_LIST_TICK); TICK("QCCIVCIVCIV",DONE); assert(f.ticks==3&&f.ticked[0]==&rows[2]&&f.ticked[1]==&rows[1]&&f.ticked[2]==&rows[0]);
    f=fresh(MARVEL_STATUS_LIST_TICK); f.tick_clears=true; f.delta=NAN; TICK("QCCIVCC",DONE); assert(f.ticks==1&&f.ticked[0]==&rows[2]);
    f=fresh(MARVEL_STATUS_LIST_TICK); f.length=0; TICK("QC",DONE); assert(f.ticks==0);
    { MarvelStatusListOps missing=ops; missing.remove=NULL; f=fresh(MARVEL_STATUS_LIST_REMOVE); v=false; check(&f,"QCITOE",marvel_original_status_list_remove(&missing,&f,&list,1,&v),INC); assert(!v&&f.ends==1&&f.length==3); }
    { const char *t="QCITOER"; char prefix[32]; unsigned i; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(MARVEL_STATUS_LIST_REMOVE); f.fail=i; v=true; REMOVE(prefix,1,i==1?NS:INC); assert(v&&f.ends==(i>6?1u:0u)&&f.length==3); } }
    { const char *t="QCITCIT"; char prefix[32]; unsigned i; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(MARVEL_STATUS_LIST_FIND); f.fail=i; out=&rows[2]; FIND(prefix,4,i==1?NS:INC); assert(out==&rows[2]); } }
    { const char *t="QCCIVCC"; char prefix[32]; unsigned i; for(i=1;i<=strlen(t);++i) { memcpy(prefix,t,i); prefix[i]=0; f=fresh(MARVEL_STATUS_LIST_TICK); f.tick_clears=true; f.fail=i; TICK(prefix,i==1?NS:INC); assert(f.ticks==(i>5?1u:0u)); } }
    printf("PASS %u original StatusEffectList lifecycle cases\n",cases); return 0;
}

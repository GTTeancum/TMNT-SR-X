#include "marvel_original_damage_record_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelDamageRecord{int opaque;};struct MarvelDamageRecordActor{int opaque;};struct MarvelDamageRecordHistory{int opaque;};struct MarvelDamageRecordAttack{int opaque;};struct MarvelDamageRecordString{int opaque;};
static MarvelDamageRecord record,clone,other_clone;static MarvelDamageRecordActor player,enemy,projectile,other_actor;static MarvelDamageRecordHistory histories[3];static MarvelDamageRecordAttack attack;static MarvelDamageRecordString name,empty_name;static unsigned cases;
typedef struct Fixture{MarvelDamageRecordMethod method;MarvelDamageRecordActor *owner_arg,*owners[4],*projectile_owners[2];bool reused_list,clone_same,clone_bad_cast,null_attack,null_name;int32_t owner_type;unsigned n,fail,owner_reads,projectile_reads,new_count,published,history_reads,clears,owner_writes;char trace[64];}Fixture;
static Fixture fresh(MarvelDamageRecordMethod m){Fixture f={0};f.method=m;f.owner_arg=&other_actor;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qualify(void*c,MarvelDamageRecord*r,MarvelDamageRecordMethod m){Fixture*f=c;assert(r==&record&&m==f->method);return step(f,'Q');}
static bool face(void*c,MarvelDamageRecord*r,bool v){Fixture*f=c;assert(r==&record&&v);return step(f,'F');}
static bool base_ctor(void*c,MarvelDamageRecord*r,MarvelDamageRecordActor*a){Fixture*f=c;assert(r==&record&&a==f->owner_arg);return step(f,'B');}
static bool new_history(void*c,MarvelDamageRecordHistory**v){Fixture*f=c;assert(f->new_count<3);if(!step(f,'N'))return false;*v=&histories[f->reused_list?0:f->new_count];++f->new_count;return true;}
static bool set_history(void*c,MarvelDamageRecord*r,MarvelDamageRecordHistoryField k,MarvelDamageRecordHistory*h){Fixture*f=c;assert(r==&record&&(unsigned)k==f->published&&h==&histories[f->published]);if(!step(f,'S'))return false;++f->published;return true;}
static bool get_owner(void*c,MarvelDamageRecord*r,MarvelDamageRecordActor**v){Fixture*f=c;assert(r==&record&&f->owner_reads<4);if(!step(f,'O'))return false;*v=f->owners[f->owner_reads++];return true;}
static bool isinst(void*c,MarvelDamageRecordActor*a,MarvelDamageRecordActorType k,MarvelDamageRecordActor**v){Fixture*f=c;assert((unsigned)k<3u);if(!step(f,"PEJ"[k]))return false;*v=((k==MARVEL_DAMAGE_ACTOR_PLAYER&&a==&player)||(k==MARVEL_DAMAGE_ACTOR_ENEMY&&a==&enemy)||(k==MARVEL_DAMAGE_ACTOR_PROJECTILE&&a==&projectile))?a:NULL;return true;}
static bool projectile_owner(void*c,MarvelDamageRecordActor*a,MarvelDamageRecordActor**v){Fixture*f=c;assert(a==&projectile&&f->projectile_reads<2);if(!step(f,'U'))return false;*v=f->projectile_owners[f->projectile_reads++];return true;}
static bool set_owner_type(void*c,MarvelDamageRecord*r,int32_t v){Fixture*f=c;assert(r==&record&&v>=1&&v<=4);if(!step(f,'T'))return false;f->owner_type=v;++f->owner_writes;return true;}
static bool has_hit(void*c,MarvelDamageRecord*r,bool v){Fixture*f=c;assert(r==&record&&!v);return step(f,'H');}
static bool get_history(void*c,MarvelDamageRecord*r,MarvelDamageRecordHistoryField k,MarvelDamageRecordHistory**v){Fixture*f=c;assert(r==&record&&(unsigned)k==f->history_reads&&f->history_reads<3);if(!step(f,'G'))return false;*v=&histories[f->history_reads++];return true;}
static bool clear_history(void*c,MarvelDamageRecordHistory*h){Fixture*f=c;assert(f->clears<3&&h==&histories[f->clears]);if(!step(f,'C'))return false;++f->clears;return true;}
static bool memberwise(void*c,MarvelDamageRecord*r,MarvelDamageRecord**v){Fixture*f=c;assert(r==&record);if(!step(f,'M'))return false;*v=f->clone_same?&record:&clone;return true;}
static bool cast_clone(void*c,MarvelDamageRecord*r,MarvelDamageRecordMethod m,MarvelDamageRecord**v){Fixture*f=c;assert(r==&clone&&m==f->method);if(!step(f,'K'))return false;*v=f->clone_bad_cast?&other_clone:r;return true;}
static bool get_attack(void*c,MarvelDamageRecord*r,const MarvelDamageRecordAttack**v){Fixture*f=c;assert(r==&record);if(!step(f,'A'))return false;*v=f->null_attack?NULL:&attack;return true;}
static bool attack_name(void*c,const MarvelDamageRecordAttack*a,const MarvelDamageRecordString**v){Fixture*f=c;assert(a==&attack);if(!step(f,'V'))return false;*v=f->null_name?NULL:&name;return true;}
static bool empty(void*c,const MarvelDamageRecordString**v){Fixture*f=c;if(!step(f,'Z'))return false;*v=&empty_name;return true;}
static const MarvelDamageRecordOps ops={qualify,face,base_ctor,new_history,set_history,get_owner,isinst,projectile_owner,set_owner_type,has_hit,get_history,clear_history,memberwise,cast_clone,get_attack,attack_name,empty};
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
#define CT MARVEL_DAMAGE_RECORD_EX_CTOR
#define RESET MARVEL_DAMAGE_RECORD_EX_RESET
#define CL MARVEL_DAMAGE_RECORD_EX_CLONE
#define BASE "QFBNSNSNSO"
#define PROJ_ENEMY "QFBNSNSNSOOPOEOJUPUET"
static void check(Fixture*f,const char*t,MarvelDamageRecordStatus r,MarvelDamageRecordStatus want){if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);assert(r==want&&!strcmp(t,f->trace));++cases;}
#define CTOR(t,r) check(&f,t,marvel_original_damage_record_construct_ex(&ops,&f,&record,f.owner_arg),r)
#define RST(t,r) check(&f,t,marvel_original_damage_record_reset(&ops,&f,&record,f.method),r)
#define CLONE(t,r) check(&f,t,marvel_original_damage_record_clone(&ops,&f,&record,f.method,&out),r)
#define NAME(t,r) check(&f,t,marvel_original_damage_record_attack_name(&ops,&f,&record,&s),r)
int main(void){Fixture f=fresh(CT);MarvelDamageRecord*out=NULL;const MarvelDamageRecordString*s=NULL;bool predicate=true;
 CTOR(BASE,DONE);assert(f.published==3&&!f.owner_writes);
 f=fresh(CT);f.owners[0]=&other_actor;f.owners[1]=&player;CTOR("QFBNSNSNSOOPT",DONE);assert(f.owner_type==1&&f.owner_writes==1);
 f=fresh(CT);f.owners[0]=&other_actor;f.owners[1]=NULL;f.owners[2]=&enemy;CTOR("QFBNSNSNSOOPOET",DONE);assert(f.owner_type==2);
 f=fresh(CT);f.owners[0]=&other_actor;f.owners[3]=&projectile;f.projectile_owners[0]=&player;CTOR("QFBNSNSNSOOPOEOJUPT",DONE);assert(f.owner_type==3);
 f=fresh(CT);f.owners[0]=&other_actor;f.owners[3]=&projectile;f.projectile_owners[1]=&enemy;CTOR(PROJ_ENEMY,DONE);assert(f.owner_type==4&&f.projectile_reads==2);
 f=fresh(CT);f.owners[0]=&other_actor;f.owners[3]=&projectile;CTOR("QFBNSNSNSOOPOEOJUPUE",DONE);assert(!f.owner_writes);
 f=fresh(CT);f.owners[0]=&other_actor;CTOR("QFBNSNSNSOOPOEOJ",DONE);assert(!f.owner_writes);
 f=fresh(CT);f.reused_list=true;CTOR("QFBNSN",INC);assert(f.published==1);
 f=fresh(RESET);RST("QHGCGCGC",DONE);assert(f.clears==3&&!f.new_count);
 f=fresh(MARVEL_DAMAGE_RECORD_BASE_RESET);RST("Q",DONE);assert(!f.clears);
 f=fresh(CL);CLONE("QMK",DONE);assert(out==&clone);
 f=fresh(MARVEL_DAMAGE_RECORD_BASE_CLONE);CLONE("QMK",DONE);assert(out==&clone);
 f=fresh(MARVEL_DAMAGE_RECORD_TYPE_CLONE);CLONE("QMK",DONE);assert(out==&clone);
 f=fresh(CL);f.clone_same=true;out=&other_clone;CLONE("QM",INC);assert(out==&other_clone);
 f=fresh(CL);f.clone_bad_cast=true;out=&other_clone;CLONE("QMK",INC);assert(out==&other_clone);
 f=fresh(MARVEL_DAMAGE_RECORD_EX_ATTACK_NAME);NAME("QAV",DONE);assert(s==&name);
 f=fresh(MARVEL_DAMAGE_RECORD_EX_ATTACK_NAME);f.null_attack=true;NAME("QAZ",DONE);assert(s==&empty_name);
 f=fresh(MARVEL_DAMAGE_RECORD_EX_ATTACK_NAME);f.null_name=true;NAME("QAVZ",DONE);assert(s==&empty_name);
 f=fresh(MARVEL_DAMAGE_RECORD_EX_CAN_FORCE);check(&f,"Q",marvel_original_damage_record_can_force_immediate(&ops,&f,&record,&predicate),DONE);assert(!predicate);
 {const char*t=PROJ_ENEMY;char p[64];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(CT);f.owners[0]=&other_actor;f.owners[3]=&projectile;f.projectile_owners[1]=&enemy;f.fail=i;CTOR(p,i==1?NS:INC);assert(!f.owner_writes);}}
 {const char*t="QHGCGCGC";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(RESET);f.fail=i;RST(p,i==1?NS:INC);}}
 {const char*t="QMK";char p[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(CL);f.fail=i;out=&other_clone;CLONE(p,i==1?NS:INC);assert(out==&other_clone);}}
 printf("PASS %u original damage record lifecycle cases\n",cases);return 0;}

#include "marvel_original_player_defense.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelDefensePlayer{int opaque;};struct MarvelDefenseReference{int opaque;};
static MarvelDefensePlayer player;static MarvelDefenseReference ref;static unsigned cases;
typedef struct Fixture{char trace[32];unsigned n,fail_at,writes;MarvelDefenseMethod method,actual_can;bool authority,ko,control,ground,grab,airgrab,rising;const MarvelDefenseReference *exit,*target,*shield;float swap,defend;}Fixture;
static Fixture fresh(void){Fixture f={0};f.method=MARVEL_DEFENSE_PLAYER_SHOULD;f.actual_can=MARVEL_DEFENSE_PLAYER_CAN;f.authority=f.control=f.ground=true;f.defend=1.0f;return f;}
static bool log_call(Fixture*f,MarvelDefensePlayer*p,char code){assert(p==&player&&f->n+1<sizeof f->trace);f->trace[f->n++]=code;f->trace[f->n]=0;return f->fail_at!=f->n;}
static bool qualify(void*c,MarvelDefensePlayer*p,MarvelDefenseMethod m){Fixture*f=c;assert(m==f->method);return log_call(f,p,'Q');}
#define BOOL(name,field,ch) static bool name(void*c,MarvelDefensePlayer*p,bool*v){Fixture*f=c;if(!log_call(f,p,ch))return false;*v=f->field;return true;}
BOOL(authority,authority,'A') BOOL(ko,ko,'K') BOOL(control,control,'C') BOOL(ground,ground,'G')
#define REF(name,field,ch) static bool name(void*c,MarvelDefensePlayer*p,const MarvelDefenseReference**r){Fixture*f=c;if(!log_call(f,p,ch))return false;*r=f->field;return true;}
REF(room_exit,exit,'E') REF(grab_target,target,'T') REF(shield_projectile,shield,'S')
static bool resolve(void*c,MarvelDefensePlayer*p,MarvelDefenseMethod*m){Fixture*f=c;if(!log_call(f,p,'V'))return false;*m=f->actual_can;return true;}
static bool state(void*c,MarvelDefensePlayer*p,int32_t n,bool*v){Fixture*f=c;switch(n){case 21:if(!log_call(f,p,'1'))return false;*v=f->grab;return true;case 25:if(!log_call(f,p,'2'))return false;*v=f->airgrab;return true;case 13:if(!log_call(f,p,'3'))return false;*v=f->rising;return true;default:assert(0);return false;}}
static bool read_buffer(void*c,MarvelDefensePlayer*p,int32_t n,float*v){Fixture*f=c;assert(n==4||n==5);if(!log_call(f,p,n==5?'B':'D'))return false;*v=n==5?f->swap:f->defend;return true;}
static bool write_buffer(void*c,MarvelDefensePlayer*p,int32_t n,float v){Fixture*f=c;assert(n==4&&f->defend>0.0f&&v==0.0f&&!signbit(v));if(!log_call(f,p,'W'))return false;f->defend=v;++f->writes;return true;}
static const MarvelDefenseOps ops={qualify,authority,ko,room_exit,control,ground,grab_target,resolve,shield_projectile,state,read_buffer,write_buffer};
#define U MARVEL_DEFENSE_UNAVAILABLE
#define F MARVEL_DEFENSE_FALSE
#define T MARVEL_DEFENSE_TRUE
static void check(Fixture*f,const char*trace,MarvelDefenseResult actual,MarvelDefenseResult expected,unsigned writes){assert(actual==expected&&!strcmp(trace,f->trace)&&f->writes==writes);if(writes)assert(f->defend==0.0f&&!signbit(f->defend));++cases;}
#define SHOULD(trace,r,w) check(&f,trace,marvel_original_player_should_defend(&ops,&f,&player),r,w)
#define CAN(trace,r) check(&f,trace,marvel_original_player_can_defend(&ops,&f,&player),r,0)
#define CAP(trace,r) check(&f,trace,marvel_original_captain_can_defend(&ops,&f,&player),r,0)
#define HAS(trace,r) check(&f,trace,marvel_original_captain_has_shield(&ops,&f,&player),r,0)
#define BUFFER(trace,r,w,n,clear) check(&f,trace,marvel_original_player_back_buffer_active(&ops,&f,&player,n,clear),r,w)
int main(void){
 Fixture f=fresh();SHOULD("QAKECGTV123BDW",T,1);
 f=fresh();f.authority=false;SHOULD("QA",F,0);
 f=fresh();f.ko=true;SHOULD("QAK",F,0);
 f=fresh();f.exit=&ref;SHOULD("QAKE",F,0);
 f=fresh();f.control=false;SHOULD("QAKEC",F,0);
 f=fresh();f.ground=false;SHOULD("QAKECG",F,0);
 f=fresh();f.target=&ref;SHOULD("QAKECGT",F,0);
 f=fresh();f.grab=true;SHOULD("QAKECGTV1",F,0);
 f=fresh();f.airgrab=true;SHOULD("QAKECGTV12",F,0);
 f=fresh();f.rising=true;SHOULD("QAKECGTV123",F,0);
 f=fresh();f.actual_can=MARVEL_DEFENSE_CAPTAIN_CAN;f.shield=&ref;SHOULD("QAKECGTVS",F,0);
 f=fresh();f.actual_can=MARVEL_DEFENSE_CAPTAIN_CAN;SHOULD("QAKECGTVS123BDW",T,1);
 f=fresh();f.swap=1.0f;SHOULD("QAKECGTV123B",F,0);assert(f.swap==1.0f&&f.defend==1.0f);
 f=fresh();f.defend=0.0f;SHOULD("QAKECGTV123BD",F,0);
 f=fresh();f.defend=-1.0f;SHOULD("QAKECGTV123BD",F,0);
 f=fresh();f.defend=NAN;SHOULD("QAKECGTV123BD",F,0);
 f=fresh();f.defend=-0.0f;SHOULD("QAKECGTV123BD",F,0);assert(signbit(f.defend));
 f=fresh();f.swap=NAN;f.defend=INFINITY;SHOULD("QAKECGTV123BDW",T,1);
 {MarvelDefenseOps missing=ops;missing.resolve_virtual_can=NULL;f=fresh();check(&f,"QAKECGT",marvel_original_player_should_defend(&missing,&f,&player),U,0);}
 f=fresh();f.actual_can=MARVEL_DEFENSE_PLAYER_SHOULD;SHOULD("QAKECGTV",U,0);
 {const char*full="QAKECGTV123BDW";char prefix[32];for(unsigned i=1;i<=strlen(full);++i){memcpy(prefix,full,i);prefix[i]=0;f=fresh();f.fail_at=i;SHOULD(prefix,U,0);}}
 f=fresh();f.method=MARVEL_DEFENSE_CAPTAIN_HAS_SHIELD;HAS("QS",T);
 f=fresh();f.method=MARVEL_DEFENSE_CAPTAIN_HAS_SHIELD;f.shield=&ref;HAS("QS",F);
 f=fresh();f.method=MARVEL_DEFENSE_PLAYER_CAN;CAN("Q123",T);
 f=fresh();f.method=MARVEL_DEFENSE_PLAYER_CAN;f.grab=true;CAN("Q1",F);
 f=fresh();f.method=MARVEL_DEFENSE_PLAYER_CAN;f.airgrab=true;CAN("Q12",F);
 f=fresh();f.method=MARVEL_DEFENSE_PLAYER_CAN;f.rising=true;CAN("Q123",F);
 f=fresh();f.method=MARVEL_DEFENSE_CAPTAIN_CAN;f.shield=&ref;CAP("QS",F);
 f=fresh();f.method=MARVEL_DEFENSE_CAPTAIN_CAN;CAP("QS123",T);
 f=fresh();f.method=MARVEL_DEFENSE_PLAYER_BACK_BUFFER;f.swap=1.0f;BUFFER("QB",T,0,5,false);
 f=fresh();f.method=MARVEL_DEFENSE_PLAYER_BACK_BUFFER;BUFFER("QDW",T,1,4,true);
 f=fresh();f.method=MARVEL_DEFENSE_PLAYER_BACK_BUFFER;f.defend=0.0f;BUFFER("QD",F,0,4,true);
 printf("PASS %u original Player defense predicate cases\n",cases);assert(cases==45);return 0;
}

#include "marvel_original_status_utility.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalStatusOwner{int opaque;};struct MarvelOriginalStatusList{int opaque;};struct MarvelOriginalStatusRow{int opaque;};struct MarvelStatusMovementSettings{int opaque;};struct MarvelStatusMovementConfig{int opaque;};struct MarvelStatusEndAnimator{int opaque;};struct MarvelStatusStartAnimationID{int opaque;};
static MarvelOriginalStatusOwner actor;static MarvelOriginalStatusList list;static MarvelOriginalStatusRow row;static MarvelStatusMovementSettings settings;static MarvelStatusMovementConfig config;static MarvelStatusEndAnimator animator;static MarvelStatusStartAnimationID jump;static unsigned cases;
typedef struct Fixture{MarvelStatusMovementMethod method;bool has_status,strafe,faster,enraged,alert,null_settings,null_config,null_jump;int32_t status,current_id,jump_id;float slow_factor,strafe_factor,faster_factor,enraged_factor,fly_factor,alert_factor;char trace[64];unsigned n,fail;}Fixture;
static Fixture fresh(MarvelStatusMovementMethod m){Fixture f={0};f.method=m;f.slow_factor=0.5f;f.strafe_factor=2.0f;f.faster_factor=3.0f;f.enraged_factor=4.0f;f.fly_factor=5.0f;f.alert_factor=6.0f;f.current_id=1;f.jump_id=2;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qualify(void*c,MarvelOriginalStatusOwner*a,MarvelStatusMovementMethod m){Fixture*f=c;assert(a==&actor&&m==f->method);return step(f,'Q');}
static bool field(void*c,MarvelOriginalStatusOwner*a,MarvelOriginalStatusList**v){Fixture*f=c;assert(a==&actor);if(!step(f,'L'))return false;*v=&list;return true;}
static bool list_qualify(void*c,MarvelOriginalStatusList*l,MarvelStatusListMethod m){Fixture*f=c;assert(l==&list&&m==MARVEL_STATUS_LIST_HAS);return step(f,'S');}
static bool count(void*c,MarvelOriginalStatusList*l,int32_t*v){Fixture*f=c;assert(l==&list);if(!step(f,'C'))return false;*v=f->has_status?1:0;return true;}
static bool item(void*c,MarvelOriginalStatusList*l,int32_t i,MarvelOriginalStatusRow**v){Fixture*f=c;assert(l==&list&&i==0&&f->has_status);if(!step(f,'I'))return false;*v=&row;return true;}
static bool type(void*c,MarvelOriginalStatusRow*r,int32_t*v){Fixture*f=c;assert(r==&row);if(!step(f,'T'))return false;*v=f->status;return true;}
static bool settings_get(void*c,MarvelStatusMovementSettings**v){Fixture*f=c;if(!step(f,'M'))return false;*v=f->null_settings?NULL:&settings;return true;}
static bool slow_factor(void*c,MarvelStatusMovementSettings*s,float*v){Fixture*f=c;assert(s==&settings);if(!step(f,'F'))return false;*v=f->slow_factor;return true;}
static bool state(void*c,MarvelOriginalStatusOwner*a,int32_t n,bool*v){Fixture*f=c;assert(a==&actor&&n==20);if(!step(f,'A'))return false;*v=f->strafe;return true;}
#define FACTOR(name,field,ch) static bool name(void*c,MarvelOriginalStatusOwner*a,float*v){Fixture*f=c;assert(a==&actor);if(!step(f,ch))return false;*v=f->field;return true;}
FACTOR(strafe,strafe_factor,'R') FACTOR(faster,faster_factor,'V') FACTOR(enraged_factor,enraged_factor,'N') FACTOR(fly,fly_factor,'H') FACTOR(alert_factor,alert_factor,'W')
static bool config_get(void*c,MarvelStatusMovementConfig**v){Fixture*f=c;if(!step(f,'G'))return false;*v=f->null_config?NULL:&config;return true;}
static bool config_active(void*c,MarvelStatusMovementConfig*s,int32_t n,bool*v){Fixture*f=c;assert(s==&config&&n==6);if(!step(f,'B'))return false;*v=f->faster;return true;}
#define FLAG(name,field,ch) static bool name(void*c,MarvelOriginalStatusOwner*a,bool*v){Fixture*f=c;assert(a==&actor);if(!step(f,ch))return false;*v=f->field;return true;}
FLAG(enraged,enraged,'E') FLAG(alert,alert,'Z')
static bool get_animator(void*c,MarvelOriginalStatusOwner*a,MarvelStatusEndAnimator**v){Fixture*f=c;assert(a==&actor);if(!step(f,'J'))return false;*v=&animator;return true;}
static bool current_id(void*c,MarvelStatusEndAnimator*a,int32_t*v){Fixture*f=c;assert(a==&animator);if(!step(f,'K'))return false;*v=f->current_id;return true;}
static bool jump_up(void*c,MarvelOriginalStatusOwner*a,const MarvelStatusStartAnimationID**v){Fixture*f=c;assert(a==&actor);if(!step(f,'U'))return false;*v=f->null_jump?NULL:&jump;return true;}
static bool jump_id(void*c,const MarvelStatusStartAnimationID*a,int32_t*v){Fixture*f=c;assert(a==&jump);if(!step(f,'D'))return false;*v=f->jump_id;return true;}
static const MarvelStatusUtilityOps utility={.status_list_field=field};
static const MarvelStatusListOps list_ops={.qualify=list_qualify,.count=count,.item=item,.virtual_type=type};
static const MarvelStatusMovementOps ops={qualify,settings_get,slow_factor,state,strafe,config_get,config_active,faster,enraged,enraged_factor,get_animator,current_id,jump_up,jump_id,fly,alert,alert_factor};
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
#define CH MARVEL_STATUS_MOVEMENT_CHARACTER
#define EN MARVEL_STATUS_MOVEMENT_ENEMY
#define BO MARVEL_STATUS_MOVEMENT_BOSS
#define HE MARVEL_STATUS_MOVEMENT_HELA
#define DR MARVEL_STATUS_MOVEMENT_DRONE
static void check(Fixture*f,const char*t,MarvelStatusListResult want,float expected){float v=123.0f;MarvelStatusListResult r=marvel_original_status_movement_factor(&utility,&list_ops,&ops,f,&actor,f->method,&v);if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);assert(r==want&&!strcmp(t,f->trace));if(isnan(expected))assert(isnan(v));else assert(v==expected&&(!v?!!signbit(v)==!!signbit(expected):true));++cases;}
#define FULL "QLSCITMFARGBVENJKUDH"
int main(void){
 Fixture f=fresh(CH);check(&f,"QLSC",DONE,1);f=fresh(CH);f.has_status=true;check(&f,"QLSCITMF",DONE,0.5f);f=fresh(CH);f.has_status=true;f.status=4;check(&f,"QLSCITC",DONE,1);f=fresh(CH);f.has_status=true;f.null_settings=true;check(&f,"QLSCITM",INC,123);f=fresh(CH);f.has_status=true;f.slow_factor=-0.0f;check(&f,"QLSCITMF",DONE,-0.0f);
 f=fresh(EN);check(&f,"QLSCAGB",DONE,1);f=fresh(EN);f.has_status=f.strafe=f.faster=true;check(&f,"QLSCITMFARGBV",DONE,3);f=fresh(EN);f.null_config=true;check(&f,"QLSCAG",INC,123);f=fresh(EN);f.has_status=f.strafe=true;f.slow_factor=INFINITY;f.strafe_factor=0.0f;check(&f,"QLSCITMFARGB",DONE,NAN);
 f=fresh(BO);check(&f,"QLSCAGBE",DONE,1);f=fresh(BO);f.has_status=f.strafe=f.faster=f.enraged=true;check(&f,"QLSCITMFARGBVEN",DONE,12);
 f=fresh(HE);check(&f,"QLSCAGBEJKUD",DONE,1);f=fresh(HE);f.has_status=f.strafe=f.faster=f.enraged=true;f.jump_id=f.current_id;check(&f,FULL,DONE,60);f=fresh(HE);f.null_jump=true;check(&f,"QLSCAGBEJKU",INC,123);
 f=fresh(DR);check(&f,"QZLSCAGB",DONE,1);f=fresh(DR);f.has_status=f.strafe=f.faster=f.alert=true;check(&f,"QZLSCITMFARGBVW",DONE,18);
 {const char*t=FULL;char p[64];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(HE);f.has_status=f.strafe=f.faster=f.enraged=true;f.jump_id=f.current_id;f.fail=i;check(&f,p,i==1?NS:INC,123);}}
 {const char*t="QZLSCITMFARGBVW";char p[64];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(DR);f.has_status=f.strafe=f.faster=f.alert=true;f.fail=i;check(&f,p,i==1?NS:INC,123);}}
 printf("PASS %u original status movement factor cases\n",cases);return 0;
}

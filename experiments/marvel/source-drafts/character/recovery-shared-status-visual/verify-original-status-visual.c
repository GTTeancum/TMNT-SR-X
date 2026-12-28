#include "marvel_original_status_visual.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalStatusOwner{int opaque;};struct MarvelStatusEndAnimator{int opaque;};static MarvelOriginalStatusOwner actor;static MarvelStatusEndAnimator animator;static unsigned cases;
typedef struct Fixture{MarvelStatusVisualMethod method;float timer[2],expected_channel,burn_time,expected_burn;double sine;bool null_anim,knockdown;unsigned n,fail,timer_reads,constructs,sets,burn_writes;char trace[32];}Fixture;
static Fixture fresh(MarvelStatusVisualMethod m){Fixture f={0};f.method=m;f.timer[0]=0.5f;f.timer[1]=0.3f;f.sine=1.0;f.expected_channel=0.5f;f.burn_time=f.expected_burn=2.5f;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qualify(void*c,MarvelOriginalStatusOwner*a,MarvelStatusVisualMethod m){Fixture*f=c;assert(a==&actor&&m==f->method);return step(f,'Q');}
static bool timer(void*c,MarvelOriginalStatusOwner*a,float*v){Fixture*f=c;assert(a==&actor&&f->timer_reads<2);if(!step(f,'L'))return false;*v=f->timer[f->timer_reads++];return true;}
static bool sine(void*c,double arg,double*v){Fixture*f=c;double expected=(double)(f->timer[0]*3.0f);assert(isnan(expected)?isnan(arg):arg==expected);if(!step(f,'S'))return false;*v=f->sine;return true;}
static bool get_animator(void*c,MarvelOriginalStatusOwner*a,MarvelStatusEndAnimator**v){Fixture*f=c;assert(a==&actor);if(!step(f,'A'))return false;*v=f->null_anim?NULL:&animator;return true;}
static bool white(void*c,MarvelStatusVisualColor*v){Fixture*f=c;if(!step(f,'W'))return false;*v=(MarvelStatusVisualColor){255,255,255,255};return true;}
static bool black(void*c,MarvelStatusVisualColor*v){Fixture*f=c;if(!step(f,'B'))return false;*v=(MarvelStatusVisualColor){0,0,0,255};return true;}
static bool construct(void*c,float r,float g,float b,float a,MarvelStatusVisualColor*v){Fixture*f=c;if(isnan(f->expected_channel))assert(isnan(r)&&isnan(g)&&isnan(b)&&isnan(a));else assert(r==f->expected_channel&&g==r&&b==r&&a==1.0f);if(!step(f,'C'))return false;*v=(MarvelStatusVisualColor){17,18,19,20};++f->constructs;return true;}
static bool set_color(void*c,MarvelStatusEndAnimator*a,MarvelStatusVisualColor v){Fixture*f=c;assert(a==&animator&&v.r==17&&v.g==18&&v.b==19&&v.a==20&&f->constructs==1);if(!step(f,'V'))return false;++f->sets;return true;}
static bool burn_time(void*c,MarvelOriginalStatusOwner*a,float*v){Fixture*f=c;assert(a==&actor);if(!step(f,'D'))return false;*v=f->burn_time;return true;}
static bool burn_write(void*c,MarvelOriginalStatusOwner*a,float v){Fixture*f=c;assert(a==&actor&&(isnan(f->expected_burn)?isnan(v):v==f->expected_burn));if(!step(f,'T'))return false;++f->burn_writes;return true;}
static const MarvelStatusVisualOps ops={qualify,timer,sine,get_animator,white,black,construct,set_color,burn_time,burn_write};
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
#define COS MARVEL_STATUS_VISUAL_COSMIC_ANIMATION
#define CH MARVEL_STATUS_VISUAL_CHARACTER_BURN_STARTED
#define EN MARVEL_STATUS_VISUAL_ENEMY_BURN_STARTED
#define FULL "QLSLAWBCV"
static void check(Fixture*f,const char*t,MarvelStatusListResult want){MarvelStatusListResult r=f->method==COS?marvel_original_update_cosmic_hold_animation(&ops,f,&actor):marvel_original_on_burning_started(&ops,f,&actor,f->method,f->knockdown);if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);assert(r==want&&!strcmp(t,f->trace));++cases;}
int main(void){Fixture f=fresh(COS);check(&f,FULL,DONE);assert(f.sets==1&&f.timer_reads==2);
 f=fresh(COS);f.timer[1]=0.15f;f.expected_channel=0.625f;check(&f,FULL,DONE);
 f=fresh(COS);f.timer[1]=-1.0f;f.expected_channel=0.75f;check(&f,FULL,DONE);
 f=fresh(COS);f.timer[1]=100.0f;check(&f,FULL,DONE);
 f=fresh(COS);f.sine=-1.0;f.expected_channel=1.0f;check(&f,FULL,DONE);
 f=fresh(COS);f.sine=0;f.expected_channel=0.75f;check(&f,FULL,DONE);
 f=fresh(COS);f.timer[1]=NAN;f.expected_channel=NAN;check(&f,FULL,DONE);
 f=fresh(COS);f.timer[0]=NAN;f.sine=NAN;f.expected_channel=NAN;check(&f,FULL,DONE);
 f=fresh(COS);f.null_anim=true;check(&f,"QLSLAWBC",INC);assert(f.constructs==1&&!f.sets);
 f=fresh(CH);check(&f,"Q",DONE);assert(!f.burn_writes);f=fresh(CH);f.knockdown=true;check(&f,"Q",DONE);assert(!f.burn_writes);
 f=fresh(EN);check(&f,"QDT",DONE);assert(f.burn_writes==1);f=fresh(EN);f.knockdown=true;f.expected_burn=0.0f;check(&f,"QT",DONE);assert(f.burn_writes==1);f=fresh(EN);f.burn_time=f.expected_burn=NAN;check(&f,"QDT",DONE);
 {const char*t=FULL;char p[32];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(COS);f.fail=i;check(&f,p,i==1?NS:INC);assert(!f.sets);}}
 {const char*t="QDT";char p[32];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(p,t,i);p[i]=0;f=fresh(EN);f.fail=i;check(&f,p,i==1?NS:INC);assert(!f.burn_writes);}}
 printf("PASS %u original status visual and burn-start cases\n",cases);return 0;}

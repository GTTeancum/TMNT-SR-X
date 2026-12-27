#include "marvel_product_enemy_grabber_source.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
/* Host callback/identity fixture only, never a native gameplay owner. */
typedef struct F{int a,b,c,d,e,f;size_t n;uint8_t step;bool throwing,active,prologue,none,target_none,same,valid,changed;unsigned cg,sg,ng,writes,stop; }F;
static bool owns(void*u,const MarvelProductEnemyGrabberSource*o){F*f=u;return f->valid&&o->actual_enemy==&f->a;}
static bool visit(void*u,const MarvelProductEnemyGrabberSource*o,MarvelEnemyGrabberVisit p,uint64_t v){return owns(u,o)&&o->phase==p&&o->visit==v&&v==1;}
static bool current_enemy(void*u,const void**x){F*f=u;++f->cg;*x=f->none?NULL:&f->b;return true;}
static bool list(void*u,const void*a,const void**x){F*f=u;assert(a==&f->b);*x=&f->c;return true;}
static bool count(void*u,const void*a,size_t*x){F*f=u;assert(a==&f->c);*x=f->n;return true;}
static bool step(void*u,uint8_t*x){F*f=u;++f->sg;*x=f->step;return true;}
static bool item(void*u,const void*a,size_t i,const void**x){F*f=u;assert(a==&f->c&&i==(size_t)f->step+1);*x=&f->d;return true;}
static bool id(void*u,const void*a,const void**x){F*f=u;assert(a==&f->d);*x=&f->e;return true;}
static bool resolve(void*u,const void*a,const void**x){F*f=u;assert(a==&f->e);*x=&f->f;return true;}
static bool melee(void*u,const void*a){F*f=u;return a==&f->f;}
static bool name(void*u,const void*a,MarvelCookedBytes*x){F*f=u;assert(a==&f->f);++f->ng;static const uint8_t y[]="GrabThrow",n[]="GrabHit";*x=f->throwing?(MarvelCookedBytes){y,9}:(MarvelCookedBytes){n,7};return true;}
static bool current(void*u,const void**x){F*f=u;*x=f->same?&f->f:&f->d;return true;}
static bool configured(void*u,const void**x){F*f=u;*x=&f->e;return true;}
static bool stage(void*u,const void**x){F*f=u;*x=&f->b;return true;}
static bool prologue(void*u,const void*a,bool*x){F*f=u;assert(a==&f->b);*x=f->prologue;return true;}
static bool player(void*u,const void**x){F*f=u;*x=&f->c;return true;}
static bool hero(void*u,const void*p,unsigned i,void**x){F*f=u;assert(p==&f->c&&i==1);*x=&f->d;return true;}
static bool disabled(void*u,void*h,bool x){F*f=u;assert(h==&f->d&&!x);++f->writes;return true;}
static bool target(void*u,const void**x){F*f=u;*x=f->target_none?NULL:&f->e;return true;}
static bool stop(void*u,unsigned x){F*f=u;assert(x==3);++f->stop;return true;}
static bool active(void*u,const void*a,bool*x){F*f=u;assert(a==&f->e);*x=f->active;return true;}
int main(void){F f={.valid=true,.n=2,.prologue=true};const char tag[]="ParisSerializer.EnemyGrabberReadWriter";
 MarvelStage01TypedActor row={.common.reader_name={(const uint8_t*)tag,sizeof tag-1},.type=MARVEL_COOKED_STAGE_ENEMY_GRABBER};
 MarvelStage01TypedCatalog c={.objects=&row,.object_count=1,.object_capacity=1,.accepted_scene={(const uint8_t*)tag,sizeof tag-1}};
 MarvelProductEnemyGrabberOps h={&f,owns,visit,current_enemy,list,count,step,item,id,resolve,melee,name,current,configured,stage,prologue,player,hero,disabled,target,stop,active};
 MarvelProductEnemyGrabberSource o={0};assert(marvel_product_enemy_grabber_source_prepare(&o,&h,&c,0,&f.a,1,2,3,4));const void*r=NULL;
 assert(marvel_product_enemy_grabber_get_grab_multihit(&o,1,&r)&&r==&f.f&&f.cg==3&&f.sg==2&&f.ng==2);
 f.throwing=true;assert(marvel_product_enemy_grabber_get_grab_multihit(&o,1,&r)&&!r);
 f.n=1;f.same=false;assert(marvel_product_enemy_grabber_get_grab_multihit(&o,1,&r)&&!r);
 f.same=true;assert(marvel_product_enemy_grabber_get_grab_multihit(&o,1,&r)&&r==&f.f);
 assert(!marvel_product_enemy_grabber_get_grab_multihit(&o,2,&r));
 assert(marvel_product_enemy_grabber_state_grab_enter_tail(&o,1)&&f.writes==1);f.prologue=false;assert(marvel_product_enemy_grabber_state_grab_enter_tail(&o,1)&&f.writes==1);
 MarvelEnemyGrabberTickResult t;f.prologue=true;f.active=true;assert(marvel_product_enemy_grabber_state_grab_tick_prefix(&o,1,&t)&&t==MARVEL_ENEMY_GRABBER_TICK_RETURN);
 f.active=false;assert(marvel_product_enemy_grabber_state_grab_tick_prefix(&o,1,&t)&&t==MARVEL_ENEMY_GRABBER_TICK_CONTINUE);
 f.target_none=true;assert(marvel_product_enemy_grabber_state_grab_tick_prefix(&o,1,&t)&&t==MARVEL_ENEMY_GRABBER_TICK_RETURN&&f.stop==1);
 f.valid=false;assert(!marvel_product_enemy_grabber_state_grab_enter_tail(&o,1));puts("EnemyGrabber source identity/order fixture PASS");}

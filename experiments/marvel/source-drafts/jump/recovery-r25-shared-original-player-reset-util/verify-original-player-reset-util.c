#include "marvel_original_player_reset_util.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int n;};struct MOActionBuffer{int n;};struct MOClearAllOccurrence{int n;};struct MOCameraTargetOccurrence{int n;};struct MOStartScene{int n;};
typedef struct{char log[64];unsigned n,fail,arrays,writes,adds;bool camera_mode,null_camera,duplicate,wrong_target,mismatch;int32_t length;float cells[2],hold;bool attack,power;MOJumpActor actor;MOActionBuffer buffer[2];MOClearAllOccurrence clear;MOCameraTargetOccurrence target;MOStartScene scene;int camera,list;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define A F*f=x;assert(a==&f->actor)
static bool own_clear(void*x,MOJumpActor*a,const MOClearAllOccurrence*q,const MOOriginalClearOps*o){A;assert(q==&f->clear&&o->ctx==f);return mark(f,'q');}
static bool array(void*x,MOJumpActor*a,MOActionBuffer**out){A;if(!mark(f,'B'))return false;*out=&f->buffer[f->mismatch&&f->arrays>0];++f->arrays;return true;}
static bool length(void*x,MOActionBuffer*b,int32_t*out){F*f=x;assert(b==&f->buffer[0]);if(!mark(f,'L'))return false;*out=f->length;return true;}
static bool cell(void*x,MOActionBuffer*b,int32_t i,float v){F*f=x;assert(b==&f->buffer[0]&&i>=0&&i<f->length&&i<2&&v==0);if(!mark(f,'W'))return false;f->cells[i]=v;++f->writes;return true;}
static bool timer(void*x,MOJumpActor*a,float v){A;assert(v==0);if(!mark(f,'T'))return false;f->hold=v;return true;}
static bool attack(void*x,MOJumpActor*a,bool v){A;assert(v);if(!mark(f,'A'))return false;f->attack=v;return true;}
static bool power(void*x,MOJumpActor*a,bool v){A;assert(v);if(!mark(f,'P'))return false;f->power=v;return true;}
static bool own_target(void*x,MOJumpActor*a,const MOCameraTargetOccurrence*q){A;return mark(f,'Q')&&q==&f->target;}
static bool scene(void*x,MOStartScene**out){F*f=x;if(!mark(f,'S'))return false;*out=&f->scene;return true;}
static bool camera(void*x,MOStartScene*s,MarvelOriginalRepresentativeRef*out){F*f=x;assert(s==&f->scene);if(!mark(f,'K'))return false;*out=f->null_camera?(MarvelOriginalRepresentativeRef){0}:(MarvelOriginalRepresentativeRef){&f->camera,2};return true;}
static bool claim(void*x,MOJumpActor*a,const MOCameraTargetOccurrence*q,MarvelOriginalRepresentativeRef camera,const MarvelOriginalCameraTargetOps*o,MarvelOriginalRepresentativeRef*out){A;assert(q==&f->target&&camera.object==&f->camera&&camera.lifetime==2&&o->ctx==f);if(!mark(f,'H'))return false;*out=f->wrong_target?(MarvelOriginalRepresentativeRef){0}:(MarvelOriginalRepresentativeRef){a,17};return true;}
#undef A
static bool own_camera(void*x,MarvelOriginalRepresentativeRef r){F*f=x;assert(r.object==&f->camera&&r.lifetime==2);return mark(f,'o');}
static bool list(void*x,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=x;assert(r.object==&f->camera);if(!mark(f,'G'))return false;*out=(MarvelOriginalRepresentativeRef){&f->list,3};return true;}
static bool contains(void*x,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef t,bool*out){F*f=x;assert(r.object==&f->list&&t.object==&f->actor&&t.lifetime==17);if(!mark(f,'C'))return false;*out=f->duplicate;return true;}
static bool add(void*x,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef t){F*f=x;assert(r.object==&f->list&&t.object==&f->actor&&t.lifetime==17);if(!mark(f,'A'))return false;++f->adds;return true;}
static bool force(void*x,MarvelOriginalRepresentativeRef r,bool*out){F*f=x;assert(r.object==&f->camera);if(!mark(f,'F'))return false;*out=false;return true;}
static bool count(void*x,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=x;assert(r.object==&f->list);if(!mark(f,'N'))return false;*out=2;return true;}
static bool run(F*f){if(!f->camera_mode){MOOriginalClearOps o={.ctx=f,.action_back_buffers=array,.write_float_cell=cell};MOOriginalPlayerClearAllOps p={.clear=&o,.owns_clear_all=own_clear,.array_length=length,.write_attack_hold_timer=timer,.write_attack_force_release=attack,.write_power_force_release=power};return marvel_original_player_clear_back_buffers(&p,&f->actor,&f->clear);}MOOriginalJumpOps o={.ctx=f};MOOriginalPlayerStartStateOps s={.shared=&o};MOOriginalPlayerWaitForLoadOps w={.select=&s,.active_scene=scene};MarvelOriginalCameraTargetOps t={.ctx=f,.owns_camera=own_camera,.get_targets=list,.contains=contains,.add=add,.force_reset_on_single_target=force,.count=count};MOOriginalPlayerCameraTargetOps p={.wait=&w,.camera_target=&t,.owns_add_as_camera_target=own_target,.current_camera=camera,.claim_add_target=claim};return marvel_original_player_add_as_camera_target(&p,&f->actor,&f->target);}
static unsigned tests;
static void check(F f,bool ok,const char*t,unsigned writes,unsigned adds){assert(run(&f)==ok&&!strcmp(f.log,t)&&f.writes==writes&&f.adds==adds);if(ok&&!f.camera_mode)assert(f.hold==0&&f.attack&&f.power);++tests;}
static void fail_each(F f,const char*t){for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i));++tests;}}
int main(void){F f={.length=2,.cells={1,2},.hold=9};const char*t="qBLBWBLBWBLTAP";check(f,true,t,2,0);fail_each(f,t);
 f.length=0;check(f,true,"qBLTAP",0,0);f.length=2;f.mismatch=true;check(f,false,"qBLB",0,0);
 f=(F){.camera_mode=true,.null_camera=true};check(f,true,"QSK",0,0);
 f.null_camera=false;f.duplicate=true;check(f,true,"QSKHoGoCo",0,0);fail_each(f,"QSKHoGoCo");
 f.duplicate=false;const char*c="QSKHoGoCoGoAoFoGoNo";check(f,true,c,0,1);fail_each(f,c);
 f.wrong_target=true;check(f,false,"QSKH",0,0);
 printf("PASS %u shared original Player reset utility host cases\n",tests);return 0;}

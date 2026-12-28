#include "marvel_original_player_reset_cutscene_tail.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MOJumpActor{int token;};struct MOPlayerResetOccurrence{int token;};struct MOCharacterGrabRecoverySetOccurrence{int token;};struct MOPlayerDetectCutsceneOccurrence{int token;};struct MOPlayerCutsceneEnumerator{int token;};struct MOJumpCutscene{unsigned i;};struct MOCameraTargetOccurrence{int token;};struct MOStartScene{int token;};
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct {char trace[160];unsigned n,fail,count,pos,next;int ids[16];MOJumpActor a;MOPlayerResetOccurrence p;MOCharacterGrabRecoverySetOccurrence g;MOPlayerDetectCutsceneOccurrence d;MOPlayerCutsceneEnumerator e;MOJumpCutscene cs[4],*current;MOCameraTargetOccurrence c;MOStartScene scene;bool disposed;} F;
static bool hit(F*f,char ch){assert(f->n<sizeof(f->trace)-1);f->trace[f->n++]=ch;return f->n!=f->fail;}
static Ref ref(F*f,unsigned i){return (Ref){i==0?(void*)&f->scene:(void*)&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
#define A F*f=v;assert(a==&f->a)
static bool ownparent(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p){A;assert(p==&f->p);return hit(f,'P');}
static bool wb(void*v,MOJumpActor*a,MOResetCutsceneBoolField field,bool x){A;assert(!x);char ch=0;switch(field){case MO_RESET_CUTSCENE_HIDDEN:ch='h';break;case MO_CHARACTER_GRAB_RECOVERY:ch='r';break;case MO_RESET_FINISH_CELEBRATION:ch='f';break;case MO_RESET_SHOULD_CELEBRATE:ch='s';break;case MO_RESET_CELEBRATE_WITH_VO:ch='v';break;case MO_RESET_SPECIAL_FREEZE_REQUESTED:ch='q';break;case MO_RESET_SPECIAL_FREEZE_ACTIVE:ch='x';break;case MO_RESET_SPECIAL_FREEZE_CAN_HOLD:ch='y';break;default:assert(0);}return hit(f,ch);}
static bool clearref(void*v,MOJumpActor*a,MOResetCutsceneRefField field){A;assert(field==MO_RESET_GRAB_ABORT_TARGET||field==MO_RESET_SPECIAL_SPARK_FX);return hit(f,field==MO_RESET_GRAB_ABORT_TARGET?'a':'p');}
static bool wf(void*v,MOJumpActor*a,MOResetCutsceneFloatField field,float x){A;assert(x==0.f&&(field==MO_RESET_CLIMB_REPOSITION_DELAY||field==MO_RESET_SPECIAL_FREEZE_TIMER));return hit(f,field==MO_RESET_CLIMB_REPOSITION_DELAY?'t':'z');}
static bool claimg(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p,const MOOriginalCharacterGrabRecoverySetOps*o,const MOCharacterGrabRecoverySetOccurrence**out){A;assert(p==&f->p&&o->ctx==f);*out=&f->g;return hit(f,'j');}
static bool owng(void*v,MOJumpActor*a,const MOCharacterGrabRecoverySetOccurrence*p){A;assert(p==&f->g);return hit(f,'g');}
static bool claimd(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p,const MOOriginalPlayerDetectCutsceneOps*o,const MOPlayerDetectCutsceneOccurrence**out){A;assert(p==&f->p&&o->ctx==f);*out=&f->d;return hit(f,'k');}
static bool ownd(void*v,MOJumpActor*a,const MOPlayerDetectCutsceneOccurrence*p){A;assert(p==&f->d);return hit(f,'O');}
static bool active(void*v,Ref*out){F*f=v;*out=ref(f,0);return hit(f,'S');}
static bool claimcache(void*v,MOJumpActor*a,const MOPlayerDetectCutsceneOccurrence*p,Ref scene,unsigned token,MarvelOriginalSceneCacheRef*out,Ref*h){A;assert(p==&f->d&&eq(scene,ref(f,0))&&token==0x2b000072u);*out=(MarvelOriginalSceneCacheRef){scene,ref(f,1)};*h=ref(f,2);return hit(f,'H');}
static bool owncache(void*v,const MarvelOriginalSceneCacheRef*r){F*f=v;return eq(r->scene,ref(f,0))&&eq(r->dictionary,ref(f,1));}
static bool type(void*v,Ref h,Ref*out){F*f=v;assert(eq(h,ref(f,2)));*out=ref(f,3);return hit(f,'T');}
static bool contains(void*v,Ref d,Ref t,bool*out){F*f=v;assert(eq(d,ref(f,1))&&eq(t,ref(f,3)));*out=true;return hit(f,'C');}
static bool cache(void*v,Ref d,Ref t,Ref*out){F*f=v;assert(eq(d,ref(f,1))&&eq(t,ref(f,3)));*out=ref(f,4);return hit(f,'G');}
static bool updated(void*v,Ref c,bool*out){F*f=v;assert(eq(c,ref(f,4)));*out=true;return hit(f,'U');}
static bool objects(void*v,Ref c,Ref*out){F*f=v;assert(eq(c,ref(f,4)));*out=ref(f,5);return hit(f,'L');}
static bool begin(void*v,Ref list,MOPlayerCutsceneEnumerator**out){F*f=v;assert(eq(list,ref(f,5)));*out=&f->e;return hit(f,'E');}
static bool move(void*v,MOPlayerCutsceneEnumerator*e,bool*out){F*f=v;assert(e==&f->e);*out=f->next<f->count;f->pos=f->next++;return hit(f,'M');}
static bool current(void*v,MOPlayerCutsceneEnumerator*e,Ref*out){F*f=v;assert(e==&f->e&&f->pos<4);*out=ref(f,6+f->pos);return hit(f,'I');}
static bool cast(void*v,Ref r,MOJumpCutscene**out){F*f=v;assert(eq(r,ref(f,6+f->pos)));f->cs[f->pos].i=f->pos;*out=&f->cs[f->pos];return hit(f,'X');}
static bool gameobj(void*v,MOJumpCutscene*c,Ref*out){F*f=v;assert(c==&f->cs[f->pos]);*out=ref(f,10+f->pos);return hit(f,'B');}
static bool objactive(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,10+f->pos)));*out=f->pos>=1;return hit(f,'A');}
static bool playing(void*v,MOJumpCutscene*c,bool*out){F*f=v;assert(c==&f->cs[f->pos]);*out=f->pos>=2;return hit(f,'P');}
static bool canlock(void*v,MOJumpCutscene*c,bool*out){F*f=v;assert(c==&f->cs[f->pos]);*out=f->pos>=3;return hit(f,'C');}
static bool store(void*v,MOJumpActor*a,MOJumpCutscene*c){A;if(c)assert(c==&f->cs[3]&&!f->disposed);else assert(f->disposed);if(!hit(f,c?'W':'w'))return false;f->current=c;return true;}
static bool dispose(void*v,MOPlayerCutsceneEnumerator*e){F*f=v;assert(e==&f->e&&!f->disposed);if(!hit(f,'D'))return false;f->disposed=true;return true;}
static bool claimcam(void*v,MOJumpActor*a,const MOPlayerResetOccurrence*p,const MOOriginalPlayerCameraTargetOps*o,const MOCameraTargetOccurrence**out){A;assert(p==&f->p&&o->wait->select->shared->ctx==f);*out=&f->c;return hit(f,'c');}
static bool owncam(void*v,MOJumpActor*a,const MOCameraTargetOccurrence*p){A;assert(p==&f->c);return hit(f,'o');}
static bool camscene(void*v,MOStartScene**out){F*f=v;*out=&f->scene;return hit(f,'S');}
static bool getcam(void*v,MOStartScene*s,Ref*out){F*f=v;assert(s==&f->scene);*out=(Ref){0};return hit(f,'K');}
#undef A
static bool run(F*f){MarvelOriginalSceneTypeCacheOps co={.ctx=f,.owns=owncache,.type_from_handle=type,.contains_type=contains,.get_cache=cache,.get_updated=updated,.get_cache_objects=objects};MOOriginalPlayerDetectCutsceneOps d={f,&co,ownd,active,claimcache,begin,move,current,cast,gameobj,objactive,playing,canlock,store,dispose};MOOriginalCharacterGrabRecoverySetOps b={f,owng,wb};MOOriginalJumpOps shared={.ctx=f};MOOriginalPlayerStartStateOps ss={.shared=&shared};MOOriginalPlayerWaitForLoadOps wait={.select=&ss,.active_scene=camscene};MOOriginalPlayerCameraTargetOps cam={.wait=&wait,.owns_add_as_camera_target=owncam,.current_camera=getcam};MOOriginalPlayerResetCutsceneTailOps o={f,&b,&d,&cam,ownparent,clearref,wf,claimg,claimd,claimcam};return mo_original_player_reset_cutscene_tail(&o,&f->a,&f->p);}
int main(void){const char*found="PhajgrtkOSHTCGULEMIXBAMIXBAPMIXBAPCMIXBAPCWDfsvpqxyzcoSK";F f={.count=4};assert(run(&f)&&!strcmp(f.trace,found)&&f.disposed&&f.current==&f.cs[3]);const size_t begin_at=(size_t)(strchr(found,'E')-found)+1,dispose_at=(size_t)(strchr(found,'D')-found)+1;
 for(unsigned i=1;i<=strlen(found);i++){f=(F){.count=4,.fail=i};assert(!run(&f)&&!strncmp(f.trace,found,i));if(i>begin_at&&i<dispose_at)assert(f.n==i+1&&f.trace[i]=='D'&&f.disposed);else assert(f.n==i);}
 f=(F){.count=3};f.current=&f.cs[3];assert(run(&f)&&!strcmp(f.trace,"PhajgrtkOSHTCGULEMIXBAMIXBAPMIXBAPCMDwfsvpqxyzcoSK")&&f.disposed&&!f.current);
 f=(F){.count=0};f.current=&f.cs[3];assert(run(&f)&&!strcmp(f.trace,"PhajgrtkOSHTCGULEMDwfsvpqxyzcoSK")&&f.disposed&&!f.current);
 f=(F){.count=4,.fail=(unsigned)dispose_at};assert(!run(&f)&&!f.disposed&&f.current==&f.cs[3]);printf("PASS %zu original Player.Reset cutscene logical tail and direct typed child compositions; abstract only\n",strlen(found)+4);return 0;}

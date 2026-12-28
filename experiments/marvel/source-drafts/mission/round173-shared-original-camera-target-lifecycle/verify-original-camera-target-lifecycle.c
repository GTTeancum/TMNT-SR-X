#include "marvel_original_camera_target_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[16];bool own,duplicate,force,forced,disable,scene_mode,changed_count;
 unsigned count_reads,used,failed,updates,position_reads,resolution_reads;int32_t count;
 float dx,dy;char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns_camera(void *v,Ref a){F *f=v;return f->own&&eq(a,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool targets(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,0)));*out=ref(f,1);return ev(f,'T');}
static bool contains(void *v,Ref l,Ref a,bool *out){F *f=v;assert(eq(l,ref(f,1))&&eq(a,ref(f,2)));*out=f->duplicate;return ev(f,'C');}
static bool add(void *v,Ref l,Ref a){F *f=v;assert(eq(l,ref(f,1))&&eq(a,ref(f,2)));return ev(f,'A');}
static bool remove_entry(void *v,Ref l,Ref a,bool *out){F *f=v;assert(eq(l,ref(f,1))&&eq(a,ref(f,2)));*out=false;return ev(f,'R');}
static bool force(void *v,Ref a,bool *out){F *f=v;assert(eq(a,ref(f,0)));*out=f->force;return ev(f,'F');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,1)));*out=f->changed_count&&f->count_reads?2:f->count;++f->count_reads;return ev(f,'N');}
static bool spawn(void *v,MarvelOriginalScreenVec3 *out){F *f=v;*out=(MarvelOriginalScreenVec3){f->forced?1:0,0,0};return ev(f,'P');}
static bool zero(void *v,MarvelOriginalScreenVec3 *out){F *f=v;*out=(MarvelOriginalScreenVec3){0};return ev(f,'Z');}
static bool unequal(void *v,MarvelOriginalScreenVec3 a,MarvelOriginalScreenVec3 b,bool *out){F *f=v;assert(a.x==(f->forced?1:0)&&b.x==0);*out=f->forced;return ev(f,'Q');}
static bool reset(void *v,Ref a,bool value){F *f=v;assert(eq(a,ref(f,0))&&value);return ev(f,'S');}
static bool update(void *v,Ref a,float delta){F *f=v;assert(eq(a,ref(f,0))&&delta==0);if(!ev(f,'U'))return false;++f->updates;return true;}
static bool pos(void *v,Ref a,MarvelOriginalScreenVec3 *out){F *f=v;bool target=f->position_reads%2==0;assert(eq(a,ref(f,target?2:0)));++f->position_reads;*out=(MarvelOriginalScreenVec3){target?f->dx:0,target?f->dy:0,0};return ev(f,'p');}
static bool settings(void *v,Ref *out){F *f=v;*out=ref(f,3);return ev(f,'E');}
static bool resolution(void *v,Ref s,MarvelOriginalScreenVec2 *out){F *f=v;assert(eq(s,ref(f,3)));++f->resolution_reads;*out=(MarvelOriginalScreenVec2){10,20};return ev(f,'G');}
static bool disable(void *v,Ref a,bool *out){F *f=v;assert(eq(a,ref(f,0)));*out=f->disable;return ev(f,'D');}
static bool adjust(void *v,Ref s,bool b){F *f=v;assert(eq(s,ref(f,0))&&b);return ev(f,'J');}
static MarvelOriginalCameraTargetOps ops(F *f){return (MarvelOriginalCameraTargetOps){f,owns_camera,targets,contains,add,remove_entry,force,count,spawn,zero,unequal,reset,update,pos,settings,resolution,disable};}
static MarvelOriginalSceneCameraListOps scene_ops(F *f){return (MarvelOriginalSceneCameraListOps){f,owns_camera,targets,contains,add,remove_entry,adjust};}
static unsigned run(F base,const char *trace,unsigned updates)
{
 F f=base;MarvelOriginalCameraTargetOps o=ops(&f);
 assert(marvel_original_camera_add_target(ref(&f,0),&o,ref(&f,2))==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace)&&f.updates==updates);unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=ops(&t);
 assert(marvel_original_camera_add_target(ref(&t,0),&o,ref(&t,2))==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strncmp(t.trace,trace,i)&&t.used==i);++passed;}
 return passed;
}
int main(void)
{
 unsigned passed=0;
 passed+=run((F){.own=true,.duplicate=true},"TC",0);
 passed+=run((F){.own=true,.count=2,.force=true},"TCTAFTNTN",0);
 passed+=run((F){.own=true,.count=1,.force=true,.forced=true,.dx=11},"TCTAFTNPZQSUTNppEGDSU",2);
 passed+=run((F){.own=true,.count=1,.force=true,.forced=true,.changed_count=true},"TCTAFTNPZQSUTN",1);
 passed+=run((F){.own=true,.count=1,.dx=10,.dy=20},"TCTAFTNppEGppEG",0);
 passed+=run((F){.own=true,.count=1,.dx=NAN,.dy=21,.disable=true},"TCTAFTNppEGppEGD",0);
 passed+=run((F){.own=true,.count=1,.dx=-11},"TCTAFTNppEGDSU",1);
 F f={.own=true};MarvelOriginalCameraTargetOps o=ops(&f);
 assert(marvel_original_camera_add_target(ref(&f,0),&o,(Ref){0})==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.used);++passed;
 assert(marvel_original_camera_remove_target(ref(&f,0),&o,(Ref){0})==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.used);++passed;
 assert(marvel_original_camera_remove_target(ref(&f,0),&o,ref(&f,2))==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"TR"));++passed;
 f=(F){.own=true,.duplicate=true};MarvelOriginalSceneCameraListOps s=scene_ops(&f);
 assert(marvel_original_scene_add_or_remove_camera(ref(&f,0),&s,ref(&f,2),true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"TCJ"));++passed;
 f=(F){.own=true};s=scene_ops(&f);
 assert(marvel_original_scene_add_or_remove_camera(ref(&f,0),&s,ref(&f,2),true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"TCTAJ"));++passed;
 f=(F){.own=true};s=scene_ops(&f);
 assert(marvel_original_scene_add_or_remove_camera(ref(&f,0),&s,ref(&f,2),false)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"TRJ"));++passed;
 printf("PASS %u original shared camera-target lifecycle cases\n",passed);return 0;
}

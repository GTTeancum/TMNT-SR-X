#include "marvel_original_camera_boundary_clamp.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[24];bool own,no_scene,lock,no_playfield,small;
 unsigned used,failed,active_reads,field_reads,offset_reads,max_reads;
 int32_t cheat;char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool cheats(void *v,Ref *out){F *f=v;*out=ref(f,1);return ev(f,'C');}
static bool cheat(void *v,Ref c,int32_t id,int32_t *out){F *f=v;assert(eq(c,ref(f,1))&&id==7);*out=f->cheat;return ev(f,'c');}
static bool active(void *v,Ref *out){F *f=v;*out=f->no_scene?(Ref){0}:ref(f,2+f->active_reads);++f->active_reads;return ev(f,'A');}
static bool locked(void *v,Ref s,bool *out){F *f=v;assert(eq(s,ref(f,3)));*out=f->lock;return ev(f,'L');}
static bool field(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,f->field_reads?7:4)));*out=f->no_playfield?(Ref){0}:ref(f,9+f->field_reads++);return ev(f,'P');}
static bool size(void *v,Ref c,MarvelOriginalScreenVec2 *out){F *f=v;assert(owns(f,c));*out=(MarvelOriginalScreenVec2){100,80};return ev(f,'S');}
static bool zoom(void *v,Ref c,float *out){F *f=v;assert(owns(f,c));*out=2;return ev(f,'Z');}
static bool div(void *v,MarvelOriginalScreenVec2 x,float z,MarvelOriginalScreenVec2 *out){F *f=v;assert(x.x==100&&x.y==80&&z==2);*out=(MarvelOriginalScreenVec2){x.x/z,x.y/z};return ev(f,'D');}
static bool offset(void *v,Ref s,MarvelOriginalScreenVec2 *out){F *f=v;assert(eq(s,ref(f,5+f->offset_reads)));*out=f->offset_reads++?(MarvelOriginalScreenVec2){99,3}:(MarvelOriginalScreenVec2){2,99};return ev(f,'O');}
static bool collision(void *v,Ref p,Ref *out){F *f=v;assert(eq(p,ref(f,10)));*out=ref(f,11);return ev(f,'K');}
static bool tile_size(void *v,Ref c,MarvelOriginalScreenVec2 *out){F *f=v;assert(eq(c,ref(f,11)));*out=f->small?(MarvelOriginalScreenVec2){10,5}:(MarvelOriginalScreenVec2){50,40};return ev(f,'T');}
static bool tile_scale(void *v,Ref c,int32_t *out){F *f=v;assert(eq(c,ref(f,11)));*out=2;return ev(f,'t');}
static bool mul(void *v,MarvelOriginalScreenVec2 x,float s,MarvelOriginalScreenVec2 *out){F *f=v;assert(s==2);*out=(MarvelOriginalScreenVec2){x.x*s,x.y*s};return ev(f,'M');}
static bool max_s(void *v,float a,float b,float *out){F *f=v;assert(a==0);assert(b==(f->small?(f->max_reads?-24:-26):(f->max_reads?46:54)));++f->max_reads;*out=fmaxf(a,b);return ev(f,'X');}
static MarvelOriginalCameraBoundaryOps ops(F *f){return (MarvelOriginalCameraBoundaryOps){f,owns,cheats,cheat,active,locked,field,size,zoom,div,offset,collision,tile_size,tile_scale,mul,max_s};}
static unsigned run(F base,const char *trace,MarvelOriginalScreenVec3 expected)
{
 F f=base;MarvelOriginalCameraBoundaryOps o=ops(&f);MarvelOriginalScreenVec3 inp={100,-10,77},old={1,2,3},out={0};
 assert(marvel_original_camera_clamp_position_base(ref(&f,0),&o,inp,old,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&out.x==expected.x&&out.y==expected.y&&out.z==expected.z&&!strcmp(f.trace,trace));unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
  F t=base;t.failed=i;o=ops(&t);out=old;
  assert(marvel_original_camera_clamp_position_base(ref(&t,0),&o,inp,old,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out.x==1&&out.y==2&&out.z==3&&t.used==i&&!strncmp(t.trace,trace,i));++passed;
 }
 return passed;
}
int main(void){
 unsigned passed=0;MarvelOriginalScreenVec3 inp={100,-10,77};
 passed+=run((F){.own=true,.cheat=4},"Cc",inp);
 passed+=run((F){.own=true,.no_scene=true},"CcA",inp);
 passed+=run((F){.own=true},"CcAAL",inp);
 passed+=run((F){.own=true,.lock=true,.no_playfield=true},"CcAALAP",inp);
 passed+=run((F){.own=true,.lock=true},"CcAALAPSZDAOAOAPKTtMXX",(MarvelOriginalScreenVec3){54,0,0});
 passed+=run((F){.own=true,.lock=true,.small=true},"CcAALAPSZDAOAOAPKTtMXX",(MarvelOriginalScreenVec3){0,0,0});
 assert(marvel_source_paris_clamp_single(8,5,2)==5);++passed;
 assert(marvel_source_paris_clamp_single(-2,0,10)==0);++passed;
 assert(marvel_source_paris_clamp_single(11,0,10)==10);++passed;
 assert(isnan(marvel_source_paris_clamp_single(NAN,0,10)));++passed;
 assert(marvel_source_paris_clamp_single(3,0,NAN)==3);++passed;
 printf("PASS %u shared original camera clamp cases\n",passed);return 0;
}

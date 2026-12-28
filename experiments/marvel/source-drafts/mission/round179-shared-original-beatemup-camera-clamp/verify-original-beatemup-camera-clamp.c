#include "marvel_original_beatemup_camera_clamp.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[24];bool own,no_block,cutscene,takeover,second_cutscene_null;
 unsigned used,failed,block_reads,cutscene_reads,active_reads;
 MarvelOriginalCameraBoundaryOps base;char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool block(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=f->no_block?(Ref){0}:ref(f,1+f->block_reads);++f->block_reads;return ev(f,'B');}
static bool cutscene(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=f->cutscene&&!(f->second_cutscene_null&&f->cutscene_reads)?ref(f,3+f->cutscene_reads):(Ref){0};++f->cutscene_reads;return ev(f,'C');}
static bool takeover(void *v,Ref c,bool *out){F *f=v;assert(eq(c,ref(f,4)));*out=f->takeover;return ev(f,'T');}
static bool size(void *v,Ref c,MarvelOriginalScreenVec2 *out){F *f=v;assert(owns(v,c));*out=(MarvelOriginalScreenVec2){100,80};return ev(f,'S');}
static bool zoom(void *v,Ref c,float *out){F *f=v;assert(owns(v,c));*out=2;return ev(f,'Z');}
static bool divide(void *v,MarvelOriginalScreenVec2 x,float q,MarvelOriginalScreenVec2 *out){F *f=v;assert(x.x==100&&x.y==80&&q==2);*out=(MarvelOriginalScreenVec2){50,40};return ev(f,'D');}
static bool active(void *v,Ref *out){F *f=v;*out=ref(f,5+f->active_reads++);return ev(f,'A');}
static bool offset(void *v,Ref s,MarvelOriginalScreenVec2 *out){F *f=v;assert(eq(s,ref(f,4+f->active_reads)));*out=f->active_reads==1?(MarvelOriginalScreenVec2){5,99}:(MarvelOriginalScreenVec2){99,5};return ev(f,'O');}
static bool zone(void *v,Ref b,MarvelOriginalScreenRect *out){F *f=v;assert(eq(b,ref(f,2)));*out=(MarvelOriginalScreenRect){10,20,100,120};return ev(f,'W');}
static bool edge(void *v,MarvelOriginalScreenRect r,MarvelOriginalCameraZoneEdge e,int32_t *out){F *f=v;assert(r.x==10&&r.y==20&&r.width==100&&r.height==120);switch(e){case MARVEL_ORIGINAL_ZONE_LEFT:*out=10;break;case MARVEL_ORIGINAL_ZONE_RIGHT:*out=110;break;case MARVEL_ORIGINAL_ZONE_TOP:*out=20;break;case MARVEL_ORIGINAL_ZONE_BOTTOM:*out=140;break;}return ev(f,(char)('l'+e));}
static bool cheats(void *v,Ref *out){F *f=v;*out=ref(f,10);return ev(f,'H');}
static bool cheat(void *v,Ref c,int32_t k,int32_t *out){F *f=v;assert(eq(c,ref(f,10))&&k==7);*out=4;return ev(f,'h');}
static bool bind(void *v,Ref c,const MarvelOriginalCameraBoundaryOps **out){F *f=v;assert(owns(v,c));*out=&f->base;return true;}
static MarvelOriginalBeatEmUpClampOps ops(F *f){f->base=(MarvelOriginalCameraBoundaryOps){.ctx=f,.owns_camera=owns,.get_cheat_manager=cheats,.get_cheat_value=cheat};return (MarvelOriginalBeatEmUpClampOps){f,owns,block,cutscene,takeover,size,zoom,divide,active,offset,zone,edge,bind};}
static unsigned run(F base,MarvelOriginalScreenVec3 req,MarvelOriginalScreenVec3 expected,const char *trace)
{
 F f=base;MarvelOriginalBeatEmUpClampOps o=ops(&f);MarvelOriginalScreenVec3 prev={30,40,999},out={0};
 assert(marvel_original_beatemup_camera_clamp_position(ref(&f,0),&o,req,prev,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&
 (out.x==expected.x||(isnan(out.x)&&isnan(expected.x)))&&out.y==expected.y&&out.z==expected.z&&!strcmp(f.trace,trace));unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=ops(&t);out=prev;
 assert(marvel_original_beatemup_camera_clamp_position(ref(&t,0),&o,req,prev,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out.x==30&&out.y==40&&out.z==999&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;MarvelOriginalScreenVec3 req={1,200,7};
 passed+=run((F){.own=true,.no_block=true},req,req,"BHh");
 passed+=run((F){.own=true,.cutscene=true,.takeover=true},req,req,"BCCTHh");
 passed+=run((F){.own=true},req,(MarvelOriginalScreenVec3){30,40,7},"BCSZDAOAOBWloHh");
 passed+=run((F){.own=true,.cutscene=true},(MarvelOriginalScreenVec3){100,0,7},(MarvelOriginalScreenVec3){30,40,7},"BCCTSZDAOAOBWmnHh");
 passed+=run((F){.own=true},(MarvelOriginalScreenVec3){20,50,7},(MarvelOriginalScreenVec3){20,50,7},"BCSZDAOAOBWloHh");
 passed+=run((F){.own=true},(MarvelOriginalScreenVec3){30,40,7},(MarvelOriginalScreenVec3){30,40,7},"BCSZDAOAOBWHh");
 passed+=run((F){.own=true},(MarvelOriginalScreenVec3){NAN,40,7},(MarvelOriginalScreenVec3){NAN,40,7},"BCSZDAOAOBWHh");
 F f={.own=true,.cutscene=true,.second_cutscene_null=true};MarvelOriginalBeatEmUpClampOps o=ops(&f);MarvelOriginalScreenVec3 prev={30,40,999},out=prev;
 assert(marvel_original_beatemup_camera_clamp_position(ref(&f,0),&o,req,prev,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out.z==999&&!strcmp(f.trace,"BCC"));++passed;
 printf("PASS %u shared original BeatEmUp camera clamp cases\n",passed);return 0;
}

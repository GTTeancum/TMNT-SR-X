#include "marvel_original_camera_active_position.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[20];bool own,active,contains,duplicate_second,no_scene,force,disable;
 unsigned used,failed,scene_reads,position_reads,res_reads,force_stores,adjust_stores;
 float dx,dy;MarvelOriginalScreenVec3 requested,stored;
 MarvelOriginalSceneCameraListOps list_ops;char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref a){F *f=v;return f->own&&eq(a,ref(f,0));}
static bool scene_owns(void *v,Ref s){F *f=v;return f->own&&eq(s,ref(f,2));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool base_active(void *v,Ref c,bool a){F *f=v;assert(owns(v,c)&&a==f->active);return ev(f,'B');}
static bool active_scene(void *v,Ref *out){F *f=v;*out=f->no_scene?(Ref){0}:ref(f,1+f->scene_reads);++f->scene_reads;return ev(f,'S');}
static bool cameras(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,1))||eq(s,ref(f,2)));*out=ref(f,eq(s,ref(f,1))?3:4);return ev(f,'C');}
static bool contains(void *v,Ref l,Ref c,bool *out){F *f=v;assert(eq(c,ref(f,0)));if(eq(l,ref(f,3)))*out=f->contains;else{assert(eq(l,ref(f,4)));*out=f->duplicate_second;}return ev(f,'K');}
static bool add(void *v,Ref l,Ref c){F *f=v;assert(eq(l,ref(f,4))&&eq(c,ref(f,0)));return ev(f,'A');}
static bool remove_camera(void *v,Ref l,Ref c,bool *out){F *f=v;assert(eq(l,ref(f,4))&&eq(c,ref(f,0)));*out=false;return ev(f,'R');}
static bool adjust(void *v,Ref s,bool b){F *f=v;assert(eq(s,ref(f,2))&&b);if(!ev(f,'J'))return false;++f->adjust_stores;return true;}
static bool targets(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=ref(f,5);return ev(f,'T');}
static bool clear(void *v,Ref l){F *f=v;assert(eq(l,ref(f,5)));return ev(f,'L');}
static bool bind(void *v,Ref s,const MarvelOriginalSceneCameraListOps **out){F *f=v;assert(eq(s,ref(f,2)));*out=&f->list_ops;return true;}
static MarvelOriginalCameraActiveOps active_ops(F *f){f->list_ops=(MarvelOriginalSceneCameraListOps){f,scene_owns,cameras,contains,add,remove_camera,adjust};return (MarvelOriginalCameraActiveOps){f,owns,base_active,active_scene,cameras,contains,targets,clear,bind};}
static bool position(void *v,Ref c,MarvelOriginalScreenVec3 *out){F *f=v;assert(owns(v,c));*out=f->position_reads++?(MarvelOriginalScreenVec3){10+f->dx,20+f->dy,99}:(MarvelOriginalScreenVec3){10,20,30};return ev(f,'P');}
static bool settings(void *v,Ref *out){F *f=v;*out=ref(f,6+f->res_reads);return ev(f,'E');}
static bool res(void *v,Ref e,MarvelOriginalScreenVec2 *out){F *f=v;assert(eq(e,ref(f,6+f->res_reads)));++f->res_reads;*out=(MarvelOriginalScreenVec2){20,40};return ev(f,'G');}
static bool disable(void *v,Ref c,bool *out){F *f=v;assert(owns(v,c));*out=f->disable;return ev(f,'D');}
static bool set_force(void *v,Ref c,bool b){F *f=v;assert(owns(v,c)&&b==!f->disable);if(!ev(f,'F'))return false;f->force=b;++f->force_stores;return true;}
static bool get_force(void *v,Ref c,bool *out){F *f=v;assert(owns(v,c));*out=f->force;return ev(f,'f');}
static bool clamp(void *v,Ref c,MarvelOriginalScreenVec3 a,MarvelOriginalScreenVec3 b,MarvelOriginalScreenVec3 *out)
{F *f=v;assert(owns(v,c)&&a.x==100&&a.y==200&&a.z==300);if(f->force)assert(b.x==100&&b.y==200&&b.z==300);else assert(b.x==10&&b.y==20&&b.z==30);*out=(MarvelOriginalScreenVec3){1,2,3};return ev(f,'Q');}
static bool set_position(void *v,Ref c,MarvelOriginalScreenVec3 p){F *f=v;assert(owns(v,c)&&p.x==1&&p.y==2&&p.z==3);if(!ev(f,'W'))return false;f->stored=p;return true;}
static MarvelOriginalCameraPositionOps pos_ops(F *f){return (MarvelOriginalCameraPositionOps){f,owns,position,settings,res,disable,set_force,get_force,clamp,set_position};}
static unsigned run_active(F base,const char *trace,unsigned adjusts)
{
 F f=base;MarvelOriginalCameraActiveOps o=active_ops(&f);assert(marvel_original_camera_set_active(ref(&f,0),&o,f.active)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace)&&f.adjust_stores==adjusts);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=active_ops(&t);assert(marvel_original_camera_set_active(ref(&t,0),&o,t.active)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
static unsigned run_pos(F base,const char *trace,unsigned stores)
{
 F f=base;MarvelOriginalCameraPositionOps o=pos_ops(&f);MarvelOriginalScreenVec3 req={100,200,300};
 assert(marvel_original_camera_set_position(ref(&f,0),&o,req)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace)&&f.force_stores==stores&&f.stored.x==1);unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=pos_ops(&t);assert(marvel_original_camera_set_position(ref(&t,0),&o,req)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run_active((F){.own=true,.active=true,.contains=true},"BSCK",0);
 passed+=run_active((F){.own=true,.active=true},"BSCKSCKCAJ",1);
 passed+=run_active((F){.own=true,.active=true,.duplicate_second=true},"BSCKSCKJ",1);
 passed+=run_active((F){.own=true,.no_scene=true},"BTLS",0);
 passed+=run_active((F){.own=true},"BTLSSCRJ",1);
 passed+=run_pos((F){.own=true},"PPEGPEGfQW",0);
 passed+=run_pos((F){.own=true,.dx=-11},"PPEGDFfQW",1);
 passed+=run_pos((F){.own=true,.dy=21,.force=true,.disable=true},"PPEGPEGDFfQW",1);
 passed+=run_pos((F){.own=true,.dx=10,.dy=20,.force=true},"PPEGPEGfQW",0);
 passed+=run_pos((F){.own=true,.dx=NAN,.dy=NAN},"PPEGPEGfQW",0);
 printf("PASS %u original shared camera active/position cases\n",passed);return 0;
}

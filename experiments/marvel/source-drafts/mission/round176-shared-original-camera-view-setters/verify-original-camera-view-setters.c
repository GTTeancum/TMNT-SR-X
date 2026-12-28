#include "marvel_original_camera_view_setters.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F{
 int ids[16];bool own,editor,adjust,rerequest,bad_scale;
 unsigned used,failed,stored,zoom_stores,size_stores,adjust_stores;
 float zoom;MarvelOriginalScreenRect local,committed;float min_depth,max_depth;
 MarvelOriginalSceneUpdateCameraOps update;
 MarvelOriginalSceneCameraAdjustRef adjusted;
 char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns_camera(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool owns_scene(void *v,Ref s){F *f=v;return f->own&&eq(s,ref(f,5));}
static bool owns_adjust(void *v,const MarvelOriginalSceneCameraAdjustRef *r){F *f=v;return owns_scene(f,r->scene)&&r->adjust_backing==f->adjusted.adjust_backing;}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool manager(void *v,Ref *out){F *f=v;*out=ref(f,1);return ev(f,'M');}
static bool editor(void *v,Ref m,bool *out){F *f=v;assert(eq(m,ref(f,1)));*out=f->editor;return ev(f,'E');}
static bool store_zoom(void *v,Ref c,float z){F *f=v;assert(eq(c,ref(f,0)));if(!ev(f,'Z'))return false;f->zoom=z;++f->zoom_stores;return true;}
static bool renderer(void *v,Ref *out){F *f=v;*out=ref(f,2);return ev(f,'R');}
static bool scale(void *v,Ref r,float *out){F *f=v;assert(eq(r,ref(f,2)));*out=f->bad_scale?INFINITY:1.5f;return ev(f,'S');}
static bool view(void *v,Ref c,Ref *out){F *f=v;assert(eq(c,ref(f,0)));*out=ref(f,3);return ev(f,'V');}
static bool sx(void *v,Ref a,int32_t x){F *f=v;assert(eq(a,ref(f,3)));if(!ev(f,'x'))return false;f->local.x=x;return true;}
static bool sy(void *v,Ref a,int32_t x){F *f=v;assert(eq(a,ref(f,3)));if(!ev(f,'y'))return false;f->local.y=x;return true;}
static bool sw(void *v,Ref a,int32_t x){F *f=v;assert(eq(a,ref(f,3)));if(!ev(f,'w'))return false;f->local.width=x;return true;}
static bool sh(void *v,Ref a,int32_t x){F *f=v;assert(eq(a,ref(f,3)));if(!ev(f,'h'))return false;f->local.height=x;return true;}
static bool store_view(void *v,Ref c,Ref a){F *f=v;assert(eq(c,ref(f,0))&&eq(a,ref(f,3))&&f->min_depth==0.25f&&f->max_depth==0.75f);if(!ev(f,'v'))return false;f->committed=f->local;++f->stored;return true;}
static bool size(void *v,Ref c,MarvelOriginalScreenVec2 s){F *f=v;assert(eq(c,ref(f,0))&&s.x==7&&s.y==9);if(!ev(f,'s'))return false;++f->size_stores;return true;}
static bool get_adjust(void *v,const MarvelOriginalSceneCameraAdjustRef *r,bool *out){F *f=v;assert(owns_adjust(f,r));*out=f->adjust;return ev(f,'A');}
static bool set_adjust(void *v,const MarvelOriginalSceneCameraAdjustRef *r,bool value){F *f=v;assert(owns_adjust(f,r)&&!value);if(!ev(f,'a'))return false;f->adjust=false;++f->adjust_stores;return true;}
static bool bind(void *v,Ref s,const MarvelOriginalSceneUpdateCameraOps **out){F *f=v;assert(owns_scene(v,s)&&!f->adjust);*out=&f->update;return true;}
static bool zero(void *v,MarvelOriginalScreenVec2 *out){F *f=v;assert(!f->adjust);*out=(MarvelOriginalScreenVec2){0};return ev(f,'0');}
static bool cameras(void *v,Ref s,Ref *out){F *f=v;assert(owns_scene(v,s));*out=ref(f,6);return ev(f,'C');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,6)));*out=0;return ev(f,'N');}
static bool screen(void *v,Ref r,MarvelOriginalScreenVec2 *out){F *f=v;assert(eq(r,ref(f,2)));*out=(MarvelOriginalScreenVec2){640,480};if(!ev(f,'B'))return false;if(f->rerequest)f->adjust=true;return true;}
static MarvelOriginalCameraViewOps view_ops(F *f){return (MarvelOriginalCameraViewOps){f,owns_camera,manager,editor,store_zoom,renderer,scale,view,sx,sy,sw,sh,store_view,size};}
static MarvelOriginalSceneCameraAdjustOps adjust_ops(F *f){f->adjusted=(MarvelOriginalSceneCameraAdjustRef){ref(f,5),&f->ids[7]};f->update=(MarvelOriginalSceneUpdateCameraOps){.ctx=f,.owns_scene=owns_scene,.get_vector2_zero=zero,.get_cameras=cameras,.get_count=count,.get_renderer=renderer,.get_screen_size=screen};return (MarvelOriginalSceneCameraAdjustOps){f,owns_adjust,get_adjust,set_adjust,bind};}
static unsigned adjust_run(F base,const char *trace)
{
 F f=base;MarvelOriginalSceneCameraAdjustOps o=adjust_ops(&f);
 assert(marvel_original_scene_adjust_cameras_if_requested(&f.adjusted,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace)&&f.adjust==f.rerequest&&f.adjust_stores==(base.adjust?1u:0u));
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=adjust_ops(&t);
 assert(marvel_original_scene_adjust_cameras_if_requested(&t.adjusted,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
int main(void)
{
 unsigned passed=0;
 for(unsigned i=0;i<2;++i){
 F f={.own=true,.editor=i};MarvelOriginalCameraViewOps o=view_ops(&f);
 assert(marvel_original_camera_set_zoom(ref(&f,0),&o,0.5f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.zoom==(i?0.5f:1.0f)&&!strcmp(f.trace,"MEZ"));++passed;
 for(unsigned k=1;k<=3;k++){F t={.own=true,.editor=i,.failed=k};o=view_ops(&t);
 assert(marvel_original_camera_set_zoom(ref(&t,0),&o,0.5f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==k&&!strncmp(t.trace,"MEZ",k)&&!t.zoom_stores);++passed;}
 }
 MarvelOriginalScreenRect rect={-3,5,7,9};
 F f={.own=true,.min_depth=.25f,.max_depth=.75f};MarvelOriginalCameraViewOps o=view_ops(&f);
 assert(marvel_original_camera_set_render_view(ref(&f,0),&o,rect)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"RSVxywhvs")&&f.committed.x==-4&&f.committed.y==7&&f.committed.width==10&&f.committed.height==13&&f.size_stores==1);++passed;
 for(unsigned i=1;i<=f.used;++i){F t={.own=true,.min_depth=.25f,.max_depth=.75f,.failed=i};o=view_ops(&t);
 assert(marvel_original_camera_set_render_view(ref(&t,0),&o,rect)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==i&&!strncmp(t.trace,"RSVxywhvs",i));++passed;}
 f=(F){.own=true,.bad_scale=true};o=view_ops(&f);
 assert(marvel_original_camera_set_render_view(ref(&f,0),&o,rect)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.trace,"RSV")&&!f.stored);++passed;
 passed+=adjust_run((F){.own=true},"A");
 passed+=adjust_run((F){.own=true,.adjust=true},"Aa0CNRBCNCN");
 passed+=adjust_run((F){.own=true,.adjust=true,.rerequest=true},"Aa0CNRBCNCN");
 printf("PASS %u shared original camera setters/adjust cases\n",passed);return 0;
}

#include "marvel_original_scene_screen_visibility.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[32];MarvelOriginalCameraZoneOps zone;
 bool own,miss,bad_zoom,bad_position;
 unsigned n,pos,used,failed,active_reads,position_reads,size_reads,zoom_reads,intersections;
 char trace[160];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v){return ((F*)v)->own;}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool active(void *v,Ref *out){F *f=v;*out=ref(f,f->active_reads%2);++f->active_reads;return ev(f,'A');}
static bool cameras(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,(f->active_reads-1)%2)));*out=ref(f,2+(f->active_reads-1)%2);return ev(f,'C');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,2)));*out=f->n;return ev(f,'N');}
static bool item(void *v,Ref l,int32_t i,Ref *out){F *f=v;assert(eq(l,ref(f,3))&&i>=0&&(unsigned)i<f->n);f->pos=i;f->position_reads=f->size_reads=f->zoom_reads=0;*out=i==0?(Ref){0}:ref(f,4+i);return ev(f,'I');}
static bool force(void *v,Ref c,bool *out){F *f=v;assert(eq(c,ref(f,4+f->pos)));*out=f->pos==1;return ev(f,'F');}
static bool owns_camera(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,4+f->pos));}
static bool position(void *v,Ref c,MarvelOriginalScreenVec3 *out){F *f=v;assert(owns_camera(f,c));*out=f->position_reads++?(MarvelOriginalScreenVec3){0,5.9f,0}:(MarvelOriginalScreenVec3){f->bad_position?NAN:-3.9f,99,0};return ev(f,'P');}
static bool size(void *v,Ref c,MarvelOriginalScreenVec2 *out){F *f=v;assert(owns_camera(f,c));*out=f->size_reads++?(MarvelOriginalScreenVec2){99,15.4f}:(MarvelOriginalScreenVec2){21.9f,99};return ev(f,'S');}
static bool zoom(void *v,Ref c,float *out){F *f=v;assert(owns_camera(f,c));*out=f->zoom_reads++?0.5f:(f->bad_zoom?0.0f:2.0f);return ev(f,'Z');}
static bool bind(void *v,Ref c,const MarvelOriginalCameraZoneOps **out){F *f=v;assert(owns_camera(f,c));*out=&f->zone;return true;}
static bool intersects(void *v,MarvelOriginalScreenRect z,MarvelOriginalScreenRect t,bool *out)
{
 F *f=v;assert(z.x==-3&&z.y==5&&z.width==10&&z.height==30&&t.x==0&&t.y==0&&t.width==2&&t.height==2);
 ++f->intersections;*out=!f->miss&&f->pos==3;return ev(f,'R');
}
static MarvelOriginalSceneVisibilityOps ops(F *f){f->zone=(MarvelOriginalCameraZoneOps){f,owns_camera,position,size,zoom};return (MarvelOriginalSceneVisibilityOps){f,owns,active,cameras,count,item,force,bind,intersects};}
static unsigned run(F base,const char *trace,bool expected)
{
 F f=base;MarvelOriginalSceneVisibilityOps o=ops(&f);bool out=!expected;
 MarvelOriginalScreenRect t={0,0,2,2};
 assert(marvel_original_scene_is_visible_on_screen(&o,t,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&out==expected&&!strcmp(f.trace,trace));unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
  F tbase=base;tbase.failed=i;o=ops(&tbase);out=!expected;
  assert(marvel_original_scene_is_visible_on_screen(&o,t,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out!=expected&&!strncmp(tbase.trace,trace,i)&&tbase.used==i);++passed;
 }
 return passed;
}
int main(void)
{
 unsigned passed=0;
 passed+=run((F){.own=true},"ACN",false);
 passed+=run((F){.own=true,.n=4},"ACNACIACNACIFACNACIFPPSZSZRACNACIFPPSZSZR",true);
 passed+=run((F){.own=true,.n=4,.miss=true},"ACNACIACNACIFACNACIFPPSZSZRACNACIFPPSZSZRACN",false);
 F f={.own=true,.n=3,.bad_zoom=true};MarvelOriginalSceneVisibilityOps o=ops(&f);bool out=true;MarvelOriginalScreenRect t={0,0,2,2};
 assert(marvel_original_scene_is_visible_on_screen(&o,t,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out&&!strcmp(f.trace,"ACNACIACNACIFACNACIFPPSZ"));++passed;
 f=(F){.own=true,.n=3,.bad_position=true};o=ops(&f);
 assert(marvel_original_scene_is_visible_on_screen(&o,t,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out&&!strcmp(f.trace,"ACNACIACNACIFACNACIFP"));++passed;
 int32_t i=0;assert(marvel_original_screen_conv_i4(-2147483648.0f,&i)&&i==INT32_MIN&&!marvel_original_screen_conv_i4(2147483648.0f,&i)&&!marvel_original_screen_conv_i4(INFINITY,&i));++passed;
 printf("PASS %u original shared screen visibility cases\n",passed);return 0;
}

#include "marvel_original_scene_update_cameras.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[40];bool own,editor,current_mode,changed_count,null_camera;
 unsigned n,used,failed,counts,items,views,zoom_writes,type_writes,index_reads;
 int32_t index_values[3];char trace[512];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref s){F *f=v;return f->own&&eq(s,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool zero(void *v,MarvelOriginalScreenVec2 *out){F *f=v;*out=(MarvelOriginalScreenVec2){0};return ev(f,'Z');}
static bool cams(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,0)));*out=ref(f,1);return ev(f,'C');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,1)));*out=f->changed_count&&f->counts==0?1:(int32_t)f->n;++f->counts;return ev(f,'N');}
static bool item(void *v,Ref l,int32_t index,Ref *out){
 F *f=v;assert(eq(l,ref(f,1))&&index>=0&&(unsigned)index<f->n);
 if(!f->current_mode)assert((unsigned)index==f->type_writes);
 *out=f->null_camera?(Ref){0}:ref(f,4+f->items++);return ev(f,'I');
}
static bool renderer(void *v,Ref *out){F *f=v;*out=ref(f,2);return ev(f,'R');}
static bool screen(void *v,Ref r,MarvelOriginalScreenVec2 *out){F *f=v;assert(eq(r,ref(f,2)));*out=(MarvelOriginalScreenVec2){641,481};return ev(f,'S');}
static bool view(void *v,Ref c,MarvelOriginalScreenRect r){
 F *f=v;assert(eq(c,ref(f,3+f->items)));unsigned i=f->views;
 if(f->n<=1)assert(r.x==0&&r.y==0&&r.width==641&&r.height==481);
 else{int x=(i%2)*320,y=(i/2)*240;if(f->n==3&&i==2)x=320;assert(r.x==x&&r.y==y&&r.width==320&&r.height==240);}
 if(!ev(f,'V'))return false;
 ++f->views;return true;
}
static bool context(void *v,Ref *out){F *f=v;*out=ref(f,3);return ev(f,'M');}
static bool editor(void *v,Ref m,bool *out){F *f=v;assert(eq(m,ref(f,3)));*out=f->editor;return ev(f,'E');}
static bool zoom(void *v,Ref c,float z){F *f=v;assert(eq(c,ref(f,3+f->items))&&z==(f->n<=1||f->changed_count?1.0f:0.5f));if(!ev(f,'Q'))return false;++f->zoom_writes;return true;}
static bool pos(void *v,Ref c,MarvelOriginalScreenVec3 *out){F *f=v;assert(eq(c,ref(f,3+f->items)));*out=(MarvelOriginalScreenVec3){(float)f->items,2,3};return ev(f,'P');}
static bool set_pos(void *v,Ref c,MarvelOriginalScreenVec3 p){F *f=v;assert(eq(c,ref(f,2+f->items))&&p.x==(float)f->items&&p.y==2&&p.z==3);return ev(f,'p');}
static bool get_style(void *v,Ref s,int32_t *out){F *f=v;assert(eq(s,ref(f,0)));*out=2;return ev(f,'T');}
static bool set_style(void *v,Ref c,int32_t t){F *f=v;assert(eq(c,ref(f,3+f->items))&&t==2);if(!ev(f,'t'))return false;++f->type_writes;return true;}
static bool idx(void *v,Ref s,int32_t *out){F *f=v;assert(eq(s,ref(f,0))&&f->index_reads<3);*out=f->index_values[f->index_reads++];return ev(f,'D');}
static MarvelOriginalSceneUpdateCameraOps ops(F *f){return (MarvelOriginalSceneUpdateCameraOps){f,owns,zero,cams,count,item,renderer,screen,view,context,editor,zoom,pos,set_pos,get_style,set_style,idx};}
static unsigned run(F base,const char *trace)
{
 F f=base;MarvelOriginalSceneUpdateCameraOps o=ops(&f);
 assert(marvel_original_scene_update_cameras(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace)&&f.views==f.n&&f.type_writes==f.n&&f.zoom_writes==(f.editor?0:f.n));unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=ops(&t);
 assert(marvel_original_scene_update_cameras(ref(&t,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
static unsigned lookup(F base,const char *trace,int expected)
{
 F f=base;MarvelOriginalSceneUpdateCameraOps o=ops(&f);Ref out={0};
 assert(marvel_original_scene_get_current_camera(ref(&f,0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,expected<0?(Ref){0}:ref(&f,expected))&&!strcmp(f.trace,trace));unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=ops(&t);Ref sentinel=ref(&t,39);out=sentinel;
 assert(marvel_original_scene_get_current_camera(ref(&t,0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,sentinel)&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true},"ZCNRSCNCN");
 passed+=run((F){.own=true,.n=1},"ZCNRSCNCNCIVMECIQCICIPpCNCITtCN");
 passed+=run((F){.own=true,.n=3},"ZCNRSCNCNCIVMECIQCICIPpCITtCNCIVMECIQCICIPpCNCITtCNCIVMECIQCICIPpCNCITtCN");
 passed+=run((F){.own=true,.n=2,.editor=true,.changed_count=true},"ZCNRSCNCNCIVMECICIPpCITtCNCIVMECICIPpCNCITtCN");
 passed+=lookup((F){.own=true,.current_mode=true,.index_values={-1}},"D",-1);
 passed+=lookup((F){.own=true,.current_mode=true,.n=2,.index_values={0,2}},"DDCN",-1);
 passed+=lookup((F){.own=true,.current_mode=true,.n=3,.index_values={0,1,2}},"DDCNCDI",4);
 passed+=lookup((F){.own=true,.current_mode=true,.n=1,.null_camera=true},"DDCNCDI",-1);
 printf("PASS %u original shared Scene camera update cases\n",passed);return 0;
}

#include "marvel_original_camera_line_drag.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef MarvelOriginalScreenVec2 V2;
typedef struct F {
 int ids[12];bool own,waypoints;int32_t count,segment;
 float ratio,line;V2 projection;MarvelOriginalCameraLineDragOps provider;unsigned used,failed,segment_writes;char trace[512];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool center(void *v,Ref c,V2 *out){F *f=v;assert(owns(f,c));*out=(V2){20,30};return ev(f,'C');}
static bool ratio(void *v,Ref c,float *out){F *f=v;assert(owns(f,c));*out=f->ratio;return ev(f,'R');}
static bool waypoints(void *v,Ref c,Ref *out){F *f=v;assert(owns(f,c));*out=f->waypoints?ref(f,1):(Ref){0};return ev(f,'W');}
static bool segments(void *v,Ref w,Ref *out){F *f=v;assert(eq(w,ref(f,1)));*out=ref(f,2);return ev(f,'S');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,2)));*out=f->count;return ev(f,'N');}
static bool item(void *v,Ref l,int32_t i,Ref *out){F *f=v;assert(eq(l,ref(f,2))&&i>=0&&i<f->count);*out=ref(f,3+i);return ev(f,(char)('0'+i));}
static unsigned segidx(F *f,Ref a){for(unsigned i=0;i<3;i++)if(eq(a,ref(f,3+i)))return i;assert(false);return 0;}
static bool start(void *v,Ref a,float *out){F *f=v;*out=.5f*segidx(f,a);return ev(f,'b');}
static bool end(void *v,Ref a,float *out){F *f=v;*out=.5f*(segidx(f,a)+1);return ev(f,'e');}
static bool direction(void *v,Ref a,V2 *out){F *f=v;(void)segidx(f,a);*out=(V2){1,0};return ev(f,'D');}
static bool line(void *v,Ref c,float *out){F *f=v;assert(owns(f,c));*out=f->line;return ev(f,'L');}
static bool set_line(void *v,Ref c,float x){F *f=v;assert(owns(f,c));if(!ev(f,'l'))return false;f->line=x;return true;}
static bool getseg(void *v,Ref c,int32_t *out){F *f=v;assert(owns(f,c));*out=f->segment;return ev(f,'I');}
static bool setseg(void *v,Ref c,int32_t x){F *f=v;assert(owns(f,c));if(!ev(f,'i'))return false;f->segment=x;++f->segment_writes;return true;}
static bool at(void *v,Ref w,float x,V2 *out){F *f=v;assert(eq(w,ref(f,1)));*out=(V2){100*x,0};return ev(f,'A');}
static bool ctor(void *v,float x,float y,V2 *out){F *f=v;assert(x==0&&y==1);*out=(V2){x,y};return ev(f,'V');}
static bool sub(void *v,V2 a,V2 b,V2 *out){F *f=v;*out=(V2){a.x-b.x,a.y-b.y};return ev(f,'-');}
static bool dot(void *v,V2 a,V2 b,float *out){F *f=v;*out=a.x*b.x+a.y*b.y;return ev(f,'.');}
static bool mul(void *v,float x,V2 a,V2 *out){F *f=v;*out=(V2){a.x*x,a.y*x};return ev(f,'*');}
static bool add(void *v,V2 a,V2 b,V2 *out){F *f=v;*out=(V2){a.x+b.x,a.y+b.y};return ev(f,'+');}
static bool search_pos(void *v,Ref c,V2 a){F *f=v;assert(owns(f,c));(void)a;return ev(f,'Q');}
static bool setproj(void *v,Ref c,V2 a){F *f=v;assert(owns(f,c));if(!ev(f,'P'))return false;f->projection=a;return true;}
static bool getproj(void *v,Ref c,V2 *out){F *f=v;assert(owns(f,c));*out=f->projection;return ev(f,'p');}
static bool len(void *v,V2 a,float *out){F *f=v;*out=fabsf(a.x);assert(a.y==0);return ev(f,'F');}
static bool sign(void *v,float a,int32_t *out){F *f=v;*out=(a>0)-(a<0);return ev(f,'G');}
static bool waylen(void *v,Ref w,float *out){F *f=v;assert(eq(w,ref(f,1)));*out=100;return ev(f,'T');}
static MarvelOriginalCameraLineDragOps ops(F *f){return (MarvelOriginalCameraLineDragOps){f,owns,center,ratio,waypoints,segments,count,item,start,end,direction,line,set_line,getseg,setseg,at,ctor,sub,dot,mul,add,search_pos,setproj,getproj,len,sign,waylen};}
static unsigned run(F base,V2 request,const char *trace,float expected_ratio,V2 expected,int32_t segment)
{
 F f=base;MarvelOriginalCameraLineDragOps o=ops(&f);V2 out={0};float r=999;
 assert(marvel_original_beatemup_get_pos_from_line_drag(ref(&f,0),&o,request,&r,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(f.trace,trace)){fprintf(stderr,"expected %s\nactual %s\n",trace,f.trace);assert(false);}
 assert(fabsf(r-expected_ratio)<.0001f&&fabsf(f.line-expected_ratio)<.0001f&&fabsf(out.x-expected.x)<.001f&&out.y==expected.y&&f.segment==segment);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=ops(&t);r=999;out=(V2){999,999};
 assert(marvel_original_beatemup_get_pos_from_line_drag(ref(&t,0),&o,request,&r,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out.x==999&&out.y==999&&t.used==i&&!strncmp(t.trace,trace,i));
 if(i>2){assert(r!=999);}++passed;}
 return passed;
}
static bool z(void *v,V2 *out){F *f=v;*out=(V2){0};return ev(f,'z');}
static bool clear_debug(void *v,Ref c){F *f=v;assert(owns(f,c));return ev(f,'d');}
static bool clear_weighted(void *v,Ref c){F *f=v;assert(owns(f,c));return ev(f,'w');}
static bool settings(void *v,Ref *out){F *f=v;*out=ref(f,9);return ev(f,'E');}
static bool resolution(void *v,Ref s,V2 *out){F *f=v;assert(eq(s,ref(f,9)));*out=(V2){640,480};return ev(f,'H');}
static bool bind_line(void *v,Ref c,const MarvelOriginalCameraLineDragOps **out){F *f=v;assert(owns(f,c));*out=&f->provider;return true;}
static MarvelOriginalClosestMode0Ops mode_ops(F *f){f->provider=ops(f);return (MarvelOriginalClosestMode0Ops){f,owns,waypoints,z,clear_debug,clear_weighted,settings,resolution,bind_line};}
static unsigned mode_run(F base,bool debug,const char *trace,float expected,V2 expected_pos)
{
 F f=base;MarvelOriginalClosestMode0Ops o=mode_ops(&f);float r=999;V2 out={999,999};
 assert(marvel_original_beatemup_get_closest_pos_mode0(ref(&f,0),&o,(V2){20,3},0,&r,debug,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&r==expected&&out.x==expected_pos.x&&out.y==expected_pos.y&&!strcmp(f.trace,trace));
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=mode_ops(&t);r=999;out=(V2){999,999};
 assert(marvel_original_beatemup_get_closest_pos_mode0(ref(&t,0),&o,(V2){20,3},0,&r,debug,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out.x==999&&out.y==999&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true,.ratio=.2f},(V2){30,0},"CRWl",.2f,(V2){20,30},0);
 passed+=run((F){.own=true,.ratio=.2f,.waypoints=true},(V2){30,0},"CRWWSNl",.2f,(V2){20,30},0);
 passed+=run((F){.own=true,.ratio=.2f,.line=.2f,.waypoints=true,.count=2},(V2){20,3},"CRWWSNLWLAWSI0DWSI0DV-.*Q+Pp-Fl",.2f,(V2){20,30},0);
 passed+=run((F){.own=true,.ratio=.2f,.line=-1,.waypoints=true,.count=2},(V2){30,3},"CRWWSNLRlWSNLWS1bLWS0biWLAWSI0DWSI0DV-.*Q+Pp-FGWSI0DGWTWSI0bWSI0eWSI0eWSI0bWAl",.3f,(V2){30,0},0);
 passed+=run((F){.own=true,.ratio=.4f,.line=.4f,.waypoints=true,.count=2},(V2){60,3},"CRWWSNLWLAWSI0DWSI0DV-.*Q+Pp-FGWSI0DGWTWSI0bWSI0eWSI0eIWSNIiWAl",.5f,(V2){50,0},1);
 passed+=run((F){.own=true,.ratio=.6f,.line=.6f,.segment=1,.waypoints=true,.count=2},(V2){10,3},"CRWWSNLWLAWSI1DWSI1DV-.*Q+Pp-FGWSI1DGWTWSI1bWSI1eWSI1eWSI1bIIiWAl",.5f,(V2){50,0},0);
 passed+=mode_run((F){.own=true},true,"Wz",-3.4028234663852886e+38f,(V2){0});
 passed+=mode_run((F){.own=true,.waypoints=true,.ratio=.2f},true,"WdwzEHCRWWSNl",.2f,(V2){20,30});
 F f={.own=true};MarvelOriginalClosestMode0Ops o=mode_ops(&f);float r=999;V2 out={999,999};
 assert(marvel_original_beatemup_get_closest_pos_mode0(ref(&f,0),&o,(V2){0},3,&r,false,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used&&r==999);++passed;
 printf("PASS %u shared original camera line drag cases\n",passed);return 0;
}

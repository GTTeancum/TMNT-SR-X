#include "marvel_original_camera_group_target.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef MarvelOriginalScreenVec2 V2;
typedef MarvelOriginalScreenVec3 V3;
typedef struct F {
 int ids[32];bool own,legacy,force,body,is3d,inactive,skip_target,follow_override;
 unsigned n,pos,used,fail_at,center_reads,clears,entered,disposed;
 int32_t direction,projection_mode,flags[2][4];V2 points[4],temp[4],group;unsigned counts[3];
 char trace[512];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail_at;}
static bool legacy(void *v,Ref c,bool *out){F *f=v;assert(owns(f,c));*out=f->legacy;return ev(f,'L');}
static bool center(void *v,Ref c,V2 *out){F *f=v;assert(owns(f,c));*out=(V2){0};++f->center_reads;return ev(f,'C');}
static bool targets(void *v,Ref c,Ref *out){F *f=v;assert(owns(f,c));*out=ref(f,1);return ev(f,'T');}
static bool en(void *v,Ref l,Ref *out){F *f=v;assert(eq(l,ref(f,1)));*out=ref(f,2);f->entered=ev(f,'E');return f->entered;}
static bool next(void *v,Ref e,bool *more){F *f=v;assert(eq(e,ref(f,2)));*more=f->pos<f->n;return ev(f,'N');}
static bool current(void *v,Ref e,Ref *out){F *f=v;assert(eq(e,ref(f,2))&&f->pos<f->n);*out=ref(f,3+f->pos++);return ev(f,'I');}
static bool dispose(void *v,Ref e){F *f=v;assert(eq(e,ref(f,2))&&!f->disposed);f->disposed=1;return ev(f,'D');}
static bool active(void *v,Ref a,bool *out){F *f=v;assert(eq(a,ref(f,2+f->pos)));*out=!(f->inactive&&f->pos==1);return ev(f,'A');}
static bool should(void *v,Ref a,bool *out){F *f=v;assert(eq(a,ref(f,2+f->pos)));*out=!(f->skip_target&&f->pos==2);return ev(f,'H');}
static bool follow(void *v,Ref a,bool *has,V3 *out){F *f=v;assert(eq(a,ref(f,2+f->pos)));*has=f->follow_override;*out=(V3){f->points[f->pos-1].x,f->points[f->pos-1].y,1};return ev(f,'F');}
static bool pos(void *v,Ref a,V3 *out){F *f=v;assert(eq(a,ref(f,2+f->pos)));*out=(V3){f->points[f->pos-1].x,f->points[f->pos-1].y,0};return ev(f,'P');}
static bool as_iface(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,2+f->pos)));*out=f->body?ref(f,7):(Ref){0};return ev(f,'B');}
static bool body(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,7)));*out=ref(f,8);return ev(f,'b');}
static bool rect(void *v,Ref a,MarvelOriginalScreenRect *out){F *f=v;assert(eq(a,ref(f,8)));*out=(MarvelOriginalScreenRect){0,0,10,8};return ev(f,'R');}
static bool rect_center(void *v,MarvelOriginalScreenRect r,int32_t *x,int32_t *y){F *f=v;assert(r.width==10&&r.height==8);*x=5;*y=4;return ev(f,'J');}
static bool to3(void *v,int32_t x,int32_t y,V3 *out){F *f=v;*out=(V3){x,y,0};return ev(f,'3');}
static bool add3(void *v,V3 a,V3 b,V3 *out){F *f=v;*out=(V3){a.x+b.x,a.y+b.y,a.z+b.z};return ev(f,'+');}
static bool to2(void *v,V3 a,V2 *out){F *f=v;*out=(V2){a.x,a.y};return ev(f,'2');}
static bool scene(void *v,Ref *out){F *f=v;*out=ref(f,9);return ev(f,'S');}
static bool is3d(void *v,Ref s,bool *out){F *f=v;assert(eq(s,ref(f,9)));*out=f->is3d;return ev(f,'Z');}
static bool floor_height(void *v,Ref b,float *out){F *f=v;assert(eq(b,ref(f,8)));*out=2;return ev(f,'f');}
static bool getfloor(void *v,V2 a,V2 *out){F *f=v;*out=a;return ev(f,'o');}
static bool round2(void *v,V2 a,V2 *out){F *f=v;*out=a;return ev(f,'r');}
static bool add2(void *v,V2 a,V2 b,V2 *out){F *f=v;*out=(V2){a.x+b.x,a.y+b.y};return ev(f,'+');}
static bool div2(void *v,V2 a,float d,V2 *out){F *f=v;assert(d==2);*out=(V2){a.x/d,a.y/d};return ev(f,'/');}
static bool set_group(void *v,Ref c,V2 p){F *f=v;assert(owns(f,c));if(!ev(f,'g'))return false;f->group=p;return true;}
static bool temp(void *v,Ref c,MarvelOriginalGroupTempList k,Ref *out){F *f=v;assert(owns(f,c));*out=ref(f,10+k);return ev(f,(char)('a'+k));}
static unsigned kind(F *f,Ref l){for(unsigned i=0;i<3;++i)if(eq(l,ref(f,10+i)))return i;assert(false);return 0;}
static bool clear(void *v,Ref l){F *f=v;unsigned k=kind(f,l);if(!ev(f,'x'))return false;f->counts[k]=0;++f->clears;return true;}
static bool add_flags(void *v,Ref l,int32_t p){F *f=v;unsigned k=kind(f,l);assert(k>0&&f->counts[k]<4);if(!ev(f,'k'))return false;f->flags[k-1][f->counts[k]++]=p;return true;}
static bool add_pos(void *v,Ref l,V2 p){F *f=v;assert(kind(f,l)==0&&f->counts[0]<4);if(!ev(f,'k'))return false;f->temp[f->counts[0]++]=p;return true;}
static bool temp_count(void *v,Ref l,int32_t *out){F *f=v;*out=f->counts[kind(f,l)];return ev(f,'n');}
static bool get_temp_position(void *v,Ref l,int32_t i,V2 *out){F *f=v;assert(kind(f,l)==0&&i>=0&&(unsigned)i<f->counts[0]);*out=f->temp[i];return ev(f,'j');}
static bool get_flags(void *v,Ref l,int32_t i,int32_t *out){F *f=v;unsigned k=kind(f,l);assert(k>0&&i>=0&&(unsigned)i<f->counts[k]);*out=f->flags[k-1][i];return ev(f,'j');}
static bool get_dir(void *v,Ref c,int32_t *out){F *f=v;assert(owns(f,c));*out=f->direction;return ev(f,'d');}
static bool set_dir(void *v,Ref c,int32_t value){F *f=v;assert(owns(f,c));if(!ev(f,'q'))return false;f->direction=value;return true;}
static bool set_x(void *v,Ref c,float x){F *f=v;assert(owns(f,c));if(!ev(f,'X'))return false;f->group.x=x;return true;}
static bool set_y(void *v,Ref c,float y){F *f=v;assert(owns(f,c));if(!ev(f,'Y'))return false;f->group.y=y;return true;}
static bool mode(void *v,Ref c,int32_t *out){F *f=v;assert(owns(f,c));*out=f->projection_mode;return ev(f,'M');}
static MarvelOriginalCameraGroupTargetOps ops(F *f){return (MarvelOriginalCameraGroupTargetOps){f,owns,legacy,center,targets,en,next,current,dispose,active,should,follow,pos,as_iface,body,rect,rect_center,to3,add3,to2,scene,is3d,floor_height,getfloor,round2,add2,div2,set_group,temp,clear,add_flags,add_pos,temp_count,get_temp_position,get_flags,get_dir,set_dir,set_x,set_y,mode};}
static unsigned run(F base,const char *trace,V2 expected,int32_t dir)
{
 F f=base;MarvelOriginalCameraGroupTargetOps o=ops(&f);
 assert(marvel_original_camera_update_group_target_position(ref(&f,0),&o,1,f.force)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(trace&&strcmp(f.trace,trace)){fprintf(stderr,"expected %s\nactual %s\n",trace,f.trace);assert(false);}
 if(!(f.group.x==expected.x&&f.group.y==expected.y&&f.direction==dir))fprintf(stderr,"got %f,%f dir%d expected %f,%f dir%d trace%s\n",f.group.x,f.group.y,f.direction,expected.x,expected.y,dir,f.trace);
 assert(f.group.x==expected.x&&f.group.y==expected.y&&f.direction==dir&&f.disposed);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
  F t=base;t.fail_at=i;o=ops(&t);
  assert(marvel_original_camera_update_group_target_position(ref(&t,0),&o,1,t.force)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strncmp(t.trace,f.trace,i));
  if(t.entered){assert(t.disposed);}++passed;
 }
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true,.legacy=true},"LCCTEND+/g",(V2){0},0);
 passed+=run((F){.own=true,.legacy=true,.n=3,.points={{-10,0},{100,100},{30,30}},.inactive=true,.skip_target=true,.body=true,.is3d=true,.follow_override=true},NULL,(V2){35,32},0);
 passed+=run((F){.own=true,.legacy=true,.n=2,.points={{-10,0},{30,30}},.body=true,.is3d=true},NULL,(V2){15,17},0);
 passed+=run((F){.own=true,.force=true,.group={8,9}},"LCoaxbxcxqTENDan+/qXY",(V2){0,0},0);
 passed+=run((F){.own=true,.n=1,.points={{-160,0}},.group={8,9}},NULL,(V2){-160,9},1);
 passed+=run((F){.own=true,.n=1,.points={{160,100}},.group={8,9}},NULL,(V2){160,100},10);
 passed+=run((F){.own=true,.n=2,.points={{-200,0},{200,0}},.group={8,9}},NULL,(V2){8,9},0);
 passed+=run((F){.own=true,.n=2,.points={{0,-100},{0,100}},.group={8,9}},NULL,(V2){8,9},0);
 passed+=run((F){.own=true,.n=1,.points={{0,0}},.group={8,9},.direction=5},NULL,(V2){0,0},5);
 F f={.own=true,.projection_mode=3};MarvelOriginalCameraGroupTargetOps o=ops(&f);bool result=true;
 assert(marvel_original_beatemup_use_legacy_camera_averaging(ref(&f,0),&o,&result)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!result);++passed;
 printf("PASS %u original shared camera group target cases\n",passed);return 0;
}

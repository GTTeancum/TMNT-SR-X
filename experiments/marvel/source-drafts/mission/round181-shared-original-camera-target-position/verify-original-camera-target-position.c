#include "marvel_original_camera_target_position.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef MarvelOriginalScreenVec2 V2;
typedef MarvelOriginalScreenVec3 V3;
typedef struct F {
 int ids[24];bool own,cutscene,takeover,waypoints,block,debug,force;
 int32_t targets;float closest,ratio,speed,line;V2 path,prev;V3 dest;
 unsigned used,failed,cutscene_reads,closest_reads,dest_writes,ratio_writes,speed_writes;
 MarvelOriginalBeatEmUpClampOps take;MarvelOriginalCamBlockZoneOps zone;MarvelOriginalGeometryPointOps point;
 char trace[512];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool cutscene(void *v,Ref c,Ref *out){F *f=v;assert(owns(f,c));*out=f->cutscene?ref(f,1+f->cutscene_reads):(Ref){0};++f->cutscene_reads;return ev(f,'C');}
static bool takeover(void *v,Ref c,bool *out){F *f=v;assert(eq(c,ref(f,2)));*out=f->takeover;return ev(f,'T');}
static bool bind_take(void *v,Ref c,const MarvelOriginalBeatEmUpClampOps **out){F *f=v;assert(owns(f,c));*out=&f->take;return true;}
static bool size(void *v,Ref c,V2 *out){F *f=v;assert(owns(f,c));*out=(V2){100,80};return ev(f,'S');}
static bool zoom(void *v,Ref c,float *out){F *f=v;assert(owns(f,c));*out=2;return ev(f,'Z');}
static bool div2(void *v,V2 a,float q,V2 *out){F *f=v;assert(q==2);*out=(V2){a.x/q,a.y/q};return ev(f,'D');}
static bool waypoints(void *v,Ref c,Ref *out){F *f=v;assert(owns(f,c));*out=f->waypoints?ref(f,3):(Ref){0};return ev(f,'W');}
static bool targets(void *v,Ref c,Ref *out){F *f=v;assert(owns(f,c));*out=ref(f,4);return ev(f,'G');}
static bool count(void *v,Ref a,int32_t *out){F *f=v;assert(eq(a,ref(f,4)));*out=f->targets;return ev(f,'N');}
static bool group_update(void *v,Ref c,float dt,bool force){F *f=v;assert(owns(f,c)&&dt==1&&force==f->force);return ev(f,'U');}
static bool line(void *v,Ref c,float r){F *f=v;assert(owns(f,c));if(!ev(f,'l'))return false;f->line=r;return true;}
static bool get_path(void *v,Ref c,V2 *out){F *f=v;assert(owns(f,c));*out=f->path;return ev(f,'p');}
static bool set_prev(void *v,Ref c,V2 x){F *f=v;assert(owns(f,c));if(!ev(f,'v'))return false;f->prev=x;return true;}
static bool get_prev(void *v,Ref c,V2 *out){F *f=v;assert(owns(f,c));*out=f->prev;return ev(f,'V');}
static bool get_group(void *v,Ref c,V2 *out){F *f=v;assert(owns(f,c));*out=(V2){200,120};return ev(f,'g');}
static bool proj(void *v,Ref c,int32_t *out){F *f=v;assert(owns(f,c));*out=3;return ev(f,'j');}
static bool closest(void *v,Ref c,V2 group,int32_t mode,float *ratio,V2 prev,float dist,bool real,V2 *out){
 F *f=v;assert(owns(f,c)&&group.x==200&&group.y==120&&dist==0);
 if(f->closest_reads==0){assert(mode==3&&real&&prev.x==f->prev.x&&*ratio==0);*ratio=f->closest;*out=(V2){70,90};}
 else {assert(!real&&mode==(int)f->closest_reads&&prev.x==0&&prev.y==0);*ratio=0.25f;*out=(V2){2,3};}
 ++f->closest_reads;return ev(f,'J');
}
static bool set_path(void *v,Ref c,V2 p){F *f=v;assert(owns(f,c));if(!ev(f,'q'))return false;f->path=p;return true;}
static bool debug_settings(void *v,Ref *out){F *f=v;*out=ref(f,5);return ev(f,'d');}
static bool camera_debug(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,5)));*out=ref(f,6);return ev(f,'e');}
static bool debug_enabled(void *v,Ref a,bool *out){F *f=v;assert(eq(a,ref(f,6)));*out=f->debug;return ev(f,'b');}
static bool zero(void *v,V2 *out){F *f=v;*out=(V2){0};return ev(f,'0');}
static bool flat(void *v,Ref c,V2 p){F *f=v;assert(owns(f,c)&&p.x==2);return ev(f,'f');}
static bool p90(void *v,Ref c,V2 p){F *f=v;assert(owns(f,c)&&p.x==2);return ev(f,'n');}
static bool ratio(void *v,Ref c,float *out){F *f=v;assert(owns(f,c));*out=f->ratio;return ev(f,'r');}
static bool at_ratio(void *v,Ref w,float r,V2 *out){F *f=v;assert(eq(w,ref(f,3)));*out=(V2){100*r,100*r+10};return ev(f,'a');}
static bool block(void *v,Ref c,Ref *out){F *f=v;assert(owns(f,c));*out=f->block?ref(f,7):(Ref){0};return ev(f,'B');}
static bool path_min(void *v,Ref b,float *out){F *f=v;assert(eq(b,ref(f,7)));*out=0.1f;return ev(f,'m');}
static bool path_max(void *v,Ref b,float *out){F *f=v;assert(eq(b,ref(f,7)));*out=0.8f;return ev(f,'M');}
static bool speed(void *v,Ref c,float *out){F *f=v;assert(owns(f,c));*out=f->speed;return ev(f,'s');}
static bool accel(void *v,Ref c,float *out){F *f=v;assert(owns(f,c));*out=2;return ev(f,'E');}
static bool set_speed(void *v,Ref c,float x){F *f=v;assert(owns(f,c));if(!ev(f,'x'))return false;f->speed=x;++f->speed_writes;return true;}
static bool max_speed(void *v,Ref c,float *out){F *f=v;assert(owns(f,c));*out=4;return ev(f,'X');}
static bool length(void *v,Ref w,float *out){F *f=v;assert(eq(w,ref(f,3)));*out=10;return ev(f,'L');}
static bool mul(void *v,V2 a,float q,V2 *out){F *f=v;assert(q==.5f);*out=(V2){a.x*q,a.y*q};return ev(f,'*');}
static bool sub(void *v,V2 a,V2 b,V2 *out){F *f=v;*out=(V2){a.x-b.x,a.y-b.y};return ev(f,'-');}
static bool to3(void *v,V2 a,V3 *out){F *f=v;*out=(V3){a.x,a.y,0};return ev(f,'3');}
static bool dest(void *v,Ref c,V3 a){F *f=v;assert(owns(f,c));if(!ev(f,'z'))return false;f->dest=a;++f->dest_writes;return true;}
static bool set_ratio(void *v,Ref c,float r){F *f=v;assert(owns(f,c));if(!ev(f,'R'))return false;f->ratio=r;++f->ratio_writes;return true;}
static bool zconv(void *v,float x,int32_t *out){F *f=v;*out=(int32_t)x;return ev(f,'i');}
static bool zrect(void *v,int32_t x,int32_t y,int32_t w,int32_t h,MarvelOriginalRectangle *out){F *f=v;*out=(MarvelOriginalRectangle){x,y,w,h};return ev(f,'k');}
static bool zinstance(void *v,const MarvelOriginalCamBlock *b,MarvelOriginalRectangle *out){F *f=v;assert((const void*)b==ref(f,7).object);*out=(MarvelOriginalRectangle){10,20,80,60};return ev(f,'I');}
static bool zempty(void *v,MarvelOriginalRectangle r,bool *out){F *f=v;assert(r.width==80);*out=false;return ev(f,'h');}
static bool zposition(void *v,const MarvelOriginalCamBlock *b,MarvelOriginalVector3 *out){F *f=v;assert((const void*)b==ref(f,7).object);*out=(MarvelOriginalVector3){5,7,0};return ev(f,'o');}
static bool bind_zone(void *v,Ref b,const MarvelOriginalCamBlockZoneOps **out,void **ctx){F *f=v;assert(eq(b,ref(f,7)));*out=&f->zone;*ctx=f;return true;}
static bool pcenter(void *v,MarvelOriginalRectangle r,MarvelOriginalPoint *out){F *f=v;assert(r.x==15&&r.y==27&&r.width==80&&r.height==60);*out=(MarvelOriginalPoint){55,57};return ev(f,'H');}
static bool pconv(void *v,int32_t i,float *out){F *f=v;*out=(float)i;return ev(f,'c');}
static bool pvec(void *v,float x,float y,MarvelOriginalVector2 *out){F *f=v;*out=(MarvelOriginalVector2){x,y};return ev(f,'u');}
static bool bind_point(void *v,Ref c,const MarvelOriginalGeometryPointOps **out,void **ctx){F *f=v;assert(owns(f,c));*out=&f->point;*ctx=f;return true;}
static bool position(void *v,Ref c,V3 *out){F *f=v;assert(owns(f,c));*out=(V3){9,8,7};return ev(f,'P');}
static MarvelOriginalCameraTargetPositionOps ops(F *f){
 f->take=(MarvelOriginalBeatEmUpClampOps){.ctx=f,.owns_camera=owns,.get_current_cutscene=cutscene,.get_takeover_camera=takeover};
 f->zone=(MarvelOriginalCamBlockZoneOps){.geometry={zconv,zrect},.get_instance_zone=zinstance,.source_rectangle_is_empty=zempty,.get_position=zposition};
 f->point=(MarvelOriginalGeometryPointOps){.source_rectangle_center=pcenter,.source_conv_r4_i4=pconv,.source_vector2_ctor=pvec};
 return (MarvelOriginalCameraTargetPositionOps){f,owns,bind_take,size,zoom,div2,waypoints,targets,count,group_update,line,get_path,set_prev,get_prev,get_group,proj,closest,set_path,debug_settings,camera_debug,debug_enabled,zero,flat,p90,ratio,at_ratio,block,path_min,path_max,speed,accel,set_speed,max_speed,length,mul,sub,to3,dest,set_ratio,bind_zone,bind_point,position};
}
static unsigned run(F base,const char *trace,V3 expected,float ratio_expected)
{
 F f=base;MarvelOriginalCameraTargetPositionOps o=ops(&f);
 assert(marvel_original_beatemup_update_target_position(ref(&f,0),&o,1,f.force)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(f.trace,trace)){fprintf(stderr,"expected %s\nactual %s\n",trace,f.trace);assert(false);}
 assert(fabsf(f.dest.x-expected.x)<.001f&&fabsf(f.dest.y-expected.y)<.001f&&f.dest.z==expected.z&&fabsf(f.ratio-ratio_expected)<.001f);unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=ops(&t);assert(marvel_original_beatemup_update_target_position(ref(&t,0),&o,1,t.force)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true,.cutscene=true,.takeover=true},"CCT",(V3){0},0);
 passed+=run((F){.own=true},"CSZDWBPz",(V3){9,8,7},0);
 passed+=run((F){.own=true,.block=true},"CSZDWBBIhIoiiHccu*-3z",(V3){30,37,0},0);
 passed+=run((F){.own=true,.waypoints=true,.targets=0,.block=true},"CSZDWGNBBIhIoiiHccu*-3z",(V3){30,37,0},0);
 passed+=run((F){.own=true,.waypoints=true,.targets=2,.force=true,.closest=.6f,.debug=true},"CSZDWGNUlpvgjVJqdebg0Jfg0Jnp*-3zRl",(V3){45,70,0},.6f);
 passed+=run((F){.own=true,.waypoints=true,.targets=2,.closest=.9f,.ratio=.5f,.speed=1,.block=true},"CSZDWGNUpvgjVJqdebBBmBMrsExsXxWLsWLrrWaqp*-3zRl",(V3){55,70,0},.8f);
 passed+=run((F){.own=true,.waypoints=true,.targets=2,.closest=.1f,.ratio=.5f,.speed=1},"CSZDWGNUpvgjVJqdebBrsExsXxWLsWLrrBrWaqp*-3zRl",(V3){25,40,0},.5f);
 passed+=run((F){.own=true,.waypoints=true,.targets=1,.force=true,.closest=-1,.ratio=.4f},"CSZDWGNUlpvgjVJqdebrWaqp*-3zRl",(V3){15,30,0},.4f);
 passed+=run((F){.own=true,.waypoints=true,.targets=2,.closest=.5f,.ratio=.5f,.speed=1},"CSZDWGNUpvgjVJqdebBrsExsXxWLsWLrrWaqp*-3zRl",(V3){25,40,0},.5f);
 printf("PASS %u shared original camera target position cases\n",passed);return 0;
}

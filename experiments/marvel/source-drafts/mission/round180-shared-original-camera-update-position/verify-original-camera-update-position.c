#include "marvel_original_camera_update_position.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[24];bool own,cutscene,takeover,pause,follow,force,force_after,permit,waypoints;
 int32_t cheats[3],targets;
 unsigned used,failed,cheat_reads,cutscene_reads,offset_reads,force_writes,updates,moves,snaps;
 float speed;
 MarvelOriginalCameraUpdateOps base;MarvelOriginalBeatEmUpClampOps take;
 char trace[160];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool scene(void *v,Ref *out){F *f=v;*out=ref(f,1);return ev(f,'A');}
static bool speed(void *v,Ref s,float *out){F *f=v;assert(eq(s,ref(f,1)));*out=f->speed;return ev(f,'S');}
static bool cheats(void *v,Ref *out){F *f=v;*out=ref(f,2+f->cheat_reads);return ev(f,'C');}
static bool cheat(void *v,Ref m,int32_t k,int32_t *out){F *f=v;assert(eq(m,ref(f,2+f->cheat_reads))&&k==7&&f->cheat_reads<3);*out=f->cheats[f->cheat_reads++];return ev(f,'c');}
static bool pause(void *v,Ref c,bool *out){F *f=v;assert(owns(v,c));*out=f->pause;return ev(f,'P');}
static bool follow(void *v,Ref c,bool *out){F *f=v;assert(owns(v,c));*out=f->follow;return ev(f,'F');}
static bool force(void *v,Ref c,bool *out){F *f=v;assert(owns(v,c));*out=f->force;return ev(f,'R');}
static bool set_force(void *v,Ref c,bool b){F *f=v;assert(owns(v,c)&&!b);if(!ev(f,'r'))return false;f->force=false;++f->force_writes;return true;}
static bool target(void *v,Ref c,float dt,bool b){F *f=v;assert(owns(v,c)&&b==f->force&&(dt==1.0f||dt==0.0f));if(!ev(f,'U'))return false;f->force=f->force_after;++f->updates;return true;}
static bool position(void *v,Ref c,MarvelOriginalScreenVec3 *out){F *f=v;assert(owns(v,c));*out=(MarvelOriginalScreenVec3){1,2,3};return ev(f,'p');}
static bool prev(void *v,Ref c,MarvelOriginalScreenVec3 p){F *f=v;assert(owns(v,c)&&p.x==1&&p.y==2&&p.z==3);return ev(f,'v');}
static bool dest(void *v,Ref c,MarvelOriginalScreenVec3 *out){F *f=v;assert(owns(v,c));*out=(MarvelOriginalScreenVec3){4,5,6};return ev(f,'d');}
static bool offset(void *v,Ref c,MarvelOriginalScreenVec2 *out){F *f=v;assert(owns(v,c));*out=f->offset_reads++?(MarvelOriginalScreenVec2){9,10}:(MarvelOriginalScreenVec2){7,8};return ev(f,'o');}
static bool to3(void *v,MarvelOriginalScreenVec2 p,MarvelOriginalScreenVec3 *out){F *f=v;assert(p.x==7&&p.y==8);*out=(MarvelOriginalScreenVec3){7,8,0};return ev(f,'3');}
static bool add(void *v,MarvelOriginalScreenVec3 a,MarvelOriginalScreenVec3 b,MarvelOriginalScreenVec3 *out){F *f=v;assert(a.x==4&&a.y==5&&a.z==6&&b.x==7&&b.y==8&&b.z==0);*out=(MarvelOriginalScreenVec3){11,13,6};return ev(f,'+');}
static bool set_pos(void *v,Ref c,MarvelOriginalScreenVec3 p){F *f=v;assert(owns(v,c)&&p.x==11&&p.y==13&&p.z==6);if(!ev(f,'s'))return false;++f->snaps;return true;}
static bool current_offset(void *v,Ref c,MarvelOriginalScreenVec2 p){F *f=v;assert(owns(v,c)&&p.x==9&&p.y==10);return ev(f,'O');}
static bool movement(void *v,Ref c,float d){F *f=v;assert(owns(v,c)&&(d==1||d==0));if(!ev(f,'m'))return false;++f->moves;return true;}
static bool cutscene(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=f->cutscene?ref(f,7+f->cutscene_reads):(Ref){0};++f->cutscene_reads;return ev(f,'K');}
static bool takeover(void *v,Ref c,bool *out){F *f=v;assert(eq(c,ref(f,8)));*out=f->takeover;return ev(f,'T');}
static bool bind_take(void *v,Ref c,const MarvelOriginalBeatEmUpClampOps **out){F *f=v;assert(owns(v,c));*out=&f->take;return true;}
static bool bind_base(void *v,Ref c,const MarvelOriginalCameraUpdateOps **out){F *f=v;assert(owns(v,c));*out=&f->base;return true;}
static bool targets(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=ref(f,10);return ev(f,'G');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,10)));*out=f->targets;return ev(f,'N');}
static bool waypoints(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=f->waypoints?ref(f,11):(Ref){0};return ev(f,'W');}
static bool permit(void *v,Ref c,bool *out){F *f=v;assert(owns(v,c));*out=f->permit;return ev(f,'b');}
static MarvelOriginalBeatEmUpUpdateOps ops(F *f){
 f->base=(MarvelOriginalCameraUpdateOps){f,owns,scene,speed,cheats,cheat,pause,follow,force,set_force,target,position,prev,dest,offset,to3,add,set_pos,current_offset,movement};
 f->take=(MarvelOriginalBeatEmUpClampOps){.ctx=f,.owns_camera=owns,.get_current_cutscene=cutscene,.get_takeover_camera=takeover};
 return (MarvelOriginalBeatEmUpUpdateOps){f,owns,bind_take,bind_base,set_force,targets,count,waypoints,permit};
}
static unsigned run(F base,float dt,const char *trace,unsigned snaps,unsigned moves)
{
 F f=base;MarvelOriginalBeatEmUpUpdateOps o=ops(&f);
 assert(marvel_original_beatemup_camera_update_position(ref(&f,0),&o,dt)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace)&&f.snaps==snaps&&f.moves==moves);unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.failed=i;o=ops(&t);
 assert(marvel_original_beatemup_camera_update_position(ref(&t,0),&o,dt)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.used==i&&!strncmp(t.trace,trace,i));++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true,.cutscene=true,.takeover=true},2,"KKTr",0,0);
 passed+=run((F){.own=true,.speed=2,.cheats={1}},2,"KASCcr",0,0);
 passed+=run((F){.own=true,.speed=2,.pause=true},2,"KASCcPr",0,0);
 passed+=run((F){.own=true,.speed=2},2,"KASCcPFr",0,0);
 passed+=run((F){.own=true,.speed=2,.follow=true},2,"KASCcPFRURm",0,1);
 passed+=run((F){.own=true,.speed=2,.follow=true,.force_after=true},2,"KASCcPFRURCcpvdo3+sroO",1,0);
 passed+=run((F){.own=true,.speed=2,.follow=true,.cheats={0,2,4}},0,"KASCcPFRURCcCcpvdo3+sroO",1,0);
 passed+=run((F){.own=true,.speed=2,.follow=true,.force_after=true,.cheats={0,2,3}},2,"KASCcPFRURCcCcm",0,1);
 F f={.own=true,.targets=1,.waypoints=true};MarvelOriginalBeatEmUpUpdateOps o=ops(&f);bool out=false;
 assert(marvel_original_beatemup_camera_do_follow(ref(&f,0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&out&&!strcmp(f.trace,"GN"));++passed;
 f=(F){.own=true,.waypoints=true};o=ops(&f);assert(marvel_original_beatemup_camera_do_follow(ref(&f,0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!out&&!strcmp(f.trace,"GNW"));++passed;
 f=(F){.own=true};o=ops(&f);assert(marvel_original_beatemup_camera_do_follow(ref(&f,0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&out&&!strcmp(f.trace,"GNW"));++passed;
 f=(F){.own=true,.permit=true};o=ops(&f);assert(marvel_original_beatemup_camera_collisions_enabled(ref(&f,0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&out&&!strcmp(f.trace,"Kb"));++passed;
 f=(F){.own=true,.cutscene=true,.takeover=true,.permit=true};o=ops(&f);assert(marvel_original_beatemup_camera_collisions_enabled(ref(&f,0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!out&&!strcmp(f.trace,"KKT"));++passed;
 printf("PASS %u shared original camera update position cases\n",passed);return 0;
}

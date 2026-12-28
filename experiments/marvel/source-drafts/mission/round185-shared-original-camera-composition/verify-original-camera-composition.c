#include "marvel_original_camera_composition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef MarvelOriginalScreenVec2 V2;
typedef MarvelOriginalScreenVec3 V3;
typedef struct F {
 MarvelOriginalCameraComposition c; /* shared exact source owner context */
 int ids[32]; bool own,force,cutscene,takeover,waypoints,entered,disposed;
 int denied_body;char revoke_event;unsigned used,fail_at,seen,cutscene_reads,group_writes,ratio_writes,weight_count,snaps,moves;
 V2 group,path,prev;V3 dest;float ratio,line;
 char trace[512];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool owns_body(void *v,Ref c,MarvelOriginalCameraMethodBody body){F *f=v;return owns(v,c)&&f->denied_body!=(int)body;}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;if(c==f->revoke_event)f->denied_body=MARVEL_ORIGINAL_CAMERA_CLOSEST_4131;return f->used!=f->fail_at;}
static bool cutscene(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=f->cutscene?ref(f,1):(Ref){0};++f->cutscene_reads;return ev(f,'C');}
static bool takeover(void *v,Ref c,bool *out){F *f=v;assert(eq(c,ref(f,1)));*out=f->takeover;return ev(f,'T');}
static bool scene(void *v,Ref *out){F *f=v;*out=ref(f,2);return ev(f,'A');}
static bool speed(void *v,Ref s,float *out){F *f=v;assert(eq(s,ref(f,2)));*out=1;return ev(f,'s');}
static bool cheat_mgr(void *v,Ref *out){F *f=v;*out=ref(f,3);return ev(f,'H');}
static bool cheat(void *v,Ref m,int32_t k,int32_t *out){F *f=v;assert(eq(m,ref(f,3))&&k==7);*out=0;return ev(f,'h');}
static bool pause(void *v,Ref c,bool *out){F *f=v;assert(owns(v,c));*out=false;return ev(f,'P');}
static bool force(void *v,Ref c,bool *out){F *f=v;assert(owns(v,c));*out=f->force;return ev(f,'F');}
static bool set_force(void *v,Ref c,bool b){F *f=v;assert(owns(v,c)&&!b);if(!ev(f,'f'))return false;f->force=b;return true;}
static bool camera_position(void *v,Ref c,V3 *out){F *f=v;assert(owns(v,c));*out=(V3){7,8,9};return ev(f,'p');}
static bool set_prev3(void *v,Ref c,V3 p){F *f=v;assert(owns(v,c)&&p.x==7&&p.y==8&&p.z==9);return ev(f,'v');}
static bool get_dest(void *v,Ref c,V3 *out){F *f=v;assert(owns(v,c));*out=f->dest;return ev(f,'d');}
static bool offset(void *v,Ref c,V2 *out){F *f=v;assert(owns(v,c));*out=(V2){0};return ev(f,'o');}
static bool to3(void *v,V2 p,V3 *out){F *f=v;*out=(V3){p.x,p.y,0};return ev(f,'3');}
static bool add3(void *v,V3 a,V3 b,V3 *out){F *f=v;*out=(V3){a.x+b.x,a.y+b.y,a.z+b.z};return ev(f,'+');}
static bool set_pos(void *v,Ref c,V3 p){F *f=v;assert(owns(v,c)&&p.x==f->dest.x&&p.y==f->dest.y&&p.z==f->dest.z);if(!ev(f,'X'))return false;++f->snaps;return true;}
static bool set_offset(void *v,Ref c,V2 p){F *f=v;assert(owns(v,c)&&p.x==0&&p.y==0);return ev(f,'O');}
static bool move(void *v,Ref c,float dt){F *f=v;assert(owns(v,c)&&dt==1);if(!ev(f,'m'))return false;++f->moves;return true;}
static bool targets(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=ref(f,4);return ev(f,'G');}
static bool targets_count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,4)));*out=1;return ev(f,'N');}
static bool wp(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=f->waypoints?ref(f,5):(Ref){0};return ev(f,'W');}
static bool size(void *v,Ref c,V2 *out){F *f=v;assert(owns(v,c));*out=(V2){4,4};return ev(f,'S');}
static bool zoom(void *v,Ref c,float *out){F *f=v;assert(owns(v,c));*out=1;return ev(f,'Z');}
static bool div2(void *v,V2 a,float s,V2 *out){F *f=v;*out=(V2){a.x/s,a.y/s};return ev(f,'/');}
static bool line(void *v,Ref c,float p){F *f=v;assert(owns(v,c));if(!ev(f,'l'))return false;f->line=p;return true;}
static bool get_path(void *v,Ref c,V2 *out){F *f=v;assert(owns(v,c));*out=f->path;return ev(f,'q');}
static bool set_prev(void *v,Ref c,V2 p){F *f=v;assert(owns(v,c));if(!ev(f,'r'))return false;f->prev=p;return true;}
static bool get_prev(void *v,Ref c,V2 *out){F *f=v;assert(owns(v,c));*out=f->prev;return ev(f,'R');}
static bool get_group(void *v,Ref c,V2 *out){F *f=v;assert(owns(v,c));*out=f->group;return ev(f,'g');}
static bool mode(void *v,Ref c,int32_t *out){F *f=v;assert(owns(v,c));*out=2;return ev(f,'M');}
static bool set_path(void *v,Ref c,V2 p){F *f=v;assert(owns(v,c));if(!ev(f,'Q'))return false;f->path=p;return true;}
static bool debug_settings(void *v,Ref *out){F *f=v;*out=ref(f,6);return ev(f,'j');}
static bool debug_camera(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,6)));*out=ref(f,7);return ev(f,'k');}
static bool debug_enabled(void *v,Ref a,bool *out){F *f=v;assert(eq(a,ref(f,7)));*out=false;return ev(f,'b');}
static bool block(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=(Ref){0};return ev(f,'B');}
static bool mul(void *v,V2 a,float s,V2 *out){F *f=v;*out=(V2){a.x*s,a.y*s};return ev(f,'*');}
static bool sub(void *v,V2 a,V2 b,V2 *out){F *f=v;*out=(V2){a.x-b.x,a.y-b.y};return ev(f,'-');}
static bool set_dest(void *v,Ref c,V3 p){F *f=v;assert(owns(v,c));if(!ev(f,'D'))return false;f->dest=p;return true;}
static bool ratio(void *v,Ref c,float r){F *f=v;assert(owns(v,c));if(!ev(f,'z'))return false;f->ratio=r;++f->ratio_writes;return true;}
static bool center(void *v,Ref c,V2 *out){F *f=v;assert(owns(v,c));*out=(V2){0};return ev(f,'e');}
static bool en(void *v,Ref l,Ref *out){F *f=v;assert(eq(l,ref(f,4)));*out=ref(f,8);f->entered=ev(f,'E');return f->entered;}
static bool next(void *v,Ref e,bool *more){F *f=v;assert(eq(e,ref(f,8)));*more=f->seen==0;if(*more)++f->seen;return ev(f,'n');}
static bool current(void *v,Ref e,Ref *out){F *f=v;assert(eq(e,ref(f,8)));*out=ref(f,9);return ev(f,'i');}
static bool dispose(void *v,Ref e){F *f=v;assert(eq(e,ref(f,8))&&!f->disposed);f->disposed=true;return ev(f,'x');}
static bool active(void *v,Ref a,bool *out){F *f=v;assert(eq(a,ref(f,9)));*out=true;return ev(f,'a');}
static bool should(void *v,Ref a,bool *out){F *f=v;assert(eq(a,ref(f,9)));*out=true;return ev(f,'t');}
static bool follow(void *v,Ref a,bool *has,V3 *out){F *f=v;assert(eq(a,ref(f,9)));*has=true;*out=(V3){4,2,0};return ev(f,'u');}
static bool as_iface(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,9)));*out=(Ref){0};return ev(f,'I');}
static bool to2(void *v,V3 a,V2 *out){F *f=v;*out=(V2){a.x,a.y};return ev(f,'2');}
static bool is3d(void *v,Ref a,bool *out){F *f=v;assert(eq(a,ref(f,2)));*out=false;return ev(f,'3');}
static bool add2(void *v,V2 a,V2 b,V2 *out){F *f=v;*out=(V2){a.x+b.x,a.y+b.y};return ev(f,'+');}
static bool set_group(void *v,Ref c,V2 p){F *f=v;assert(owns(v,c));if(!ev(f,'Y'))return false;f->group=p;++f->group_writes;return true;}
static bool zero(void *v,V2 *out){F *f=v;*out=(V2){0};return ev(f,'0');}
static bool clearp(void *v,Ref c){F *f=v;assert(owns(v,c));return ev(f,'1');}
static bool clearw(void *v,Ref c){F *f=v;assert(owns(v,c));f->weight_count=0;return ev(f,'2');}
static bool settings(void *v,Ref *out){F *f=v;*out=ref(f,10);return ev(f,'J');}
static bool screen(void *v,Ref a,V2 *out){F *f=v;assert(eq(a,ref(f,10)));*out=(V2){100,100};return ev(f,'K');}
static bool wlist(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,5)));*out=ref(f,11);return ev(f,'L');}
static bool wcount(void *v,Ref a,int32_t *out){F *f=v;assert(eq(a,ref(f,11)));*out=2;return ev(f,'n');}
static bool witem(void *v,Ref a,int32_t i,Ref *out){F *f=v;assert(eq(a,ref(f,11))&&i>=0&&i<2);*out=ref(f,12+i);return ev(f,(char)('4'+i));}
static bool wpos(void *v,Ref a,V2 *out){F *f=v;assert(eq(a,ref(f,12))||eq(a,ref(f,13)));*out=(V2){eq(a,ref(f,12))?0:10,0};return ev(f,'w');}
static bool wlength(void *v,Ref a,float *out){F *f=v;assert(eq(a,ref(f,5)));*out=10;return ev(f,'t');}
static bool dot(void *v,V2 a,V2 b,float *out){F *f=v;*out=a.x*b.x+a.y*b.y;return ev(f,'.');}
static bool length(void *v,V2 a,float *out){F *f=v;*out=sqrtf(a.x*a.x+a.y*a.y);return ev(f,'6');}
static bool smul(void *v,float a,V2 b,V2 *out){return mul(v,b,a,out);}
static bool sign(void *v,float a,int32_t *out){F *f=v;*out=(a>0)-(a<0);return ev(f,'7');}
static bool horizontal(void *v,Ref c,int32_t a){F *f=v;assert(owns(v,c)&&a==1);return ev(f,'8');}
static bool weighted(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=ref(f,14);return ev(f,'9');}
static bool positions(void *v,Ref c,Ref *out){F *f=v;assert(owns(v,c));*out=ref(f,15);return ev(f,'!');}
static bool debug_add(void *v,Ref a,V2 x){F *f=v;(void)x;assert(eq(a,ref(f,14))||eq(a,ref(f,15)));if(!ev(f,'+'))return false;if(eq(a,ref(f,14)))++f->weight_count;return true;}
static bool debug_count(void *v,Ref a,int32_t *out){F *f=v;assert(eq(a,ref(f,14)));*out=f->weight_count;return ev(f,'?');}
static bool bind(F *f,bool wrong_context){
 MarvelOriginalBeatEmUpUpdateOps d={.ctx=f,.owns_camera=owns,.set_force_reset=set_force,.get_targets=targets,.targets_count=targets_count,.get_waypoints=wp};
 MarvelOriginalCameraUpdateOps b={.ctx=f,.owns_camera=owns,.get_active_scene=scene,.get_speed_ratio=speed,.get_cheat_manager=cheat_mgr,.get_cheat_value=cheat,.get_follow_pause=pause,.get_force_reset=force,.set_force_reset=set_force,.get_position=camera_position,.set_previous_position=set_prev3,.get_dest_position=get_dest,.get_dest_follow_offset=offset,.source_to_vector3=to3,.source_vector3_add=add3,.set_position=set_pos,.set_current_follow_offset=set_offset,.apply_camera_movement=move};
 MarvelOriginalBeatEmUpClampOps t={.ctx=f,.owns_camera=owns,.get_current_cutscene=cutscene,.get_takeover_camera=takeover};
 MarvelOriginalCameraTargetPositionOps p={.ctx=f,.owns_camera=owns,.get_size=size,.get_zoom=zoom,.vector2_divide=div2,.get_waypoints=wp,.get_targets=targets,.targets_count=targets_count,.write_line_drag_ratio=line,.get_pos_on_path=get_path,.set_previous_pos_on_path=set_prev,.get_previous_pos_on_path=get_prev,.get_group_target_position=get_group,.get_projection_mode=mode,.set_pos_on_path=set_path,.get_debug_settings=debug_settings,.get_camera_debug=debug_camera,.debug_enabled=debug_enabled,.get_camera_block=block,.vector2_multiply=mul,.vector2_subtract=sub,.to_vector3=to3,.set_dest_position=set_dest,.set_path_ratio=ratio,.get_position=camera_position};
 MarvelOriginalCameraGroupTargetOps g={.ctx=f,.owns_camera=owns,.get_center=center,.get_targets=targets,.get_enumerator=en,.move_next=next,.get_current=current,.dispose=dispose,.get_active=active,.should_camera_target=should,.get_camera_follow_position=follow,.as_body_component_owner=as_iface,.to_vector2=to2,.get_active_scene=scene,.get_scene_is_3d=is3d,.vector2_add=add2,.vector2_divide=div2,.set_group_target_position=set_group,.get_projection_mode=mode};
 MarvelOriginalClosestProjectionOps c={.entry={.ctx=wrong_context?(void*)&f->ids:f,.owns_camera=owns,.get_waypoints=wp,.vector2_zero=zero,.clear_debug_positions=clearp,.clear_debug_weighted_positions=clearw,.get_engine_settings=settings,.get_game_resolution=screen},.get_waypoint_list=wlist,.waypoint_count=wcount,.waypoint_item=witem,.waypoint_position=wpos,.get_waypoint_length=wlength,.vector2_subtract=sub,.vector2_add=add2,.scalar_multiply_vector2=smul,.vector2_dot=dot,.vector2_length=length,.math_sign=sign,.set_horizontal_direction=horizontal,.get_debug_weighted=weighted,.get_debug_positions=positions,.vector2_multiply_scalar=mul,.debug_add=debug_add,.debug_count=debug_count};
 return marvel_original_camera_composition_bind(&f->c,ref(f,0),owns_body,&d,&b,&t,&p,&g,&c);
}
static unsigned run(F initial,bool use_path,bool takeover_flag)
{
 F f=initial;assert(bind(&f,false));
 assert(marvel_original_camera_composition_update(&f.c,ref(&f,0),1)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(takeover_flag)assert(!f.snaps&&!f.moves&&!strcmp(f.trace,"CCTf"));
 else if(use_path)assert(f.snaps==1&&f.group_writes==1&&f.ratio_writes==1&&fabsf(f.ratio-.4f)<.0001f&&f.dest.x==2&&f.dest.y==-2&&f.disposed);
 else assert(f.snaps==1&&!f.group_writes&&!f.ratio_writes&&f.dest.x==7&&f.dest.y==8&&f.dest.z==9);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=initial;t.fail_at=i;assert(bind(&t,false));
 assert(marvel_original_camera_composition_update(&t.c,ref(&t,0),1)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strncmp(t.trace,f.trace,i));
 if(t.entered){assert(t.disposed);}++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true,.force=true,.cutscene=true,.takeover=true,.denied_body=-1},false,true);
 passed+=run((F){.own=true,.force=true,.denied_body=-1},false,false);
 passed+=run((F){.own=true,.force=true,.waypoints=true,.denied_body=-1},true,false);
 F f={.own=true,.denied_body=-1};assert(!bind(&f,true)&&!f.c.bound);++passed;
 f=(F){.own=true,.denied_body=-1};assert(bind(&f,false));Ref stale=ref(&f,0);stale.lifetime++;
 assert(marvel_original_camera_composition_update(&f.c,stale,1)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);++passed;
 f=(F){.own=true,.force=true,.waypoints=true,.denied_body=MARVEL_ORIGINAL_CAMERA_CLOSEST_4131};assert(bind(&f,false));
 assert(marvel_original_camera_composition_update(&f.c,ref(&f,0),1)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.group_writes==1&&!f.snaps&&!f.ratio_writes);++passed;
 f=(F){.own=true,.force=true,.waypoints=true,.denied_body=-1,.revoke_event='4'};assert(bind(&f,false));
 assert(marvel_original_camera_composition_update(&f.c,ref(&f,0),1)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.group_writes==1&&!f.snaps&&!f.ratio_writes&&f.trace[f.used-1]=='4');++passed;
 printf("PASS %u original camera composition cases\n",passed);return 0;
}

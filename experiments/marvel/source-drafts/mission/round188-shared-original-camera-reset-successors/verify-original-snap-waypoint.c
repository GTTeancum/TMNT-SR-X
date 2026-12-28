#include "marvel_original_camera_reset_successors.h"
#define main verify_prior_composition
#include "../round185-shared-original-camera-composition/verify-original-camera-composition.c"
#undef main
typedef struct Test {F f;bool moves;unsigned force_writes,segment_writes,base_pos,at_ratio;int32_t segment;V2 requested_position;} Test;
static bool moves_on(void*v,Ref r,bool*out){Test*t=v;assert(eq(r,ref(v,1)));*out=t->moves;return ev(v,'U');}
static bool force_true(void*v,Ref c,bool b){Test*t=v;assert(owns(v,c)&&b);if(!ev(v,'f'))return false;t->force_writes++;return true;}
static bool get_ratio(void*v,Ref c,float*out){F*f=v;assert(owns(v,c));*out=f->ratio;return ev(v,'j');}
static bool at_ratio(void*v,Ref w,float r,V2*out){Test*t=v;assert(eq(w,ref(v,5))&&fabsf(r-.4f)<.0001f);if(!ev(v,'A'))return false;t->at_ratio++;*out=(V2){4,0};return true;}
static bool bpos(void*v,Ref c,V2 p){Test*t=v;assert(owns(v,c)&&p.x==2&&p.y==-2);if(!ev(v,'B'))return false;t->base_pos++;t->requested_position=p;return true;}
static bool segments(void*v,Ref w,Ref*out){assert(eq(w,ref(v,5)));*out=ref(v,16);return ev(v,'V');}
static bool scount(void*v,Ref r,int32_t*out){assert(eq(r,ref(v,16)));*out=3;return ev(v,'c');}
static bool lratio(void*v,Ref c,float*out){F*f=v;assert(owns(v,c));*out=f->line;return ev(v,'i');}
static bool sitem(void*v,Ref r,int32_t i,Ref*out){assert(eq(r,ref(v,16))&&i>=0&&i<3);*out=ref(v,17+i);return ev(v,(char)('q'+i));}
static bool sstart(void*v,Ref r,float*out){if(eq(r,ref(v,19)))*out=.8f;else if(eq(r,ref(v,18)))*out=.3f;else{assert(eq(r,ref(v,17)));*out=0;}return ev(v,'R');}
static bool sseg(void*v,Ref c,int32_t i){Test*t=v;assert(owns(v,c)&&i==1);if(!ev(v,'s'))return false;t->segment=i;t->segment_writes++;return true;}
static bool one_waypoint(void*v,Ref r,int32_t*out){assert(eq(r,ref(v,11)));*out=1;return ev(v,'1');}
static bool norm(void*v,V2 p,V2*out){float l=sqrtf(p.x*p.x+p.y*p.y);*out=(V2){p.x/l,p.y/l};return ev(v,'N');}
static MarvelOriginalCameraSnapWaypointOps make_ops(Test*t){
 assert(bind(&t->f,false));t->f.c.closest.vector2_normalize=norm;
 return (MarvelOriginalCameraSnapWaypointOps){t,owns,wp,cutscene,takeover,moves_on,zero,force_true,line,ratio,get_ratio,at_ratio,set_path,size,zoom,div2,get_path,mul,sub,bpos,camera_position,set_dest,segments,scount,lratio,sitem,sstart,sseg};
}
int main(void){
 Test seed={.f={.own=true,.waypoints=true,.denied_body=-1}},t=seed;MarvelOriginalCameraSnapWaypointOps o=make_ops(&t);Ref c=ref(&t.f,0);
 assert(marvel_original_beatemup_snap_to_closest_waypoint(c,&o,&t.f.c,(V2){4,2})==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 assert(t.force_writes==1&&t.segment_writes==1&&t.segment==1&&t.base_pos==1&&t.at_ratio==1&&t.f.group_writes==1&&t.f.disposed&&t.f.dest.x==7);
 unsigned n=1;
 for(unsigned i=1;i<=t.f.used;i++){Test x=seed;x.f.fail_at=i;o=make_ops(&x);assert(marvel_original_beatemup_snap_to_closest_waypoint(ref(&x.f,0),&o,&x.f.c,(V2){4,2})==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);if(x.f.entered)assert(x.f.disposed);n++;}
 t=(Test){.f={.own=true,.denied_body=-1}};o=make_ops(&t);assert(marvel_original_beatemup_snap_to_closest_waypoint(ref(&t.f,0),&o,NULL,(V2){4,2})==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(t.f.trace,"W"));n++;
 t=(Test){.f={.own=true,.waypoints=true,.cutscene=true,.takeover=true,.denied_body=-1},.moves=true};o=make_ops(&t);assert(marvel_original_beatemup_snap_to_closest_waypoint(ref(&t.f,0),&o,NULL,(V2){4,2})==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(t.f.trace,"WCCTCU"));n++;
 t=seed;o=make_ops(&t);t.f.denied_body=MARVEL_ORIGINAL_CAMERA_CLOSEST_4131;assert(marvel_original_beatemup_snap_to_closest_waypoint(ref(&t.f,0),&o,&t.f.c,(V2){4,2})==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!t.force_writes);n++;
 t=seed;o=make_ops(&t);t.f.c.closest.waypoint_count=one_waypoint;
 assert(marvel_original_beatemup_snap_to_closest_waypoint(ref(&t.f,0),&o,&t.f.c,(V2){4,2})==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!t.force_writes&&!t.base_pos&&!t.at_ratio&&!t.f.group_writes);n++;
 t=seed;o=make_ops(&t);t.f.denied_body=MARVEL_ORIGINAL_CAMERA_GROUP_12955;
 assert(marvel_original_beatemup_snap_to_closest_waypoint(ref(&t.f,0),&o,&t.f.c,(V2){4,2})==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&t.force_writes==1&&t.base_pos==1&&!t.f.group_writes&&!t.segment_writes);n++;
 printf("PASS %u original snap waypoint cases\n",n);
}

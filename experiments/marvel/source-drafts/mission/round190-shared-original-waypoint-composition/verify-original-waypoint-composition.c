#include "marvel_original_waypoint_composition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef MarvelOriginalScreenVec2 V2;
typedef struct F {
 MarvelOriginalWaypointComposition c;int id[20];bool own,no_waypoint,deny_waypoint,deny_line,deny_snap,revoke,wrong_waypoint;
 unsigned calls,writes,forbidden,fail;V2 path;unsigned read_count;
} F;
static Ref ref(F*f,int n){return (Ref){&f->id[n],(uint64_t)n+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,0));}
static bool own_wp(void*v,Ref r){F*f=v;return f->own&&(eq(r,ref(f,1))||eq(r,ref(f,2)));}
static bool body(void*v,Ref camera,MarvelOriginalCameraMethodBody b){(void)b;return owns(v,camera);}
static bool wpbody(void*v,Ref camera,Ref r,MarvelOriginalWaypointMethodBody b){F*f=v;if(!owns(v,camera))return false;if(b==MARVEL_ORIGINAL_WAYPOINT_POS_AT_RATIO_17235)return !f->deny_waypoint&&own_wp(v,r)&&!f->wrong_waypoint;return eq(camera,r)&&(b==MARVEL_ORIGINAL_WAYPOINT_LINE_DRAG_4129?!f->deny_line:!f->deny_snap);}
static bool visit(F*f){return ++f->calls!=f->fail;}
static bool waypoint(void*v,Ref c,Ref*out){F*f=v;assert(owns(v,c));*out=f->no_waypoint?(Ref){0}:ref(f,1);return visit(v);}
static bool list(void*v,Ref w,Ref*out){F*f=v;assert(own_wp(v,w));*out=ref(f,eq(w,ref(f,1))?3:4);++f->read_count;return visit(v);}
static bool count(void*v,Ref l,int32_t*out){F*f=v;assert(eq(l,ref(f,3))||eq(l,ref(f,4)));*out=2;return visit(v);}
static bool segs(void*v,Ref w,Ref*out){F*f=v;assert(own_wp(v,w));*out=ref(f,eq(w,ref(f,1))?5:6);return visit(v);}
static bool seg(void*v,Ref l,int32_t n,Ref*out){F*f=v;assert(!n&&(eq(l,ref(f,5))||eq(l,ref(f,6))));*out=ref(f,eq(l,ref(f,5))?7:8);return visit(v);}
static bool start(void*v,Ref r,float*out){F*f=v;assert(eq(r,ref(f,7))||eq(r,ref(f,8)));*out=0;if(f->revoke)f->deny_waypoint=true;return visit(v);}
static bool end(void*v,Ref r,float*out){F*f=v;assert(eq(r,ref(f,7))||eq(r,ref(f,8)));*out=1;return visit(v);}
static bool length(void*v,Ref r,float*out){F*f=v;assert(eq(r,ref(f,7))||eq(r,ref(f,8)));*out=eq(r,ref(f,7))?10:20;return visit(v);}
static bool dir(void*v,Ref r,V2*out){F*f=v;assert(eq(r,ref(f,7))||eq(r,ref(f,8)));*out=(V2){1,0};return visit(v);}
static bool multiply(void*v,V2 a,float d,V2*out){*out=(V2){a.x*d,a.y*d};return visit(v);}
static bool item(void*v,Ref l,int32_t i,Ref*out){F*f=v;assert(!i&&(eq(l,ref(f,3))||eq(l,ref(f,4))));*out=ref(f,eq(l,ref(f,3))?9:10);return visit(v);}
static bool pos(void*v,Ref r,V2*out){F*f=v;assert(eq(r,ref(f,9))||eq(r,ref(f,10)));*out=eq(r,ref(f,9))?(V2){100,200}:(V2){300,400};return visit(v);}
static bool add(void*v,V2 x,V2 y,V2*out){*out=(V2){x.x+y.x,x.y+y.y};return visit(v);}
static bool zero(void*v,V2*out){*out=(V2){0};return visit(v);}
static bool store(void*v,Ref c,V2 p){F*f=v;assert(owns(v,c));if(!visit(v))return false;f->path=p;f->writes++;return true;}
static bool forbidden(void*v,Ref r,float ratio,V2*out){F*f=v;(void)r;(void)ratio;(void)out;f->forbidden++;return false;}
static bool bind(F*f,bool wrong){
 MarvelOriginalBeatEmUpUpdateOps d={.ctx=f,.owns_camera=owns};
 MarvelOriginalCameraUpdateOps b={.ctx=f,.owns_camera=owns};
 MarvelOriginalBeatEmUpClampOps t={.ctx=f,.owns_camera=owns};
 MarvelOriginalCameraTargetPositionOps target={.ctx=f,.owns_camera=owns,.get_waypoints=waypoint,.waypoint_pos_at_ratio=forbidden,.set_pos_on_path=store};
 MarvelOriginalCameraGroupTargetOps group={.ctx=f,.owns_camera=owns};
 MarvelOriginalClosestProjectionOps closest={.entry={.ctx=f,.owns_camera=owns}};
 assert(marvel_original_camera_composition_bind(&f->c.camera,ref(f,0),body,&d,&b,&t,&target,&group,&closest));
 MarvelOriginalWaypointPositionRatioOps w={wrong?(void*)&f->id:f,own_wp,list,count,item,pos,segs,seg,start,end,length,dir,multiply,add,zero};
 MarvelOriginalCameraLineDragOps line={.ctx=f,.owns_camera=owns,.get_pos_at_ratio=forbidden};
 MarvelOriginalCameraSnapWaypointOps snap={.ctx=f,.owns=owns,.get_waypoints=waypoint,.get_pos_at_ratio=forbidden};
 return marvel_original_waypoint_composition_bind(&f->c,wpbody,&w,&line,&snap);
}
int main(void){
 F f={.own=true};assert(bind(&f,false));unsigned n=1;Ref camera=ref(&f,0);
 assert(marvel_original_target_position_at_ratio(camera,&f.c.camera.target,.5f)&&f.path.x==105&&f.path.y==200&&f.writes==1&&f.read_count==2);n++;
 unsigned count_calls=f.calls;
 for(unsigned i=1;i<=count_calls;i++){F q={.own=true,.fail=i};assert(bind(&q,false));assert(!marvel_original_target_position_at_ratio(ref(&q,0),&q.c.camera.target,.5f)&&!q.writes&&!q.forbidden);n++;}
 const MarvelOriginalCameraLineDragOps *line=NULL;assert(f.c.camera.closest.entry.bind_line_drag(&f,camera,&line)&&line==&f.c.line);
 assert(line->get_pos_at_ratio==f.c.camera.target.waypoint_pos_at_ratio&&line->get_pos_at_ratio==f.c.snap.get_pos_at_ratio);n++;
 V2 p={0};assert(line->get_pos_at_ratio(&f,ref(&f,2),.5f,&p)&&p.x==310&&p.y==400);n++;
 assert(f.c.snap.get_pos_at_ratio(&f,ref(&f,1),.25f,&p)&&p.x==102.5f&&p.y==200&&!f.forbidden);n++;
 f.deny_line=true;line=NULL;assert(!f.c.camera.closest.entry.bind_line_drag(&f,camera,&line)&&!line);n++;
 f.deny_snap=true;assert(marvel_original_waypoint_composition_snap(&f.c,camera,(V2){0})==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE);n++;
 f.deny_snap=false;f.no_waypoint=true;assert(marvel_original_waypoint_composition_snap(&f.c,camera,(V2){0})==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);n++;
 unsigned old=f.calls;f.deny_waypoint=true;p=(V2){-4,-5};assert(!f.c.snap.get_pos_at_ratio(&f,ref(&f,1),.5f,&p)&&p.x==-4&&f.calls==old);n++;
 f.deny_waypoint=false;f.revoke=true;assert(!f.c.snap.get_pos_at_ratio(&f,ref(&f,1),.5f,&p)&&p.x==-4&&f.calls>old);n++;
 f=(F){.own=true};assert(bind(&f,false));Ref stale=ref(&f,1);stale.lifetime++;assert(!f.c.line.get_pos_at_ratio(&f,stale,.5f,&p)&&!f.calls);n++;
 f.wrong_waypoint=true;assert(!f.c.line.get_pos_at_ratio(&f,ref(&f,1),.5f,&p)&&!f.calls);n++;
 f=(F){.own=true};assert(!bind(&f,true)&&!f.c.bound&&f.c.camera.target.waypoint_pos_at_ratio==forbidden);n++;
 printf("PASS %u shared waypoint composition cases\n",n);
}

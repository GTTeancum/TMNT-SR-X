#include "marvel_original_camera_closest_projection.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef MarvelOriginalScreenVec2 V;
typedef struct F {
 int ids[16];bool own,no_waypoints,enum_entered,enum_disposed;
 unsigned used,fail_at,count,weight_n,position_n,enum_i,sign_writes,clears;
 V points[4],weighted[4],positions[4];
 float length,res_x,res_y;MarvelOriginalCameraLineDragOps line;
 char trace[1024];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref c){F *f=v;return f->own&&eq(c,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail_at;}
static bool wp(void *v,Ref c,Ref *out){F *f=v;assert(owns(f,c));*out=f->no_waypoints?(Ref){0}:ref(f,1);return ev(f,'W');}
static bool zero(void *v,V *out){F *f=v;*out=(V){0};return ev(f,'0');}
static bool clear_p(void *v,Ref c){F *f=v;assert(owns(f,c));if(!ev(f,'x'))return false;f->position_n=0;++f->clears;return true;}
static bool clear_w(void *v,Ref c){F *f=v;assert(owns(f,c));if(!ev(f,'y'))return false;f->weight_n=0;++f->clears;return true;}
static bool settings(void *v,Ref *out){F *f=v;*out=ref(f,2);return ev(f,'S');}
static bool resolution(void *v,Ref s,V *out){F *f=v;assert(eq(s,ref(f,2)));*out=(V){f->res_x,f->res_y};return ev(f,'R');}
static bool list(void *v,Ref w,Ref *out){F *f=v;assert(eq(w,ref(f,1)));*out=ref(f,3);return ev(f,'L');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,3)));*out=f->count;return ev(f,'N');}
static bool item(void *v,Ref l,int32_t i,Ref *out){F *f=v;assert(eq(l,ref(f,3))&&i>=0&&(unsigned)i<f->count);*out=ref(f,4+i);return ev(f,(char)('a'+i));}
static bool position(void *v,Ref p,V *out){F *f=v;for(unsigned i=0;i<f->count;++i)if(eq(p,ref(f,4+i))){*out=f->points[i];return ev(f,'P');}assert(false);return false;}
static bool waylen(void *v,Ref w,float *out){F *f=v;assert(eq(w,ref(f,1)));*out=f->length;return ev(f,'T');}
static bool ctor(void *v,float x,float y,V *out){F *f=v;*out=(V){x,y};return ev(f,'c');}
static bool compmul(void *v,V a,V b,V *out){F *f=v;*out=(V){a.x*b.x,a.y*b.y};return ev(f,'k');}
static bool sub(void *v,V a,V b,V *out){F *f=v;*out=(V){a.x-b.x,a.y-b.y};return ev(f,'-');}
static bool add(void *v,V a,V b,V *out){F *f=v;*out=(V){a.x+b.x,a.y+b.y};return ev(f,'+');}
static bool mul(void *v,V a,float s,V *out){F *f=v;*out=(V){a.x*s,a.y*s};return ev(f,'*');}
static bool smul(void *v,float s,V a,V *out){F *f=v;*out=(V){a.x*s,a.y*s};return ev(f,'m');}
static bool div2(void *v,V a,float s,V *out){F *f=v;*out=(V){a.x/s,a.y/s};return ev(f,'/');}
static bool dot(void *v,V a,V b,float *out){F *f=v;*out=a.x*b.x+a.y*b.y;return ev(f,'.');}
static bool length(void *v,V a,float *out){F *f=v;*out=sqrtf(a.x*a.x+a.y*a.y);return ev(f,'F');}
static bool normalize(void *v,V a,V *out){F *f=v;float l=sqrtf(a.x*a.x+a.y*a.y);*out=(V){a.x/l,a.y/l};return ev(f,'n');}
static bool neq(void *v,V a,V b,bool *out){F *f=v;*out=a.x!=b.x||a.y!=b.y;return ev(f,'!');}
static bool sign(void *v,float x,int32_t *out){F *f=v;*out=(x>0)-(x<0);return ev(f,'s');}
static bool direction(void *v,Ref c,int32_t s){F *f=v;assert(owns(f,c)&&s>=-1&&s<=1);if(!ev(f,'h'))return false;++f->sign_writes;return true;}
static bool weighted(void *v,Ref c,Ref *out){F *f=v;assert(owns(f,c));*out=ref(f,10);return ev(f,'Q');}
static bool positions(void *v,Ref c,Ref *out){F *f=v;assert(owns(f,c));*out=ref(f,11);return ev(f,'B');}
static bool debug_add(void *v,Ref l,V p){F *f=v;if(!ev(f,'A'))return false;if(eq(l,ref(f,10))){assert(f->weight_n<4);f->weighted[f->weight_n++]=p;}else {assert(eq(l,ref(f,11))&&f->position_n<4);f->positions[f->position_n++]=p;}return true;}
static bool debug_count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,10)));*out=f->weight_n;return ev(f,'K');}
static bool en(void *v,Ref l,Ref *out){F *f=v;assert(eq(l,ref(f,10)));*out=ref(f,12);f->enum_entered=ev(f,'E');return f->enum_entered;}
static bool next(void *v,Ref e,bool *out){F *f=v;assert(eq(e,ref(f,12)));*out=f->enum_i<f->weight_n;return ev(f,'M');}
static bool current(void *v,Ref e,V *out){F *f=v;assert(eq(e,ref(f,12))&&f->enum_i<f->weight_n);*out=f->weighted[f->enum_i++];return ev(f,'I');}
static bool dispose(void *v,Ref e){F *f=v;assert(eq(e,ref(f,12))&&!f->enum_disposed);f->enum_disposed=true;return ev(f,'D');}
static bool line_center(void *v,Ref c,V *out){F *f=v;assert(owns(f,c));*out=(V){2,3};return ev(f,'J');}
static bool line_ratio(void *v,Ref c,float *out){F *f=v;assert(owns(f,c));*out=.25f;return ev(f,'r');}
static bool line_count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,3)));*out=0;return ev(f,'q');}
static bool line_store(void *v,Ref c,float ratio){F *f=v;assert(owns(f,c)&&ratio==.25f);return ev(f,'j');}
static bool bind_line(void *v,Ref c,const MarvelOriginalCameraLineDragOps **out){F *f=v;assert(owns(f,c));*out=&f->line;return true;}
static MarvelOriginalClosestProjectionOps ops(F *f){
 f->line=(MarvelOriginalCameraLineDragOps){.ctx=f,.owns_camera=owns,.get_center_pos=line_center,.get_path_ratio=line_ratio,.get_waypoints=wp,.get_segment_info=list,.segment_count=line_count,.set_line_ratio=line_store};
 return (MarvelOriginalClosestProjectionOps){.entry={.ctx=f,.owns_camera=owns,.get_waypoints=wp,.vector2_zero=zero,.clear_debug_positions=clear_p,.clear_debug_weighted_positions=clear_w,.get_engine_settings=settings,.get_game_resolution=resolution,.bind_line_drag=bind_line},
 .get_waypoint_list=list,.waypoint_count=count,.waypoint_item=item,.waypoint_position=position,.get_waypoint_length=waylen,.vector2_ctor=ctor,.vector2_component_multiply=compmul,.vector2_subtract=sub,.vector2_add=add,.vector2_multiply_scalar=mul,.scalar_multiply_vector2=smul,.vector2_divide_scalar=div2,.vector2_dot=dot,.vector2_length=length,.vector2_normalize=normalize,.vector2_not_equal=neq,.math_sign=sign,.set_horizontal_direction=direction,.get_debug_weighted=weighted,.get_debug_positions=positions,.debug_add=debug_add,.debug_count=debug_count,.debug_enumerator=en,.debug_next=next,.debug_current=current,.debug_dispose=dispose};
}
static unsigned run(F base,int32_t mode,bool debug,V requested,V expected,float expected_ratio,const char *trace)
{
 F f=base;MarvelOriginalClosestProjectionOps o=ops(&f);float r=999;V out={999,999};
 assert(marvel_original_beatemup_get_closest_pos(ref(&f,0),&o,requested,mode,&r,(V){1,1},1.0f,debug,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(trace&&strcmp(f.trace,trace)){fprintf(stderr,"expected %s\nactual %s\n",trace,f.trace);assert(false);}
 assert(fabsf(out.x-expected.x)<.0001f&&fabsf(out.y-expected.y)<.0001f&&fabsf(r-expected_ratio)<.0001f);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){F t=base;t.fail_at=i;o=ops(&t);r=999;out=(V){999,999};
 assert(marvel_original_beatemup_get_closest_pos(ref(&t,0),&o,requested,mode,&r,(V){1,1},1.0f,debug,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out.x==999&&out.y==999&&!strncmp(t.trace,f.trace,i));
 if(t.enum_entered)assert(t.enum_disposed);
 ++passed;}
 return passed;
}
int main(void){
 unsigned passed=0;
 F base={.own=true,.count=2,.points={{0,0},{10,0}},.length=10,.res_x=100,.res_y=80};
 passed+=run((F){.own=true,.no_waypoints=true},3,true,(V){5,3},(V){0,0},-FLT_MAX,"W0");
 passed+=run(base,0,false,(V){5,3},(V){2,3},.25f,"W0SRJrWWLqj");
 passed+=run(base,2,false,(V){5,3},(V){5,0},.5f,"W0SRFWLNWLaPWLbP-F-..m+-F0!shWLNWT");
 passed+=run(base,1,false,(V){5,3},(V){5,0},.5f,NULL);
 passed+=run(base,3,false,(V){5,3},(V){5,0},.5f,NULL);
 passed+=run(base,2,false,(V){20,3},(V){0,0},-FLT_MAX,NULL);
 passed+=run(base,1,false,(V){20,3},(V){10,0},1,NULL);
 passed+=run(base,3,false,(V){20,3},(V){10,0},1,NULL);
 passed+=run(base,99,false,(V){5,3},(V){0,0},-FLT_MAX,NULL);
 base.points[1]=(V){0,0};passed+=run(base,3,false,(V){5,3},(V){0,0},0,NULL);
 base=(F){.own=true,.count=3,.points={{0,0},{10,0},{10,10}},.length=20,.res_x=100,.res_y=80};
 passed+=run(base,2,false,(V){8,2},(V){8,0},.4f,NULL);
 /* Two weighted points and recursive mode1->2. At symmetric equal
  * distances, average lies at (9,1); strict nearest tie picks first. */
 passed+=run(base,1,true,(V){8,2},(V){9,0},.45f,NULL);
 passed+=run(base,2,true,(V){8,2},(V){9,0},.45f,NULL);
 passed+=run(base,3,true,(V){8,2},(V){10,1},.55f,NULL);
 printf("PASS %u original closest projection source cases\n",passed);return 0;
}

#include "marvel_original_waypoint_position_ratio.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef MarvelOriginalScreenVec2 V2;
typedef struct F {
 int id[12];bool own,gap,degenerate,change_list,change_start,change_count,invalid_segment;
 int32_t count;unsigned n,fail,list_reads,count_reads,sr,er,index_reads;
 char trace[160];
} F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void*v,Ref r){F*f=v;return f->own&&eq(r,ref(f,0));}
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool list(void*v,Ref r,Ref*out){F*f=v;assert(owns(v,r));*out=ref(f,1+(f->change_list?f->list_reads%2:0));++f->list_reads;return visit(f,'L');}
static bool count(void*v,Ref r,int32_t*out){F*f=v;assert(eq(r,ref(f,1))||eq(r,ref(f,2)));*out=f->change_count&&f->count_reads>0?1:f->count;++f->count_reads;return visit(f,'C');}
static bool segs(void*v,Ref r,Ref*out){F*f=v;assert(owns(v,r));*out=ref(f,3);return visit(f,'S');}
static bool seg(void*v,Ref r,int32_t i,Ref*out){F*f=v;assert(eq(r,ref(f,3))&&i>=0&&i<2);*out=f->invalid_segment?(Ref){0}:ref(f,4+i);f->index_reads++;return visit(f,(char)('0'+i));}
static bool start(void*v,Ref r,float*out){F*f=v;assert(eq(r,ref(f,4))||eq(r,ref(f,5)));*out=eq(r,ref(f,4))?0.0f:f->gap?.7f:.5f;if(f->change_start&&f->sr==1)*out=.1f;++f->sr;return visit(f,'s');}
static bool end(void*v,Ref r,float*out){F*f=v;assert(eq(r,ref(f,4))||eq(r,ref(f,5)));*out=eq(r,ref(f,4))?(f->degenerate?0.0f:f->gap?.3f:.5f):1.0f;++f->er;return visit(f,'e');}
static bool len(void*v,Ref r,float*out){F*f=v;assert(eq(r,ref(f,4))||eq(r,ref(f,5)));*out=eq(r,ref(f,4))?10:20;return visit(f,'l');}
static bool direction(void*v,Ref r,V2*out){F*f=v;assert(eq(r,ref(f,4))||eq(r,ref(f,5)));*out=eq(r,ref(f,4))?(V2){1,0}:(V2){0,1};return visit(f,'d');}
static bool mul(void*v,V2 x,float a,V2*out){F*f=v;*out=(V2){x.x*a,x.y*a};return visit(f,'m');}
static bool item(void*v,Ref r,int32_t i,Ref*out){F*f=v;assert(eq(r,ref(f,1))||eq(r,ref(f,2)));assert(i>=0&&i<2);*out=ref(f,6+i+(eq(r,ref(f,2))?2:0));return visit(f,'I');}
static bool pos(void*v,Ref r,V2*out){F*f=v;assert(eq(r,ref(f,6))||eq(r,ref(f,7))||eq(r,ref(f,8))||eq(r,ref(f,9)));*out=eq(r,ref(f,6))?(V2){100,200}:eq(r,ref(f,7))?(V2){110,200}:eq(r,ref(f,8))?(V2){300,400}:(V2){310,400};return visit(f,'P');}
static bool add(void*v,V2 a,V2 b,V2*out){F*f=v;*out=(V2){a.x+b.x,a.y+b.y};return visit(f,'A');}
static bool zero(void*v,V2*out){F*f=v;*out=(V2){0};return visit(f,'Z');}
static MarvelOriginalWaypointPositionRatioOps ops(F*f){return (MarvelOriginalWaypointPositionRatioOps){f,owns,list,count,item,pos,segs,seg,start,end,len,direction,mul,add,zero};}
static unsigned run(F seed,float ratio,V2 expected,const char*trace){
 F f=seed;MarvelOriginalWaypointPositionRatioOps o=ops(&f);V2 out={-99,-98};
 assert(marvel_original_waypoint_get_pos_at_ratio(ref(&f,0),&o,ratio,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(f.trace,trace)){fprintf(stderr,"got=%s expected=%s\n",f.trace,trace);assert(false);}
 if(isnan(expected.x))assert(isnan(out.x));else assert(fabsf(out.x-expected.x)<.0001f);
 if(isnan(expected.y))assert(isnan(out.y));else assert(fabsf(out.y-expected.y)<.0001f);
 unsigned passed=1;
 for(unsigned i=1;i<=f.n;++i){F x=seed;x.fail=i;o=ops(&x);out=(V2){-99,-98};assert(marvel_original_waypoint_get_pos_at_ratio(ref(&x,0),&o,ratio,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out.x==-99&&out.y==-98&&x.n==i&&!strncmp(x.trace,trace,i));passed++;}
 return passed;
}
int main(void){
 F seed={.own=true,.count=3};unsigned n=0;
 n+=run(seed,.25f,(V2){105,200},"LCS0sesesldmLIPA");
 n+=run(seed,.5f,(V2){110,200},"LCS0sesesldmLIPA");
 n+=run(seed,.75f,(V2){110,210},"LCS0seLCS1sesesldmLIPA");
 n+=run(seed,-7,(V2){100,200},"LCS0sesesldmLIPA");
 n+=run(seed,INFINITY,(V2){110,220},"LCS0seLCS1sesesldmLIPA");
 n+=run(seed,-INFINITY,(V2){100,200},"LCS0sesesldmLIPA");
 n+=run(seed,NAN,(V2){0},"LCS0sLCS1sLCZ");
 F f=seed;f.gap=true;n+=run(f,.5f,(V2){0},"LCS0seLCS1sLCZ");
 f=seed;f.count=0;n+=run(f,.2f,(V2){0},"LCZ");
 f=seed;f.count=1;n+=run(f,.2f,(V2){0},"LCZ");
 f=seed;f.change_count=true;n+=run(f,.75f,(V2){0},"LCS0seLCZ");
 f=seed;f.change_list=true;n+=run(f,.25f,(V2){305,400},"LCS0sesesldmLIPA");
 f=seed;f.change_start=true;n+=run(f,.25f,(V2){103,200},"LCS0sesesldmLIPA");
 f=seed;f.degenerate=true;n+=run(f,0,(V2){NAN,NAN},"LCS0sesesldmLIPA");
 V2 out={-99,-98};f=seed;f.invalid_segment=true;MarvelOriginalWaypointPositionRatioOps o=ops(&f);
 assert(marvel_original_waypoint_get_pos_at_ratio(ref(&f,0),&o,.25f,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&out.x==-99&&!strcmp(f.trace,"LCS0"));n++;
 f=seed;f.own=false;o=ops(&f);assert(marvel_original_waypoint_get_pos_at_ratio(ref(&f,0),&o,0,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);n++;
 f=seed;o=ops(&f);Ref stale=ref(&f,0);stale.lifetime++;assert(marvel_original_waypoint_get_pos_at_ratio(stale,&o,0,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);n++;
 printf("PASS %u original shared waypoint ratio cases\n",n);
}

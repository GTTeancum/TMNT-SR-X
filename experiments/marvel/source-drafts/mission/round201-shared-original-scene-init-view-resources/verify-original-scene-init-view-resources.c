#include "marvel_original_scene_init_view_resources.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;typedef MarvelOriginalScreenVec2 V2;
typedef struct F{
 int id[40];bool own,existing,missing_wipe,missing_only_hud,bad_dims,swap_wipe,stale_array;
 int32_t max[2],length[3];Ref arr[2],slots[3][3];unsigned settings_reads,max_reads,new_arrays,array_writes,renderer_reads,resolution_reads,ctors,item_writes,used,fail,wipe_reads;
 char trace[200];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void*v,const MarvelOriginalSceneInitPrefixRef*r){F*f=v;return f->own&&eq(r->scene,ref(f,0))&&eq(r->actual_init_occurrence,ref(f,1));}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static int array_index(F*f,Ref r){for(int i=0;i<3;i++)if(eq(r,ref(f,2+i)))return i;assert(false);return -1;}
static bool array(void*v,MarvelOriginalSceneViewArrayField k,Ref*out){F*f=v;assert(k==MARVEL_ORIGINAL_SCENE_HUD_VIEWS_1EFC||k==MARVEL_ORIGINAL_SCENE_WIPE_VIEWS_1EFD);
 if(k==MARVEL_ORIGINAL_SCENE_WIPE_VIEWS_1EFD){f->wipe_reads++;if(f->swap_wipe&&f->wipe_reads==3){f->arr[k]=ref(f,4);f->length[2]=f->length[1];}}
 *out=f->arr[k];return visit(f,k?'W':'H');}
static bool settings(void*v,Ref*out){F*f=v;*out=ref(f,5+(int)(f->settings_reads++%4));return visit(f,'S');}
static bool max_players(void*v,Ref s,int32_t*out){F*f=v;assert(eq(s,ref(f,5+(int)((f->settings_reads-1)%4)))&&f->max_reads<2);*out=f->max[f->max_reads++];return visit(f,'m');}
static bool new_array(void*v,int32_t n,Ref*out){F*f=v;assert(f->new_arrays<2&&n>=0&&n<=3);if(!visit(f,'N'))return false;f->length[f->new_arrays]=n;*out=ref(f,2+(int)f->new_arrays);f->new_arrays++;return true;}
static bool write_array(void*v,MarvelOriginalSceneViewArrayField k,Ref r){F*f=v;assert((unsigned)k==f->array_writes&&eq(r,ref(f,2+k)));if(!visit(f,'P'))return false;f->arr[k]=r;f->array_writes++;return true;}
static bool length(void*v,Ref r,int32_t*out){F*f=v;int i=array_index(f,r);assert(i>=1);*out=f->length[i];return visit(f,'L');}
static bool item(void*v,Ref r,int32_t i,Ref*out){F*f=v;int a=array_index(f,r);assert(i>=0);if(!visit(f,'I'))return false;if(i>=f->length[a])return false;*out=f->slots[a][i];return true;}
static bool renderer(void*v,Ref*out){F*f=v;*out=ref(f,9+(int)(f->renderer_reads++%3));return visit(f,'R');}
static bool device(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,9+(int)((f->renderer_reads-1)%3))));*out=ref(f,12+(int)((f->renderer_reads-1)%3));return visit(f,'D');}
static bool resolution(void*v,Ref s,V2*out){F*f=v;assert(eq(s,ref(f,5+(int)((f->settings_reads-1)%4))));*out=(f->resolution_reads++&1u)?(V2){111,480.9f}:(V2){f->bad_dims?NAN:640.9f,222};return visit(f,'r');}
static bool ctor(void*v,Ref d,MarvelOriginalSceneViewTargetArgs a,Ref*out){F*f=v;assert(eq(d,ref(f,12+(int)((f->renderer_reads-1)%3)))&&a.width==640&&a.height==480&&!a.mip_map&&!a.surface_format&&a.depth_format==2&&!a.multi_sample_count&&a.usage==1);if(!visit(f,'T'))return false;*out=ref(f,15+(int)f->ctors++);if(f->stale_array&&f->ctors==1)f->arr[MARVEL_ORIGINAL_SCENE_WIPE_VIEWS_1EFD]=ref(f,4);return true;}
static bool store(void*v,Ref r,int32_t i,Ref t){F*f=v;int a=array_index(f,r);assert(i>=0&&i<f->length[a]&&eq(t,ref(f,15+(int)f->item_writes)));if(!visit(f,'w'))return false;f->slots[a][i]=t;f->item_writes++;return true;}
static MarvelOriginalSceneInitViewOps ops(F*f){
 if(f->existing){f->arr[0]=ref(f,2);f->arr[1]=f->missing_wipe?(Ref){0}:ref(f,3);f->length[0]=2;f->length[1]=2;f->length[2]=2;
 f->slots[0][0]=ref(f,22);f->slots[1][0]=ref(f,23);f->slots[0][1]=f->missing_only_hud?(Ref){0}:ref(f,24);}
 return (MarvelOriginalSceneInitViewOps){f,owns,array,settings,max_players,new_array,write_array,length,item,renderer,device,resolution,ctor,store};
}
static MarvelOriginalSceneInitViewRangeResult run(F*f){MarvelOriginalSceneInitViewOps o=ops(f);MarvelOriginalSceneInitPrefixRef r={ref(f,0),ref(f,1)};return marvel_original_scene_init_view_range(&r,&o);}
static unsigned check(F seed,const char*trace,unsigned arrays,unsigned targets){
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_SCENE_VIEW_RANGE_CALLBACK_SEQUENCE_COMPLETE);
 if(strcmp(f.trace,trace)){fprintf(stderr,"got=%s\n",f.trace);assert(false);}
 assert(f.new_arrays==arrays&&f.array_writes==arrays&&f.ctors==targets&&f.item_writes==targets&&f.renderer_reads==targets&&f.resolution_reads==targets*2);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE&&x.used==i&&!strncmp(x.trace,trace,i));n++;}
 return n;
}
int main(void){
 unsigned n=check((F){.own=true,.max={1,0}},"HSmNPSmNPWLWIWRDSrSrTwHIHRDSrSrTwWL",2,2);
 n+=check((F){.own=true,.existing=true,.missing_only_hud=true},"HWLWIHIWLWIWRDSrSrTwHIHRDSrSrTwWL",0,2);
 n+=check((F){.own=true,.max={-1,-1}},"HSmNPSmNPWL",2,0);
 F f={.own=true,.existing=true,.missing_wipe=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE&&!f.new_arrays&&!f.ctors);n++;
 f=(F){.own=true,.max={0,1}};assert(run(&f)==MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE&&f.new_arrays==2&&f.ctors==3&&f.item_writes==3);n++;
 f=(F){.own=true,.max={0,0},.bad_dims=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE&&!f.ctors&&!f.item_writes&&f.resolution_reads==1);n++;
 f=(F){.own=true,.max={2147483647,0}};assert(run(&f)==MARVEL_ORIGINAL_SCENE_VIEW_RANGE_INCOMPLETE&&!f.new_arrays);n++;
 f=(F){.own=true,.existing=true,.stale_array=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_VIEW_RANGE_CALLBACK_SEQUENCE_COMPLETE&&f.slots[1][1].object==ref(&f,15).object&&!f.slots[2][1].object);n++;
 f=(F){.own=true,.max={0,0},.swap_wipe=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_VIEW_RANGE_CALLBACK_SEQUENCE_COMPLETE&&f.slots[2][0].object==ref(&f,15).object&&!f.slots[1][0].object);n++;
 f=(F){.own=true};MarvelOriginalSceneInitViewOps o=ops(&f);MarvelOriginalSceneInitPrefixRef r={ref(&f,0),ref(&f,1)};r.actual_init_occurrence.lifetime++;
 assert(marvel_original_scene_init_view_range(&r,&o)==MARVEL_ORIGINAL_SCENE_VIEW_RANGE_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original Scene.Init view callback-sequence cases (no actual resources/receipt)\n",n);
}

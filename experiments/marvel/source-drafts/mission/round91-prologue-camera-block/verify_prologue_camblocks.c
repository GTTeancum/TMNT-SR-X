/* Actual original source bytes + real host native Scene allocation/append.
 * All context/group source callbacks below are explicit test-only fixtures.
 * No group member body is fabricated to pass original ResetWave. */
#include "marvel_product_prologue_camblock.h"
#include "marvel_prologue_source_block_sort.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <float.h>
typedef struct Fixture {MarvelProloguePathActor*path;const MarvelStage01TypedCatalog*catalog;unsigned faults,messages,lookups,ratio_reads,states;} Fixture;
static bool gate(void*x,const MarvelProloguePhysicalCamBlock*b,MarvelPrologueCamBlockVisit v,unsigned r){(void)x;(void)b;return v&&r<=1;}
static bool base(void*x,MarvelProloguePhysicalCamBlock*b,MarvelPrologueCamBlockVisit v,float dt,SceneObject*s,int m,const void*p){(void)x;(void)dt;(void)s;(void)m;(void)p;if(v==MARVEL_PROLOGUE_BLOCK_INIT){b->native.obj.initialized=true;b->native.obj.disposed=false;b->native.obj.initialPos=b->native.obj.pos;}return true;}
static bool prefix(void*x,MarvelProloguePhysicalCamBlock*b){(void)x;const MarvelCookedObjectPrefix*a=&b->typed->common;b->native.obj.pos=(Vec3){a->x,a->y,a->z};b->native.obj.startActive=a->starts_active;return true;}
static bool false_value(void*x,const MarvelProloguePhysicalCamBlock*b,bool*out){(void)x;(void)b;*out=false;return true;}
static bool true_value(void*x,const MarvelProloguePhysicalCamBlock*b,bool*out){(void)x;(void)b;*out=true;return true;}
static bool wp(void*x,const MarvelProloguePhysicalCamBlock*b,MarvelProloguePathActor**out){Fixture*f=x;(void)b;*out=f->path;return true;}
static bool resolution(void*x,const MarvelProloguePhysicalCamBlock*b,float*w,float*h){Fixture*f=x;(void)b;++f->ratio_reads;*w=480;*h=270;return true;}
static bool add_state(void*x,MarvelProloguePhysicalCamBlock*b,unsigned i){Fixture*f=x;assert(i==b->state_count);++f->states;return true;}
static bool set_state(void*x,MarvelProloguePhysicalCamBlock*b,unsigned i){(void)x;b->native.state=(uint8_t)i;return true;}
static bool owns_state(void*x,const MarvelProloguePhysicalCamBlock*b,unsigned i,bool*out){(void)x;*out=b->native.state==i;return true;}
static bool player_count(void*x,const MarvelProloguePhysicalCamBlock*b,size_t*out){(void)x;(void)b;*out=1;return true;}
static bool cheat_value(void*x,const MarvelProloguePhysicalCamBlock*b,int*out){(void)x;(void)b;*out=0;return true;}
static bool max_players(void*x,const MarvelProloguePhysicalCamBlock*b,int*out){(void)x;(void)b;*out=4;return true;}
static bool bytes_eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));}
static bool lookup_group(void*x,const MarvelProloguePhysicalCamBlock*b,MarvelCookedBytes key,const void**out,const MarvelStage01TypedGroup**t){Fixture*f=x;(void)b;*out=NULL;*t=NULL;for(size_t i=0;i<f->catalog->group_count;++i)if(bytes_eq(f->catalog->groups[i].name,key)){assert(!*out);*out=*t=f->catalog->groups+i;}return true;}
static bool own_group(void*x,const MarvelProloguePhysicalCamBlock*b,const void*p,const MarvelStage01TypedGroup*g){(void)x;(void)b;return p==g;}
static bool no_group(void*x,const MarvelProloguePhysicalCamBlock*b,MarvelCookedBytes key){(void)x;(void)b;(void)key;return false;}
static bool group_count(void*x,const MarvelProloguePhysicalCamBlock*b,const void*p,size_t*n){(void)x;(void)b;*n=((const MarvelStage01TypedGroup*)p)->member_count;return true;}
static bool group_member(void*x,const MarvelProloguePhysicalCamBlock*b,const void*p,size_t i,MarvelCookedGuid*out){Fixture*f=x;(void)b;const MarvelStage01TypedGroup*g=p;assert(i<g->member_count);*out=f->catalog->members[g->first_member+i];return true;}
static bool lookup_data(void*x,const MarvelProloguePhysicalCamBlock*b,MarvelCookedGuid g,MarvelPrologueBlockMember*out){Fixture*f=x;(void)b;assert(marvel_stage01_typed_actor(f->catalog,g));++f->lookups;memset(out,0,sizeof *out);return true;}
static bool owns_member(void*x,const MarvelProloguePhysicalCamBlock*b,const MarvelPrologueBlockMember*m){(void)x;(void)b;(void)m;return false;}
static bool no_data(void*x,const MarvelProloguePhysicalCamBlock*b,MarvelCookedGuid g){(void)x;(void)b;(void)g;return false;}
static bool no_bool(void*x,const MarvelProloguePhysicalCamBlock*b,const MarvelPrologueBlockMember*m,bool*out){(void)x;(void)b;(void)m;(void)out;return false;}
static bool no_store(void*x,MarvelProloguePhysicalCamBlock*b,const MarvelPrologueBlockMember*m,bool v){(void)x;(void)b;(void)m;(void)v;return false;}
static bool no_message(void*x,MarvelProloguePhysicalCamBlock*b,const MarvelPrologueBlockMember*m,int msg){Fixture*f=x;(void)b;(void)m;(void)msg;++f->messages;return false;}
static bool no_pool(void*x,MarvelProloguePhysicalCamBlock*b,MarvelPrologueGroupId*g,size_t n){(void)x;(void)b;(void)g;(void)n;return false;}
static bool clear(void*x,MarvelProloguePhysicalCamBlock*b,MarvelPrologueCameraList*l){(void)x;(void)b;return l->count==0;}
static bool no_link(void*x,MarvelProloguePhysicalCamBlock*b,int m){(void)x;(void)b;(void)m;return false;}
static bool no_wave(void*x,const MarvelProloguePhysicalCamBlock*b,SceneObject*o){(void)x;(void)b;(void)o;return false;}
static bool no_added(void*x,MarvelProloguePhysicalCamBlock*b,SceneObject*o){(void)x;(void)b;(void)o;return false;}
static bool no_camera(void*x,const MarvelProloguePhysicalCamBlock*b,MarvelProloguePhysicalCamera**c){(void)x;(void)b;(void)c;return false;}
static bool no_trigger(void*x,MarvelProloguePhysicalCamBlock*b,MarvelProloguePhysicalCamera*c,bool*out){(void)x;(void)b;(void)c;(void)out;return false;}
static bool no_tick(void*x,MarvelProloguePhysicalCamBlock*b,float dt){(void)x;(void)b;(void)dt;return false;}
static void fault(void*x,MarvelProloguePhysicalCamBlock*b){Fixture*f=x;(void)b;++f->faults;}
static bool cmp(void*x,void*a,void*b,int*out){(void)x;return marvel_product_prologue_camblock_compare(a,b,out);}
static bool p_gate(void*x,const MarvelProloguePathActor*p,MarvelProloguePathVisit v){(void)x;(void)p;return v>0;}
static bool p_base(void*x,MarvelProloguePathActor*p,MarvelProloguePathVisit v,float dt,SceneObject*s,int m,const void*a){(void)x;(void)dt;(void)s;(void)m;(void)a;if(v==MARVEL_PROLOGUE_PATH_INIT){p->native.initialized=true;p->native.disposed=false;}return true;}
static bool p_prefix(void*x,MarvelProloguePathActor*p){(void)x;const MarvelCookedObjectPrefix*a=&p->typed->common;p->native.pos=(Vec3){a->x,a->y,a->z};p->native.startActive=a->starts_active;return true;}
static bool p_editor(void*x,const MarvelProloguePathActor*p,bool*out){(void)x;(void)p;*out=false;return true;}
static bool p_count(void*x,const MarvelProloguePathActor*p,size_t*out){(void)x;(void)p;(void)out;return false;}
static bool p_row(void*x,const MarvelProloguePathActor*p,size_t index,MarvelProloguePathActor**out){(void)x;(void)p;(void)index;(void)out;return false;}
static void p_fault(void*x,MarvelProloguePathActor*p){(void)x;(void)p;assert(!"unexpected source fixture failure");}
typedef struct SortFixture {unsigned comparisons;int log[32];} SortFixture;
static bool sort_cmp(void*x,void*a,void*b,int*out){SortFixture*f=x;int*aa=a,*bb=b;f->log[f->comparisons++]=(*aa)*10+*bb;*out=(*aa>*bb)-(*aa<*bb);return true;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*raw=malloc(n);assert(raw&&fread(raw,1,n,f)==(size_t)n&&!fclose(f));
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};MarvelCookedSceneData s={0};assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){raw,(size_t)n},&s)&&c.object_count==67);
 Scene*scene=calloc(1,sizeof *scene);MarvelProductPrologueLayer l={.catalog=&c,.scene=scene,.prepared=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT};Fixture t={.catalog=&c};
 MarvelProloguePathOps po={.ctx=&t,.owns_source=p_gate,.base_visit=p_base,.read_base_source=p_prefix,.read_editor=p_editor,.read_spawn_count=p_count,.read_spawn=p_row,.fault=p_fault};
 MarvelProloguePhysicalData pathdata={.typed=c.objects+3,.game_object_template="",.scene_owner="",.member=4,.incarnation=1,.saveable=true};MarvelPrologueLayerItem pi={0};l.constructing_row=pathdata.typed;
 assert(marvel_product_prologue_path_construct(&t.path,&l,&pathdata,&po,&pi)&&marvel_product_prologue_path_set_game_object(t.path)&&marvel_product_prologue_path_set_empty_template(t.path)&&marvel_product_prologue_path_append(t.path));
 MarvelPrologueCamBlockOps o={.ctx=&t,.owns_source=gate,.base_visit=base,.read_base_source=prefix,.read_serializing=false_value,.read_active_scene=true_value,.first_waypoint=wp,.read_resolution=resolution,.read_editor=false_value,.read_autoscroll_exists=false_value,.add_state=add_state,.set_state=set_state,.owns_state=owns_state,.read_authority=true_value,.read_remote_role=cheat_value,.read_player_count=player_count,.read_cheat10_active=false_value,.read_cheat10_value=cheat_value,.read_max_players=max_players,.lookup_group=lookup_group,.owns_group=own_group,.owns_missing_group=no_group,.group_count=group_count,.group_member=group_member,.lookup_data=lookup_data,.owns_member=owns_member,.owns_missing_data=no_data,.is_breakable=no_bool,.read_member_start_active=no_bool,.read_member_active=no_bool,.set_member_active=no_store,.set_member_start_active=no_store,.send_member_message=no_message,.add_instanced_group_pool=no_pool,.clear_refs=clear,.link_message=no_link,.owns_wave_object=no_wave,.send_wave_added=no_added,.read_current_camera=no_camera,.trigger_camera_block=no_trigger,.change_state=set_state,.tick_fsm=no_tick,.virtual_tail=base,.fault=fault};
 MarvelProloguePhysicalData d[8]={0};MarvelProloguePhysicalCamBlock*b[8]={0};size_t count=0,waves=0;
 for(size_t k=0;k<c.object_count;++k){const MarvelStage01TypedActor*a=c.objects+k;if(a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK)continue;assert(count<8);d[count]=(MarvelProloguePhysicalData){.typed=a,.game_object_template="",.scene_owner="",.member=k+1,.incarnation=1,.saveable=true};l.constructing_row=a;MarvelPrologueLayerItem i={0};
  assert(marvel_product_prologue_camblock_construct(b+count,&l,d+count,&o,&i)&&marvel_product_prologue_camblock_set_game_object(b[count])&&marvel_product_prologue_camblock_set_empty_template(b[count])&&marvel_product_prologue_camblock_append(b[count])&&marvel_product_prologue_camblock_owns(b[count],&i));
  assert(b[count]->end_count==0&&!b[count]->single_count&&b[count]->instance_zone.w==0&&b[count]->instance_zone.h==0);
  for(size_t j=0;j<b[count]->wave_count;++j){assert(!b[count]->waves[j].start_active);const void*p;const MarvelStage01TypedGroup*g;assert(lookup_group(&t,b[count],b[count]->waves[j].group.id,&p,&g)&&p&&g);
   for(size_t k2=0;k2<j;++k2)assert(!bytes_eq(b[count]->waves[j].group.id,b[count]->waves[k2].group.id));}
  waves+=b[count]->wave_count;++count;
 }
 assert(count==8&&waves==49&&scene->objectCount==9&&scene->levelCount==9);
 l.phase=MARVEL_PROLOGUE_LAYER_INIT;assert(marvel_product_prologue_path_visit(t.path,MARVEL_PROLOGUE_PATH_INIT,0,NULL,0,NULL));
 for(size_t j=0;j<count;++j)assert(marvel_product_prologue_camblock_init(b[j])&&b[j]->single_clear_visits==1&&b[j]->state_count==4);
 assert(t.states==32&&t.path->length==2310.f);
 l.phase=MARVEL_PROLOGUE_LAYER_RESET;
 for(size_t j=count;j>0;){--j;assert(marvel_product_prologue_camblock_reset(b[j],1)&&!b[j]->duplicate_count&&b[j]->native.state==0);}
 void*sorted[8];for(size_t i=0;i<8;++i)sorted[i]=b[i];unsigned old=t.ratio_reads;assert(marvel_prologue_source_block_sort(sorted,8,cmp,&t));
 assert(sorted[0]==b[5]&&b[5]->path_ratio==-FLT_MAX&&t.ratio_reads>old);
 for(size_t i=1;i<8;++i)assert(((MarvelProloguePhysicalCamBlock*)sorted[i-1])->path_ratio<=((MarvelProloguePhysicalCamBlock*)sorted[i])->path_ratio);
 /* First source authored block's Wave0 group is legitimately empty,
    Wave1 contains genuine authored actor but no physical body in this
    isolated fixture: refuse missing actual receiver, do not emit Msg35. */
 assert(!marvel_product_prologue_camblock_post_reset(b[0],1)&&b[0]->failed&&t.faults==1&&t.lookups==1&&t.messages==0);
 int values[]={4,2,2,1};void*v[]={values,values+1,values+2,values+3};SortFixture sf={0};assert(marvel_prologue_source_block_sort(v,4,sort_cmp,&sf)&&v[0]==values+3&&v[1]==values+1&&v[2]==values+2&&v[3]==values&&sf.log[0]==24&&sf.log[1]==24&&sf.log[2]==22);
 assert(marvel_prologue_source_float_compare(NAN,0)==-1&&marvel_prologue_source_float_compare(NAN,NAN)==0&&marvel_prologue_source_float_compare(0,NAN)==1);
 puts("Actual typed 8 CameraBlock/49 WaveInfo, physical host sceneAdd9 inc actual Waypoint, Init/Reset geometry and live source comparator PASS; missing actual source receiver PostReset failed closed/no Message35; equal-key order and NaN comparator PASS");
 for(size_t i=0;i<8;++i){free(b[i]->waves);free(b[i]->name);free(b[i]->ends);free(b[i]->duplicate_indexes);free(b[i]);}
 free(t.path->segments);free(t.path->points);free(t.path->name);free(t.path);free(scene);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(raw);return 0;
}

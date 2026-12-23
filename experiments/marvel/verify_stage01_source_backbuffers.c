#include "marvel_stage01_source_backbuffers.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture {
 MarvelSourceBackBufferOperands p;
 bool edge[7],held[7];
 unsigned count;
 MarvelSourceBufferAction order[32];
 bool just[32];
} Fixture;
static bool operands(void *u,MarvelSourceBackBufferOperands *out){*out=((Fixture*)u)->p;return true;}
static bool action(void *u,MarvelSourceBufferAction a,bool j,bool *out)
{
 Fixture*f=u;assert(f->count<32);f->order[f->count]=a;f->just[f->count++]=j;
 *out=j?f->edge[a]:f->held[a];return true;
}
static bool near(float a,float b){return fabsf(a-b)<.00001f;}
int main(int argc,char**argv)
{
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);
 uint8_t*p=malloc(n);assert(p&&fread(p,1,n,f)==(size_t)n);fclose(f);
 MarvelStage01FirstLiveSettings s;assert(marvel_stage01_first_live_settings_decode((MarvelCookedBytes){p,n},1,&s));
 float values[10]={0};MarvelSourceBackBuffers b={.buffers=values,.count=10};
 Fixture q={.p={.controller_present=true,.authority=true,.on_ground=true}};
 MarvelSourceBackBufferOps o={&q,operands,action};
 q.edge[0]=q.edge[1]=q.edge[3]=q.edge[4]=q.edge[5]=q.edge[6]=true;
 q.held[0]=q.held[1]=q.held[2]=true;
 assert(marvel_source_backbuffers_update(&b,&s,&o,.01f));
 assert(near(values[0],.0835f)&&near(values[1],.0835f)&&near(values[3],.0835f)&&near(values[4],.0835f)&&near(values[5],.0835f));
 assert(near(values[6],1)&&near(values[7],.02f)&&near(values[8],-.01f)&&near(values[9],-.01f));
 assert(near(b.attack_hold,.01f)&&near(b.power_hold,.01f)&&b.special_held);
 assert(q.count==9&&q.order[0]==0&&q.just[0]&&q.order[1]==0&&!q.just[1]&&q.order[4]==2&&!q.just[4]);
 memset(q.edge,0,sizeof q.edge);q.held[0]=q.held[1]=q.held[2]=false;q.held[5]=true;q.count=0;
 assert(marvel_source_backbuffers_update(&b,&s,&o,.01f));assert(near(values[2],.15f)&&near(values[5],.0835f));
 assert(b.attack_hold==0&&b.power_hold==0&&!b.special_held&&b.special_was_held);
 bool yes;assert(marvel_source_backbuffer_active(&b,3,true,&yes)&&yes&&values[3]==0);
 q.p.freeze_frame_duration=1;q.p.controller_present=false;q.count=0;
 float previous=values[2];assert(marvel_source_backbuffers_update(&b,&s,&o,.1f)&&values[2]==previous&&q.count==0);
 q.p.freeze_frame_duration=0;assert(marvel_source_backbuffers_update(&b,&s,&o,.1f)&&near(values[2],previous-.1f));
 q.p.cutscene_locked=true;assert(marvel_source_backbuffers_update(&b,&s,&o,.1f));
 for(unsigned i=0;i<10;i++)assert(values[i]==0);
 free(p);puts("source GameSettings + Player.UpdateBackBuffers order, hold, release, freeze, cinematic clear PASS");
}

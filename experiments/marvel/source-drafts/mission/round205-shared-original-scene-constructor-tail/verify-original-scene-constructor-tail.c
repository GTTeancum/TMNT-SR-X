#include "marvel_original_scene_constructor_tail.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F{
 int id[8];bool own,cached,null_result,deny_load,revoke_load,missing_manager;
 unsigned reads,manager_reads,qualifications,loads,writes,used,fail;
 Ref stored;char trace[16];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void*v,const MarvelOriginalSceneConstructorRef*r){F*f=v;return f->own&&eq(r->scene,ref(f,0))&&eq(r->actual_constructor_occurrence,ref(f,1));}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool get_texture(void*v,Ref*out){F*f=v;*out=f->cached?ref(f,2):(Ref){0};if(!visit(f,'T'))return false;f->reads++;return true;}
static bool manager(void*v,Ref*out){F*f=v;*out=f->missing_manager?(Ref){0}:ref(f,3);if(!visit(f,'M'))return false;f->manager_reads++;return true;}
static bool owns_load(void*v,const MarvelOriginalSceneConstructorRef*r,Ref m){F*f=v;assert(owns(v,r)&&eq(m,ref(f,3)));f->qualifications++;return !f->deny_load;}
static bool load(void*v,Ref m,const char*path,bool global,bool force_reload,Ref*out){
 F*f=v;assert(eq(m,ref(f,3))&&!strcmp(path,"Global\\transparentpixel")&&global&&!force_reload);
 if(!visit(f,'L'))return false;
 f->loads++;*out=f->null_result?(Ref){0}:ref(f,4);if(f->revoke_load)f->deny_load=true;return true;
}
static bool store(void*v,Ref r){F*f=v;assert(eq(r,f->null_result?(Ref){0}:ref(f,4)));if(!visit(f,'W'))return false;f->stored=r;f->writes++;return true;}
static MarvelOriginalSceneConstructorTailOps ops(F*f){return (MarvelOriginalSceneConstructorTailOps){f,owns,get_texture,manager,owns_load,load,store};}
static MarvelOriginalSceneConstructorTailResult run(F*f){MarvelOriginalSceneConstructorTailOps o=ops(f);MarvelOriginalSceneConstructorRef r={ref(f,0),ref(f,1)};return marvel_original_scene_constructor_tail(&r,&o);}
int main(void){
 F f={.own=true,.cached=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_TAIL_CALLBACK_SEQUENCE_COMPLETE&&!strcmp(f.trace,"T")&&f.reads==1&&!f.manager_reads&&!f.loads&&!f.writes&&!f.qualifications);unsigned n=1;
 f=(F){.own=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_TAIL_CALLBACK_SEQUENCE_COMPLETE&&!strcmp(f.trace,"TMLW")&&f.loads==1&&f.manager_reads==1&&f.writes==1&&f.qualifications==2&&eq(f.stored,ref(&f,4)));n++;
 for(unsigned i=1;i<=f.used;i++){F x={.own=true,.fail=i};assert(run(&x)==MARVEL_ORIGINAL_SCENE_CTOR_TAIL_INCOMPLETE&&x.used==i&&!x.writes);n++;}
 f=(F){.own=true,.null_result=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_TAIL_CALLBACK_SEQUENCE_COMPLETE&&f.loads==1&&f.writes==1&&!f.stored.object);n++;
 f=(F){.own=true,.deny_load=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_TAIL_INCOMPLETE&&!f.loads&&!f.writes&&!strcmp(f.trace,"TM"));n++;
 f=(F){.own=true,.revoke_load=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_TAIL_INCOMPLETE&&f.loads==1&&!f.writes&&!strcmp(f.trace,"TML"));n++;
 f=(F){.own=true,.missing_manager=true};assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_TAIL_INCOMPLETE&&!f.loads&&!f.qualifications);n++;
 f=(F){.own=true};MarvelOriginalSceneConstructorTailOps o=ops(&f);MarvelOriginalSceneConstructorRef r={ref(&f,0),ref(&f,1)};r.actual_constructor_occurrence.lifetime++;
 assert(marvel_original_scene_constructor_tail(&r,&o)==MARVEL_ORIGINAL_SCENE_CTOR_TAIL_UNAVAILABLE&&!f.used);n++;
 f=(F){.own=false};assert(run(&f)==MARVEL_ORIGINAL_SCENE_CTOR_TAIL_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original constructor texture dependency callback cases (no actual load or receipt)\n",n);
}

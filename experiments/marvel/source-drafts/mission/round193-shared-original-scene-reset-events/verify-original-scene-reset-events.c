#include "marvel_original_scene_reset_events.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int id[20];bool own,has_info,base_info,started,editor,shaking,deny_info,deny_game,wrong_info,unknown_body;
 int count;unsigned reads,starts,levels,latch_writes,shake_writes,used,fail;bool latch,disable;
 MarvelOriginalGameSceneInfoResetOps info;MarvelOriginalGameInfoSceneResetOps game;
 char trace[128];
} F;
static Ref ref(F*f,int n){return (Ref){&f->id[n],(uint64_t)n+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool owns_event(void*v,const MarvelOriginalSceneResetEventRef*r){F*f=v;return f->own&&eq(r->scene,ref(f,0))&&eq(r->actual_reset_occurrence,ref(f,1));}
static bool owns_info(void*v,Ref i){F*f=v;return f->own&&eq(i,ref(f,2));}
static bool owns_game(void*v,Ref g){F*f=v;return f->own&&eq(g,ref(f,3));}
static bool player_manager(void*v,Ref*out){F*f=v;assert(f->reads<2);*out=ref(f,4+(int)f->reads++);return visit(f,'M');}
static bool players(void*v,Ref m,Ref*out){F*f=v;assert(eq(m,ref(f,4))||eq(m,ref(f,5)));*out=ref(f,eq(m,ref(f,4))?6:7);return visit(f,'P');}
static bool count(void*v,Ref p,int32_t*out){F*f=v;assert(eq(p,ref(f,6)));*out=f->count;return visit(f,'C');}
static bool player(void*v,Ref p,int32_t i,Ref*out){F*f=v;assert(eq(p,ref(f,7))&&!i);*out=ref(f,8);return visit(f,'I');}
static bool started(void*v,Ref p,bool*out){F*f=v;assert(eq(p,ref(f,8)));*out=f->started;return visit(f,'s');}
static bool startgame(void*v,Ref p){F*f=v;assert(eq(p,ref(f,8))&&!f->started);if(!visit(f,'G'))return false;f->starts++;return true;}
static bool startlevel(void*v,Ref p){F*f=v;assert(eq(p,ref(f,8))&&f->started);if(!visit(f,'L'))return false;f->levels++;return true;}
static bool store(void*v,Ref r,bool b){F*f=v;assert(owns_info(v,r));if(!visit(f,'W'))return false;f->latch_writes++;f->latch=b;return true;}
static bool context(void*v,Ref*out){F*f=v;*out=ref(f,9);return visit(f,'K');}
static bool editor(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,9)));*out=f->editor;return visit(f,'E');}
static bool active(void*v,Ref*out){F*f=v;*out=ref(f,10);return visit(f,'A');}
static bool shaking(void*v,bool*out){F*f=v;*out=f->shaking;return visit(f,'T');}
static bool disable(void*v,Ref r,bool b){F*f=v;assert(eq(r,ref(f,10))&&b!=f->shaking);if(!visit(f,'D'))return false;f->shake_writes++;f->disable=b;return true;}
static bool get_info(void*v,Ref s,Ref*out){F*f=v;assert(eq(s,ref(f,0)));*out=f->has_info?ref(f,2):(Ref){0};return visit(f,'i');}
static bool bind_info(void*v,Ref r,MarvelOriginalSceneInfoResetBinding*out){F*f=v;assert(owns_info(v,r));if(!visit(f,'b'))return false;*out=(MarvelOriginalSceneInfoResetBinding){.info=f->wrong_info?ref(f,11):r,.body=f->unknown_body?(MarvelOriginalSceneInfoResetBody)99:f->base_info?MARVEL_ORIGINAL_SCENE_INFO_RESET_BASE_12852:MARVEL_ORIGINAL_SCENE_INFO_RESET_GAME_130,.base_owns=f->base_info?owns_info:NULL,.base_ctx=f->base_info?f:NULL,.game=f->base_info?NULL:&f->info};return true;}
static bool owns_info_binding(void*v,const MarvelOriginalSceneResetEventRef*r,const MarvelOriginalSceneInfoResetBinding*b){F*f=v;return owns_event(v,r)&&!f->deny_info&&owns_info(v,b->info);}
static bool get_game(void*v,Ref*out){F*f=v;*out=ref(f,3);return visit(f,'g');}
static bool bind_game(void*v,Ref r,const MarvelOriginalGameInfoSceneResetOps**out){F*f=v;assert(owns_game(v,r));*out=&f->game;return visit(f,'B');}
static bool owns_game_binding(void*v,const MarvelOriginalSceneResetEventRef*r,Ref game,const MarvelOriginalGameInfoSceneResetOps*o){F*f=v;return owns_event(v,r)&&owns_game(v,game)&&!f->deny_game&&o==&f->game;}
static MarvelOriginalSceneResetEventOps ops(F*f){
 f->info=(MarvelOriginalGameSceneInfoResetOps){f,owns_info,player_manager,players,count,player,started,startgame,startlevel,store};
 f->game=(MarvelOriginalGameInfoSceneResetOps){f,owns_game,context,editor,active,shaking,disable};
 return (MarvelOriginalSceneResetEventOps){f,owns_event,get_info,bind_info,owns_info_binding,get_game,bind_game,owns_game_binding};
}
static MarvelOriginalRepresentativeResult run(F*f){MarvelOriginalSceneResetEventOps o=ops(f);MarvelOriginalSceneResetEventRef r={ref(f,0),ref(f,1)};return marvel_original_scene_reset_events(&r,&o);}
static unsigned test(F seed,const char*trace,bool latch,unsigned starts,unsigned levels,unsigned shakes){
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,trace)&&f.starts==starts&&f.levels==levels&&f.latch==latch&&f.shake_writes==shakes);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.used==i&&!strncmp(x.trace,trace,i));n++;}
 return n;
}
int main(void){
 unsigned n=test((F){.own=true,.has_info=true,.count=2},"ibMPCMPIsGWgBKEATD",true,1,0,1);
 n+=test((F){.own=true,.has_info=true,.count=1,.started=true,.shaking=true},"ibMPCMPIsLWgBKEATD",true,0,1,1);
 n+=test((F){.own=true,.has_info=true,.count=0},"ibMPCWgBKEATD",false,0,0,1);
 n+=test((F){.own=true,.has_info=true,.base_info=true,.editor=true},"ibgBKE",false,0,0,0);
 n+=test((F){.own=true,.editor=true},"igBKE",false,0,0,0);
 F f={.own=true,.has_info=true,.count=1,.deny_info=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.starts&&!f.latch_writes&&!f.shake_writes);n++;
 f=(F){.own=true,.has_info=true,.wrong_info=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.latch_writes);n++;
 f=(F){.own=true,.has_info=true,.unknown_body=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.latch_writes);n++;
 f=(F){.own=true,.has_info=true,.deny_game=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.latch_writes==1&&!f.shake_writes);n++;
 f=(F){.own=true};MarvelOriginalSceneResetEventOps o=ops(&f);MarvelOriginalSceneResetEventRef r={ref(&f,0),ref(&f,1)};r.actual_reset_occurrence.lifetime++;assert(marvel_original_scene_reset_events(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);n++;
 printf("PASS %u original Scene.Reset event cases\n",n);
}

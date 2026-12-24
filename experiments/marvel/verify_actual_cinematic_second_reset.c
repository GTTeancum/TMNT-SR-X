/* Actual original 30 decoded cutscene programs; source-order host fixture
 * verifies exact repeated Reset of same initialized cast instances.
 * Not physical Scene/CP native class proof, no source Start/Tick/selection. */
#include "cooked_stage01_cinematic_bridge.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct State {
 MarvelNYCutProgram *p;MarvelNYCutPlayerPhase phase;
 size_t casts,reset_casts,cast_index,cycles,stops,clears,spawners,base,fade,flags,times,states;
 MarvelStage01Id instance[256];const MarvelCookedCutsceneCast*original[256];
 float time,failsafe;bool permit,lock;
} State;
static bool cast_init(void*u,MarvelStage01Id owner,const MarvelCookedCutsceneCast*a,MarvelStage01Id*out){
 State*s=u;assert(owner==11&&s->casts<256&&a==&s->p->casts[s->casts].authored);
 size_t i=s->casts++;*out=s->instance[i]=100+i;s->original[i]=a;return true;
}
static bool prefix(void*u,MarvelStage01Id owner){State*s=u;assert(owner==11);s->cast_index=0;++s->cycles;return true;}
static bool reset_cast(void*u,MarvelStage01Id id,const MarvelCookedCutsceneCast*a){
 State*s=u;size_t i=s->cast_index++;assert(i<s->casts&&s->instance[i]==id&&s->original[i]==a&&s->p->casts[i].instance==id);++s->reset_casts;return true;
}
static bool stop(void*u,MarvelStage01Id id,bool unlock){State*s=u;assert(id==11&&!unlock&&s->p->exhausted&&s->cast_index==s->casts);++s->stops;return true;}
static bool clear(void*u,MarvelStage01Id id){State*s=u;assert(id==11&&s->stops==s->cycles);s->lock=false;++s->clears;return true;}
static bool view(void*u,MarvelStage01Id id,MarvelNYCutPlayerView*v){State*s=u;assert(id==11);*v=(MarvelNYCutPlayerView){.phase=s->phase,.authority=true,.can_start_without_authority=s->permit,.can_send_lock=true,.start_active=true,.active_scene=22,.time=s->time,.client_failsafe=s->failsafe};return true;}
static bool spawner(void*u,MarvelStage01Id id){State*s=u;assert(id==11);++s->spawners;return true;}
static bool failsafe(void*u,MarvelStage01Id id,float f){State*s=u;assert(id==11&&f==0);s->failsafe=f;return true;}
static bool base(void*u,MarvelStage01Id id){State*s=u;assert(id==11);++s->base;return true;}
static bool fade(void*u,MarvelStage01Id id){State*s=u;assert(id==11);++s->fade;return true;}
static bool flags(void*u,MarvelStage01Id id,bool v){State*s=u;assert(id==11&&v);++s->flags;return true;}
static bool time_value(void*u,MarvelStage01Id id,float f){State*s=u;assert(id==11&&f==0);s->time=f;++s->times;return true;}
static bool disable(void*u,MarvelStage01Id id){(void)u;(void)id;assert(!"actual source forced spawn/disabled branch not reached");return false;}
static bool phase(void*u,MarvelStage01Id id,MarvelNYCutPlayerPhase p,bool reset){State*s=u;assert(id==11&&reset&&p==MARVEL_NY_CUT_PLAYER_IDLE&&!s->p->begun&&!s->p->exhausted);s->phase=p;++s->states;return true;}
static MarvelCookedBytes readfile(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);unsigned char*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};}
static MarvelNYCutCast casts[256];static MarvelNYCutChapter chapters[64];static MarvelNYCutAction actions[1024];static MarvelCookedVoice voices[128];
int main(int argc,char**argv){
 assert(argc==2);const unsigned ordinal[]={70,74,120,129,132,165,172,175,176,180,236,250,284,331,333,334,335,338,343,351,352,358,360,361,362,363,409,410};
 /* Actual 30 list includes additional room Crowd controllers; enumerate all
  * supplied canonical cinematic_<source ordinal> files, exact count30 and
  * expected cast census140. */
 (void)ordinal;size_t programs=0,total=0,total_resets=0;
 for(unsigned k=0;k<417;k++){
    char path[768];snprintf(path,sizeof path,"%s/cinematic_%u",argv[1],k);FILE*f=fopen(path,"rb");if(!f)continue;fclose(f);
    MarvelCookedBytes b=readfile(path);MarvelNYCutBuffers bu={casts,chapters,actions,256,64,1024};MarvelNYCutProgram p={0};MarvelCookedActionIssue issue={0};
    assert(marvel_ny_cut_program_read_complete(b,&bu,voices,128,&p,&issue));
    State s={.p=&p,.phase=MARVEL_NY_CUT_PLAYER_UNINITIALIZED,.permit=k==74,.lock=true};
    MarvelNYCutOps inner={.ctx=&s,.init_cast=cast_init,.reset_prefix=prefix,.reset_cast=reset_cast,.stop=stop,.clear_reset_lock_owner=clear};
    MarvelNYCutPlayerOps outer={.ctx=&s,.view=view,.apply_level_start_spawner_lock=spawner,.set_failsafe=failsafe,.base_reset=base,.fade_reset=fade,
      .publish_cut_lock_flag=flags,.set_time=time_value,.disable_active_and_start_active=disable,.publish_state=phase};
    assert(marvel_ny_cut_program_init_class_reset(&p,&inner,11)&&p.reset_count==1&&s.casts==p.cast_count);
    MarvelNYCutPlayerBridge bridge={.program=&p,.inner=&inner,.outer=&outer,.required_active_scene=22};
    assert(!marvel_ny_cut_player_reset_class_scope_repeat(&bridge)&&!bridge.failed);
    assert(marvel_ny_cut_player_reset_class_scope(&bridge)&&p.reset_count==2&&bridge.reset_count==1);
    assert(!marvel_ny_cut_player_reset_class_scope(&bridge)&&bridge.reset_count==1);
    assert(marvel_ny_cut_player_reset_class_scope_repeat(&bridge)&&p.reset_count==3&&bridge.reset_count==2&&bridge.reset_done);
    assert(!marvel_ny_cut_player_reset_class_scope_repeat(&bridge)&&!bridge.failed&&p.reset_count==3);
    assert(p.class_reset_only&&p.initialized&&!p.begun&&!p.exhausted&&!p.waiting&&!p.cursor&&!p.failed&&s.casts==p.cast_count&&s.reset_casts==3*p.cast_count);
    assert(s.cycles==3&&s.stops==3&&s.clears==3&&s.spawners==2&&s.base==2&&s.fade==2&&s.flags==2&&s.times==2&&s.states==2&&s.permit==(k==74)&&s.phase==MARVEL_NY_CUT_PLAYER_IDLE);
    ++programs;total+=p.cast_count;total_resets+=s.reset_casts;free((void*)b.data);
 }
 printf("actual original programs=%zu same cast instances=%zu ordered cast Reset visits=%zu; each Init1, outer Reset2, inner Reset3, no Start/Tick (host fixture)\n",programs,total,total_resets);
 assert(programs==30&&total==140&&total_resets==420);return 0;
}

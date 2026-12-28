#include "marvel_original_camblock_wave.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalWaveInfo {int32_t available;bool start,disabled;};
struct MarvelOriginalWaveList {int identity;};
struct MarvelOriginalCamBlock {int identity;};
typedef struct {
 MarvelOriginalCamBlock block; MarvelOriginalWaveList list;
 MarvelOriginalWaveInfo waves[4],intro;
 const MarvelOriginalWaveInfo *rows[4],*intro_ref,*seen_content;
 int32_t index,count,difficulty,state; bool authority,played;
 unsigned fail_at,events,changes,assert_false;char trace[512];
} Fixture;
static void init(Fixture*f){memset(f,0,sizeof *f);f->index=-1;f->count=1;f->difficulty=1;f->authority=true;for(unsigned i=0;i<4;i++){f->waves[i].available=1;f->rows[i]=&f->waves[i];}}
static bool event(Fixture*f,char c){assert(f->events+1<sizeof f->trace);f->trace[f->events++]=c;f->trace[f->events]=0;return f->events!=f->fail_at;}
static Fixture *block(void*p,const MarvelOriginalCamBlock*b){Fixture*f=p;assert(b==&f->block);return f;}
#define READ_BLOCK(name,type,field,tag) static bool name(void*p,const MarvelOriginalCamBlock*b,type*out){Fixture*f=block(p,b);if(!event(f,tag))return false;*out=f->field;return true;}
READ_BLOCK(read_index,int32_t,index,'i')
READ_BLOCK(read_diff,int32_t,difficulty,'d')
READ_BLOCK(authority,bool,authority,'h')
READ_BLOCK(played,bool,played,'p')
READ_BLOCK(intro,const MarvelOriginalWaveInfo*,intro_ref,'t')
static bool waves(void*p,const MarvelOriginalCamBlock*b,const MarvelOriginalWaveList**v){Fixture*f=block(p,b);if(!event(f,'w'))return false;*v=&f->list;return true;}
static bool count(void*p,const MarvelOriginalWaveList*l,int32_t*v){Fixture*f=p;assert(l==&f->list);if(!event(f,'c'))return false;*v=f->count;return true;}
static bool item(void*p,const MarvelOriginalWaveList*l,int32_t i,const MarvelOriginalWaveInfo**v){Fixture*f=p;assert(l==&f->list);if(!event(f,'a')||i<0||i>=f->count||i>=4)return false;*v=f->rows[i];return true;}
#define READ_WAVE(name,type,field,tag) static bool name(void*p,const MarvelOriginalWaveInfo*w,type*out){Fixture*f=p;assert(w);if(!event(f,tag))return false;*out=w->field;return true;}
READ_WAVE(available,int32_t,available,'v')
READ_WAVE(start_active,bool,start,'s')
READ_WAVE(disabled,bool,disabled,'x')
static bool source_assert(void*p,bool condition,const char*m){Fixture*f=p;assert(!strcmp(m,"Difficulty not set.")||!strcmp(m,"Starting wave requires authority"));if(!event(f,'!'))return false;if(!condition)++f->assert_false;return true;}
static bool set_index(void*p,MarvelOriginalCamBlock*b,int32_t v){Fixture*f=block(p,b);if(!event(f,'I'))return false;f->index=v;return true;}
static bool set_played(void*p,MarvelOriginalCamBlock*b,bool v){Fixture*f=block(p,b);if(!event(f,'P'))return false;f->played=v;return true;}
static bool cleanup(void*p,MarvelOriginalCamBlock*b){return event(block(p,b),'C');}
static bool content(void*p,MarvelOriginalCamBlock*b,const MarvelOriginalWaveInfo*w){Fixture*f=block(p,b);assert(w);if(!event(f,'S'))return false;f->seen_content=w;return true;}
static bool change_state(void*p,MarvelOriginalCamBlock*b,int32_t v){Fixture*f=block(p,b);assert(v==3);if(!event(f,'D'))return false;f->state=v;++f->changes;return true;}
static MarvelOriginalCamBlockWaveOps ops(Fixture*f){return(MarvelOriginalCamBlockWaveOps){
.ctx=f,.read_current_index=read_index,.read_difficulty=read_diff,.get_waves=waves,.list_count=count,.list_item=item,.read_available_difficulty=available,.read_start_active=start_active,.read_disabled=disabled,.source_assert=source_assert,.read_authority=authority,.get_intro_wave=intro,.read_intro_played=played,.write_current_index=set_index,.write_intro_played=set_played,.cleanup_wave=cleanup,.start_wave_content_and_delay=content,.change_source_state=change_state};}
int main(void){
 Fixture f;MarvelOriginalCamBlockWaveOps o;int32_t n;bool started;const MarvelOriginalWaveInfo*w;unsigned checks=0;
#define INIT do{init(&f);o=ops(&f);}while(0)
#define TRACE(s) assert(!strcmp(f.trace,(s)));++checks
 INIT;n=-99;assert(marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==0);TRACE("iwcd!wavdwax");
 INIT;f.waves[0].available=2;f.waves[0].start=true;assert(marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==0);TRACE("iwcd!wavdwaswax");
 INIT;f.waves[0].available=2;assert(marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==1);TRACE("iwcd!wavdwaswc");
 INIT;f.count=2;f.waves[0].disabled=true;assert(marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==1);TRACE("iwcd!wavdwaxwcd!wavdwax");
 INIT;f.count=0;assert(marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==0);TRACE("iwc");
 INIT;f.index=5;assert(marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==6);TRACE("iwc");
 INIT;f.index=INT32_MAX;n=-99;assert(!marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==-99);TRACE("iwcd!wa");
 INIT;f.difficulty=0;f.waves[0].start=true;assert(marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==0&&f.assert_false==1);TRACE("iwcd!wavdwaswax");
 INIT;o.read_start_active=NULL;assert(marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==0);TRACE("iwcd!wavdwax");
 INIT;f.rows[0]=NULL;n=-99;assert(!marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==-99);TRACE("iwcd!wa");
 for(unsigned k=1;k<=strlen("iwcd!wavdwaswax");++k){INIT;f.waves[0].available=2;f.waves[0].start=true;f.fail_at=k;n=-99;assert(!marvel_original_camblock_get_next_wave_index(&o,&f.block,&n)&&n==-99&&f.events==k);++checks;}
 INIT;w=&f.intro;assert(marvel_original_camblock_get_current_wave(&o,&f.block,&w)&&!w);TRACE("ti");
 INIT;f.intro_ref=&f.intro;assert(marvel_original_camblock_get_current_wave(&o,&f.block,&w)&&w==&f.intro);TRACE("tpt");
 INIT;f.index=0;assert(marvel_original_camblock_get_current_wave(&o,&f.block,&w)&&w==&f.waves[0]);TRACE("tiiwcwia");
 INIT;f.index=1;assert(marvel_original_camblock_get_current_wave(&o,&f.block,&w)&&!w);TRACE("tiiwc");
 INIT;f.index=0;f.rows[0]=NULL;started=true;assert(marvel_original_camblock_internal_start_wave(&o,&f.block,&started)&&!started);TRACE("Ctiiwcwia");
 INIT;f.intro_ref=&f.intro;started=false;assert(marvel_original_camblock_start_wave(&o,&f.block,&started)&&started&&f.index==-1&&f.seen_content==&f.intro);TRACE("h!tpCtptS");
 INIT;started=false;assert(marvel_original_camblock_start_wave(&o,&f.block,&started)&&started&&f.index==0&&f.seen_content==&f.waves[0]);TRACE("h!tiwcd!wavdwaxICtiiwcwiaS");
 INIT;f.index=0;started=true;assert(marvel_original_camblock_start_wave(&o,&f.block,&started)&&!started&&f.index==1);TRACE("h!tiwcICtiiwc");
 INIT;f.intro_ref=&f.intro;f.count=0;assert(marvel_original_camblock_complete_wave(&o,&f.block,&f.intro)&&f.played&&f.index==0&&f.changes==1);TRACE("tPh!tpiwcICtpiiwcD");
 INIT;f.index=0;assert(marvel_original_camblock_complete_wave(&o,&f.block,&f.waves[0])&&!f.played&&f.index==1&&f.changes==1);TRACE("th!tiwcICtiiwcD");
 INIT;f.index=0;f.count=2;assert(marvel_original_camblock_complete_wave(&o,&f.block,&f.waves[0])&&f.changes==0&&f.seen_content==&f.waves[1]);TRACE("th!tiwcd!wavdwaxICtiiwcwiaS");
 for(unsigned k=1;k<=strlen("th!tiwcICtiiwcD");++k){INIT;f.index=0;f.fail_at=k;assert(!marvel_original_camblock_complete_wave(&o,&f.block,&f.waves[0])&&f.events==k&&f.changes==0);++checks;}
 for(unsigned k=1;k<=strlen("h!tiwcICtiiwc");++k){INIT;f.index=0;f.fail_at=k;started=true;assert(!marvel_original_camblock_start_wave(&o,&f.block,&started)&&started&&f.events==k);++checks;}
 INIT;o.cleanup_wave=NULL;f.index=0;assert(!marvel_original_camblock_complete_wave(&o,&f.block,&f.waves[0])&&f.changes==0);++checks;
 INIT;o.start_wave_content_and_delay=NULL;started=false;assert(!marvel_original_camblock_start_wave(&o,&f.block,&started)&&!started);++checks;
 INIT;f.index=0;o.change_source_state=NULL;assert(!marvel_original_camblock_complete_wave(&o,&f.block,&f.waves[0])&&f.changes==0);++checks;
 printf("PASS %u original wave source method branch/order checks; abstract source tokens only\n",checks);return 0;
}

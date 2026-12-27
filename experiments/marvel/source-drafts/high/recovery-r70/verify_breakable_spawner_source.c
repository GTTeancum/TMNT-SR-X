#include "marvel_breakable_spawner_source.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
typedef struct Fixture{MarvelBreakableSpawnerSource s;MarvelBreakableSpawnRef rows[3],active[3],candidates[3];uint8_t spawned[3][16];bool on[3],authority,editor,visible,empty,finished,idle,spawned_anim,cooldown_empty,skip_dispatch,group_absent,group_empty,flipped,has_flip;unsigned trace[128],n,rng,resolves,scene_reads,key_reads,idle_reads,group_lookups;}Fixture;
static bool logv(Fixture*f,unsigned v){assert(f->n<128);f->trace[f->n++]=v;return true;}
static bool own(void*u,const MarvelBreakableSpawnerSource*s,MarvelBreakableSpawnVisit v){return &((Fixture*)u)->s==s&&v<=MBS_FLAGS;}
static bool base(void*u,MarvelBreakableSpawnerSource*s,MarvelBreakableSpawnVisit v,float dt,int code,const MarvelBreakableSpawnRef*sender,const void*p){(void)s;(void)dt;(void)code;(void)sender;(void)p;return logv(u,100+v);}
static bool bind(void*u,MarvelBreakableSpawnerSource*s){(void)s;return logv(u,1);}
static bool link(void*u,MarvelBreakableSpawnerSource*s){(void)s;return logv(u,48);}
static bool editor(void*u,bool*out){*out=((Fixture*)u)->editor;return true;}
static bool auth(void*u,const MarvelBreakableSpawnerSource*s,bool*out){(void)s;*out=((Fixture*)u)->authority;return true;}
static bool groupid(void*u,const MarvelBreakableSpawnerSource*s,const uint8_t**out,size_t*n){Fixture*f=u;(void)s;*out=(const uint8_t*)"Group";*n=f->group_empty?0:5;return true;}
static bool present(void*u,const MarvelBreakableSpawnerSource*s,bool*out){Fixture*f=u;(void)s;++f->group_lookups;*out=!f->group_absent;return true;}
static bool scene(void*u,const MarvelBreakableSpawnerSource*s,uint64_t*out){Fixture*f=u;(void)s;++f->scene_reads;*out=1;return true;}
static bool count(void*u,const MarvelBreakableSpawnerSource*s,size_t*out){(void)u;(void)s;*out=2;return true;}
static bool key(void*u,const MarvelBreakableSpawnerSource*s,size_t i,uint8_t out[16]){(void)s;if(i>=2)return false;++((Fixture*)u)->key_reads;memcpy(out,((Fixture*)u)->rows[i+1].guid,16);return true;}
static bool resolve(void*u,const MarvelBreakableSpawnerSource*s,size_t i,bool*out,MarvelBreakableSpawnRef*r){(void)s;Fixture*f=u;if(i>=2)return false;++f->resolves;*out=true;*r=f->rows[i+1];return true;}
static bool member(void*u,const MarvelBreakableSpawnerSource*s,const MarvelBreakableSpawnRef*r){Fixture*f=u;(void)s;for(unsigned i=0;i<3;i++)if(r->object==f->rows[i].object&&r->scene==f->rows[i].scene&&r->member==f->rows[i].member&&r->incarnation==f->rows[i].incarnation&&!memcmp(r->guid,f->rows[i].guid,16))return true;return false;}
static bool active(void*u,const MarvelBreakableSpawnRef*r,bool*out){Fixture*f=u;if(!member(f,&f->s,r))return false;*out=f->on[r->member-1];return true;}
static bool set(void*u,const MarvelBreakableSpawnRef*r,bool on){Fixture*f=u;if(!member(f,&f->s,r))return false;f->on[r->member-1]=on;return logv(f,on?3:2);}
static bool direct(void*u,const MarvelBreakableSpawnerSource*s,const MarvelBreakableSpawnRef*r,int id,bool a,bool b){Fixture*f=u;return !a&&!b&&member(f,s,r)&&logv(f,(unsigned)id);}
static bool reset(void*u,const MarvelBreakableSpawnRef*r){(void)r;return logv(u,4);}
static bool post(void*u,const MarvelBreakableSpawnRef*r){(void)r;return logv(u,5);}
static bool random_index(void*u,int32_t min,int32_t max,int32_t*out){Fixture*f=u;assert(min==0&&max>=0);++f->rng;*out=0;return logv(f,6);}
static bool delay(void*u,float l,float h,float*out){assert(l<=h);*out=l;return logv(u,7);}
static bool empty(void*u,const MarvelBreakableSpawnerSource*s,bool*out){(void)s;*out=((Fixture*)u)->empty;return true;}
static bool self(void*u,MarvelBreakableSpawnerSource*s,int msg,const MarvelBreakableSpawnRef*r,bool a,bool b){Fixture*f=u;assert(a&&b);return logv(f,(unsigned)msg)&&(f->skip_dispatch||marvel_breakable_spawner_message(s,msg,&s->self,r,NULL));}
static bool all(void*u,MarvelBreakableSpawnerSource*s,bool a,bool b){(void)s;return a&&b&&logv(u,48);}
static bool wave(void*u,const MarvelBreakableSpawnerSource*s,const MarvelBreakableSpawnRef*r){return member(u,s,r)&&logv(u,8);}
static bool play_spawned(void*u,MarvelBreakableSpawnerSource*s){(void)s;return logv(u,9);}
static bool visibility(void*u,const MarvelBreakableSpawnerSource*s,bool full,bool*out){(void)s;(void)full;*out=((Fixture*)u)->visible;return true;}
#define RD(name,field) static bool name(void*u,const MarvelBreakableSpawnerSource*s,bool*out){(void)s;*out=((Fixture*)u)->field;return true;}
RD(finished,finished) RD(idle,idle) RD(spawned,spawned_anim) RD(cooldown,cooldown_empty)
static bool idle_name(void*u,const MarvelBreakableSpawnerSource*s,const uint8_t**out,size_t*n){(void)s;++((Fixture*)u)->idle_reads;*out=(const uint8_t*)"Idle";*n=4;return true;}
RD(horizontal_flipped,flipped)
static bool has_name(void*u,const MarvelBreakableSpawnerSource*s,const uint8_t*p,size_t n,bool*out){(void)s;assert(n==8&&!memcmp(p,"Idleflip",8));*out=((Fixture*)u)->has_flip;return true;}
static bool play_name(void*u,MarvelBreakableSpawnerSource*s,const uint8_t*p,size_t n,bool force,float rate){(void)s;assert(!force&&rate==1.f);if(n==8){assert(!memcmp(p,"Idleflip",8));return logv(u,11);}assert(n==4&&!memcmp(p,"Idle",4));return logv(u,10);}
static void prepare(Fixture*f,MarvelBreakableSpawnerOps*ops){
 for(unsigned i=0;i<3;i++){f->rows[i]=(MarvelBreakableSpawnRef){.object=&f->rows[i],.scene=1,.member=i+1,.incarnation=100+i};f->rows[i].guid[0]=(uint8_t)(i+1);f->on[i]=true;}
 f->authority=f->visible=f->empty=true;
 *ops=(MarvelBreakableSpawnerOps){f,own,base,bind,link,editor,auth,groupid,present,scene,count,key,resolve,member,active,set,direct,reset,post,random_index,delay,empty,self,all,wave,play_spawned,visibility,finished,idle,spawned,cooldown,idle_name,horizontal_flipped,has_name,play_name};
 assert(marvel_breakable_spawner_prepare(&f->s,ops,f->rows[0],(MarvelBreakableSpawnSettings){0,1,2,1,true,true},f->active,3,f->spawned,3,f->candidates,3));
 assert(marvel_breakable_spawner_init(&f->s));assert(f->trace[0]==100&&f->trace[1]==1);
 assert(marvel_breakable_spawner_add_links(&f->s));assert(f->trace[2]==103&&f->trace[3]==48);
 assert(marvel_breakable_spawner_reset(&f->s));assert(!f->on[1]&&!f->on[2]);
 assert(f->trace[4]==101&&f->trace[5]==2&&f->trace[6]==35&&f->trace[7]==2&&f->trace[8]==35);
}
int main(void){
 Fixture f={0};MarvelBreakableSpawnerOps ops;prepare(&f,&ops);
 assert(marvel_breakable_spawner_idle(&f.s,0,0));unsigned at=f.n;
 assert(marvel_breakable_spawner_idle(&f.s,1,.1f));const unsigned expected[]={105,6,123,107,48,4,5,3,36,8,7};
 assert(f.n==at+sizeof expected/sizeof expected[0]&&!memcmp(f.trace+at,expected,sizeof expected));
 assert(f.on[1]&&!f.on[2]&&f.s.active_count==1&&f.s.spawned_count==1&&f.s.spawn123_visits==1);
 unsigned rng=f.rng;assert(marvel_breakable_spawner_idle(&f.s,1,2));assert(f.rng==rng&&f.s.local_timer==.1f);
 f.on[1]=false;assert(marvel_breakable_spawner_tick(&f.s,.1f));assert(!f.s.active_count);unsigned resolves=f.resolves;
 assert(marvel_breakable_spawner_idle(&f.s,1,.2f));assert(f.on[2]&&f.resolves==resolves+1&&f.s.spawn123_visits==2);
 f.finished=true;f.flipped=true;f.has_flip=true;unsigned old=f.idle_reads;
 assert(marvel_breakable_spawner_idle(&f.s,1,0)&&f.trace[f.n-1]==11&&f.idle_reads==old+1);
 f.has_flip=false;old=f.idle_reads;assert(marvel_breakable_spawner_idle(&f.s,1,0)&&f.trace[f.n-1]==10&&f.idle_reads==old+2);
 f.group_absent=true;unsigned sr=f.scene_reads;assert(marvel_breakable_spawner_reset(&f.s)&&f.scene_reads==sr);
 f.group_absent=false;f.group_empty=true;unsigned gl=f.group_lookups;
 assert(marvel_breakable_spawner_reset(&f.s)&&f.group_lookups==gl&&f.scene_reads==sr);
 assert(marvel_breakable_spawner_uninit(&f.s)&&!f.s.active_count&&!f.s.spawned_count);
 Fixture bad={0};MarvelBreakableSpawnerOps ops2;prepare(&bad,&ops2);bad.skip_dispatch=true;
 assert(!marvel_breakable_spawner_idle(&bad.s,1,.1f)&&bad.s.failed&&!bad.on[1]&&!bad.s.spawn123_visits);
 puts("BreakableSpawner source-order host fixture PASS (existing two authored fixture objects; no physical Scene claim)");
}

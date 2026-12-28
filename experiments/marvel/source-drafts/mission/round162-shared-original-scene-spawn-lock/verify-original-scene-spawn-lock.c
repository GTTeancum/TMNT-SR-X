#include "marvel_original_scene_spawn_lock.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalSpawnLockActor Actor;
typedef struct F {
    int ids[8];MarvelOriginalSpawnLockRef ref; Actor entries[4];int32_t n;
    unsigned active,used,fail_at,revoke_at,delay_reads;
    float delay, second_delay;bool enabled,authorized,change_second;
    char trace[128];
} F;
static bool eq(Actor a,Actor b){return a.object==b.object&&a.lifetime==b.lifetime;}
static Actor actor(F *f,unsigned i){return (Actor){&f->ids[4+i],i+1};}
static bool owns(void *v,const MarvelOriginalSpawnLockRef *r)
{
    F *f=v;return f->authorized&&r->scene==f->ref.scene&&r->scene_lifetime==f->ref.scene_lifetime&&
      r->requests==f->ref.requests&&r->requests_lifetime==f->ref.requests_lifetime&&
      r->delay_backing==f->ref.delay_backing&&r->enabled_backing==f->ref.enabled_backing;
}
static bool ev(F *f,const MarvelOriginalSpawnLockRef *r,char c)
{assert(owns(f,r)&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;if(f->used==f->revoke_at)f->authorized=false;return f->used!=f->fail_at;}
static int32_t index(F *f,Actor a){for(int32_t i=0;i<f->n;++i)if(eq(f->entries[i],a))return i;return -1;}
static void erase(F *f,int32_t i){assert(i>=0&&i<f->n);for(int32_t j=i;j+1<f->n;j++)f->entries[j]=f->entries[j+1];--f->n;}
static bool contains(void *v,const MarvelOriginalSpawnLockRef *r,Actor a,bool *out)
{F *f=v;*out=index(f,a)>=0;return ev(f,r,'C');}
static bool add(void *v,const MarvelOriginalSpawnLockRef *r,Actor a)
{F *f=v;assert(f->n<4);if(!ev(f,r,'A'))return false;f->entries[f->n++]=a;return true;}
static bool remove_actor(void *v,const MarvelOriginalSpawnLockRef *r,Actor a,bool *out)
{F *f=v;int32_t i=index(f,a);*out=i>=0;if(!ev(f,r,'R'))return false;if(*out)erase(f,i);return true;}
static bool count(void *v,const MarvelOriginalSpawnLockRef *r,int32_t *out)
{F *f=v;*out=f->n;return ev(f,r,'N');}
static bool item(void *v,const MarvelOriginalSpawnLockRef *r,int32_t i,Actor *out)
{F *f=v;assert(i>=0&&i<f->n);*out=f->entries[i];return ev(f,r,(char)('0'+i));}
static bool active(void *v,const MarvelOriginalSpawnLockRef *r,Actor a,bool *out)
{F *f=v;assert(a.lifetime&&a.lifetime<=4);*out=(f->active&(1u<<(a.lifetime-1)))!=0;return ev(f,r,(char)('a'+a.lifetime-1));}
static bool remove_at(void *v,const MarvelOriginalSpawnLockRef *r,int32_t i)
{F *f=v;if(!ev(f,r,(char)('X'+i)))return false;erase(f,i);return true;}
static bool get_delay(void *v,const MarvelOriginalSpawnLockRef *r,float *out)
{F *f=v;++f->delay_reads;*out=(f->change_second&&f->delay_reads==2)?f->second_delay:f->delay;return ev(f,r,'D');}
static bool set_delay(void *v,const MarvelOriginalSpawnLockRef *r,float value)
{F *f=v;if(!ev(f,r,'T'))return false;f->delay=value;return true;}
static bool enabled(void *v,const MarvelOriginalSpawnLockRef *r,bool *out)
{F *f=v;*out=f->enabled;return ev(f,r,'E');}
static bool set_enabled(void *v,const MarvelOriginalSpawnLockRef *r,bool value)
{F *f=v;if(!ev(f,r,'S'))return false;f->enabled=value;return true;}
static MarvelOriginalSpawnLockOps ops(F *f)
{
    f->ref=(MarvelOriginalSpawnLockRef){&f->ids[0],1,&f->ids[1],2,&f->ids[2],&f->ids[3]};
    return (MarvelOriginalSpawnLockOps){f,owns,contains,add,remove_actor,count,item,active,remove_at,get_delay,set_delay,enabled,set_enabled};
}
#define RET MARVEL_ORIGINAL_SPAWN_LOCK_RETURNED
#define INC MARVEL_ORIGINAL_SPAWN_LOCK_INCOMPLETE
static void reset_trace(F *f){f->used=0;f->trace[0]=0;f->delay_reads=0;}
static void trace(F *f,const char *s){assert(!strcmp(f->trace,s));}
int main(void)
{
    unsigned passed=0;F f={.authorized=true,.enabled=true};MarvelOriginalSpawnLockOps o=ops(&f);
    assert(marvel_original_scene_request_spawner_disabled(&f.ref,&o,actor(&f,0))==RET&&f.n==1);trace(&f,"CA");++passed;
    reset_trace(&f);assert(marvel_original_scene_request_spawner_disabled(&f.ref,&o,actor(&f,0))==RET&&f.n==1);trace(&f,"C");++passed;
    reset_trace(&f);assert(marvel_original_scene_stop_request_spawner_disabled(&f.ref,&o,actor(&f,1))==RET&&f.n==1&&f.delay==0);trace(&f,"RN");++passed;
    reset_trace(&f);assert(marvel_original_scene_stop_request_spawner_disabled(&f.ref,&o,actor(&f,0))==RET&&f.n==0&&f.delay==0.1f);trace(&f,"RNT");++passed;
    reset_trace(&f);f.delay=2;assert(marvel_original_scene_stop_request_spawner_disabled(&f.ref,&o,actor(&f,0))==RET&&f.delay==0.1f);trace(&f,"RNT");++passed;
    reset_trace(&f);f.n=3;for(unsigned i=0;i<3;i++)f.entries[i]=actor(&f,i);f.active=2;f.change_second=true;f.second_delay=0.25f;
    assert(marvel_original_scene_clean_up_cutscene_lock_requests(&f.ref,&o,0.5f)==RET&&f.n==1&&eq(f.entries[0],actor(&f,1))&&f.delay==-0.25f);trace(&f,"DDTN2cZ1b0aX");++passed;
    reset_trace(&f);f.active=0;
    assert(marvel_original_scene_clean_up_cutscene_lock_requests(&f.ref,&o,1)==RET&&f.n==0&&f.delay==-0.25f);trace(&f,"DN0bX");++passed;
    reset_trace(&f);f.delay=NAN;assert(marvel_original_scene_clean_up_cutscene_lock_requests(&f.ref,&o,1)==RET&&isnan(f.delay));trace(&f,"DN");++passed;
    reset_trace(&f);bool out=true;assert(marvel_original_scene_get_spawner_enabled(&f.ref,&o,&out)==RET&&!out);trace(&f,"END");++passed;
    reset_trace(&f);f.delay=-0.0f;assert(marvel_original_scene_get_spawner_enabled(&f.ref,&o,&out)==RET&&out);trace(&f,"END");++passed;
    reset_trace(&f);f.delay=0.01f;assert(marvel_original_scene_get_spawner_enabled(&f.ref,&o,&out)==RET&&!out);trace(&f,"END");++passed;
    reset_trace(&f);f.n=1;assert(marvel_original_scene_get_spawner_enabled(&f.ref,&o,&out)==RET&&!out);trace(&f,"EN");++passed;
    reset_trace(&f);f.enabled=false;assert(marvel_original_scene_get_spawner_enabled(&f.ref,&o,&out)==RET&&!out);trace(&f,"E");++passed;
    reset_trace(&f);assert(marvel_original_scene_set_spawner_enabled(&f.ref,&o,true)==RET&&f.enabled&&f.n==1&&f.delay==0.01f);trace(&f,"S");++passed;
    reset_trace(&f);f.n=0;assert(marvel_original_scene_request_spawner_disabled(&f.ref,&o,(Actor){0})==RET&&f.n==1);trace(&f,"CA");++passed;
    reset_trace(&f);f.delay=0;assert(marvel_original_scene_clean_up_cutscene_lock_requests(&f.ref,&o,1)==INC);trace(&f,"DN0");++passed;
    for(unsigned i=1;i<=7;i++)for(unsigned revoke=0;revoke<2;revoke++){
        F t={.authorized=true,.delay=1,.n=1};MarvelOriginalSpawnLockOps p=ops(&t);t.entries[0]=actor(&t,0);
        if(revoke)t.revoke_at=i;else t.fail_at=i;
        assert(marvel_original_scene_clean_up_cutscene_lock_requests(&t.ref,&p,0.25f)==INC&&t.used==i);++passed;
    }
    reset_trace(&f);MarvelOriginalSpawnLockRef bad=f.ref;bad.requests_lifetime++;
    out=true;assert(marvel_original_scene_get_spawner_enabled(&bad,&o,&out)==MARVEL_ORIGINAL_SPAWN_LOCK_UNAVAILABLE&&out&&!f.used);++passed;
    printf("PASS %u original shared spawn-lock cases\n",passed);return 0;
}

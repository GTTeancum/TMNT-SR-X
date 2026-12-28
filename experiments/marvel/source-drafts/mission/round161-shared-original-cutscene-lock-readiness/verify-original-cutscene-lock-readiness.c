#include "marvel_original_cutscene_lock_readiness.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
    int ids[16];unsigned n,pos,visits,ready,present,locked,used,fail_at;
    bool wrong_binding,disposed,valid,entered;
    char trace[128];MarvelOriginalScenePlayersOps provider;
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return marvel_original_cutscene_ref_same(a,b);}
static bool event(F *f,char c)
{assert(f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail_at;}
static bool owns(void *v){return ((F*)v)->valid;}
static bool roster(void *v,const MarvelOriginalCutsceneRoster *r)
{
    F *f=v;return f->valid&&eq(r->manager,ref(f,0))&&
        (!r->players.object||eq(r->players,ref(f,1)))&&
        (!r->enumerator.object||eq(r->enumerator,ref(f,2)));
}
static bool manager(void *v,Ref *r){F *f=v;*r=ref(f,0);return event(f,'M');}
static bool players(void *v,Ref a,Ref *r){F *f=v;assert(eq(a,ref(f,0)));*r=ref(f,1);return event(f,'P');}
static bool enumerator(void *v,Ref a,Ref *r)
{F *f=v;assert(eq(a,ref(f,1)));*r=ref(f,2);f->entered=event(f,'E');return f->entered;}
static bool next(void *v,Ref a,bool *more)
{F *f=v;assert(eq(a,ref(f,2)));*more=f->visits<f->n;if(*more)f->pos=f->visits++;return event(f,'N');}
static bool current(void *v,Ref a,Ref *r)
{F *f=v;assert(eq(a,ref(f,2)));*r=ref(f,3+f->pos);return event(f,'C');}
static bool ready(void *v,Ref a,bool *r)
{F *f=v;assert(eq(a,ref(f,3+f->pos)));*r=(f->ready&(1u<<f->pos))!=0;return event(f,'R');}
static bool scene(void *v,Ref *r)
{F *f=v;*r=ref(f,6+f->pos);return event(f,'S');}
static bool owns_scene(void *v,const MarvelOriginalScenePlayersRef *r)
{F *f=v;return f->valid&&eq(r->scene,ref(f,6+f->pos))&&eq(r->dictionary,ref(f,9+f->pos))&&eq(r->player_info,ref(f,3+f->pos));}
static bool owns_list(void *v,const MarvelOriginalScenePlayersRef *r,Ref l)
{return owns_scene(v,r)&&eq(l,ref(v,12));}
static bool lookup(void *v,const MarvelOriginalScenePlayersRef *r,bool *found,Ref *list)
{F *f=v;assert(owns_scene(v,r));*found=(f->present&(1u<<f->pos))!=0;*list=ref(f,12);return event(f,'D');}
static bool step(void *v,Ref l,size_t i,bool *end,Ref *p)
{F *f=v;assert(eq(l,ref(f,12))&&i==0);*end=false;*p=ref(f,13+f->pos);return event(f,'I');}
static bool preferred(void *v,Ref p,bool *r)
{F *f=v;assert(eq(p,ref(f,13+f->pos)));*r=true;return event(f,'A');}
static bool bind(void *v,Ref s,Ref p,MarvelOriginalScenePlayersRef *r,const MarvelOriginalScenePlayersOps **o)
{
    F *f=v;assert(eq(s,ref(f,6+f->pos))&&eq(p,ref(f,3+f->pos)));
    *r=(MarvelOriginalScenePlayersRef){s,ref(f,9+f->pos),p};
    if(f->wrong_binding)r->player_info.lifetime++;
    *o=&f->provider;return true;
}
static bool lock(void *v,Ref p,bool *r)
{F *f=v;assert(eq(p,ref(f,13+f->pos)));*r=(f->locked&(1u<<f->pos))!=0;return event(f,'L');}
static bool dispose(void *v,Ref e)
{F *f=v;assert(eq(e,ref(f,2))&&!f->disposed);f->disposed=true;return event(f,'X');}
static MarvelOriginalCutsceneLockOps ops(F *f)
{
    f->provider=(MarvelOriginalScenePlayersOps){.ctx=f,.owns_scene=owns_scene,.owns_list=owns_list,.try_get_value=lookup,.find_step=step,.is_active_player_object=preferred};
    return (MarvelOriginalCutsceneLockOps){f,owns,roster,manager,players,enumerator,next,current,ready,scene,bind,lock,dispose};
}
static unsigned check(F base,const char *trace,bool expected)
{
    F f=base;MarvelOriginalCutsceneLockOps o=ops(&f);bool got=!expected;
    assert(marvel_original_cutscene_lock_ready(&o,&got)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&got==expected&&!strcmp(f.trace,trace)&&f.disposed);
    unsigned passed=1;
    for(unsigned i=1;i<=f.used;++i){
        F failure=base;failure.fail_at=i;o=ops(&failure);got=!expected;
        assert(marvel_original_cutscene_lock_ready(&o,&got)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&got!=expected);
        assert(!strncmp(failure.trace,trace,i));
        if(failure.entered)assert(failure.disposed);
        else assert(!failure.disposed);
        ++passed;
    }
    return passed;
}
int main(void)
{
    unsigned passed=0;F f={.valid=true};
    passed+=check(f,"MPENX",false);
    f.n=2;f.ready=0;f.present=3;f.locked=3;
    passed+=check(f,"MPENCRSDIALNCRSDIALNX",false);
    f.ready=2;passed+=check(f,"MPENCRSDIALNCRSDIALNX",true);
    f.locked=2;passed+=check(f,"MPENCRSDIALX",false);
    f.present=2;passed+=check(f,"MPENCRSDNCRSDIALNX",true);
    f.present=0;passed+=check(f,"MPENCRSDNCRSDNX",true);
    f.n=3;f.ready=1;f.present=7;f.locked=3;
    passed+=check(f,"MPENCRSDIALNCRSDIALNCRSDIALX",false);
    f=(F){.valid=true,.n=1,.wrong_binding=true};MarvelOriginalCutsceneLockOps o=ops(&f);bool got=true;
    assert(marvel_original_cutscene_lock_ready(&o,&got)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&got&&f.disposed&&!strcmp(f.trace,"MPENCRSX"));++passed;
    f=(F){.valid=false};o=ops(&f);
    assert(marvel_original_cutscene_lock_ready(&o,&got)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&got&&!f.used);++passed;
    printf("PASS %u shared original cutscene-lock readiness cases\n",passed);return 0;
}

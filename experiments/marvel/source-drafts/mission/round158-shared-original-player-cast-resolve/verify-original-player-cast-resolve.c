#include "marvel_original_player_cast_resolve.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
/* Abstract source-receiver/object reference tokens only, no product cast,
 * actor, roster, spawn, or input. */
typedef struct Probe {
    int cast_token,a,b,nonplayer;
    bool live,replace_backing,replace_previous,bad_iplayer;
    char fault,lose_after,trace[32];size_t n;
    MarvelOriginalCastGameObjectRef found,backing;
    MarvelOriginalCastIPlayerRef retained;
} Probe;
static MarvelOriginalPlayerCastRef ref(Probe*p){return (MarvelOriginalPlayerCastRef){&p->cast_token,9};}
static MarvelOriginalCastGameObjectRef obj(const void*p){return (MarvelOriginalCastGameObjectRef){p,p?11:0};}
static MarvelOriginalCastIPlayerRef player(const void*p){return (MarvelOriginalCastIPlayerRef){p,p?11:0};}
static bool owns(void*v,const MarvelOriginalPlayerCastRef*r){Probe*p=v;MarvelOriginalPlayerCastRef q=ref(p);return p->live&&marvel_original_player_cast_same(&q,r);}
static bool mark(Probe*p,char c){assert(p->n+1<sizeof p->trace);p->trace[p->n++]=c;p->trace[p->n]=0;if(p->lose_after==c)p->live=false;return p->fault!=c;}
static bool find(void*v,const MarvelOriginalPlayerCastRef*r,MarvelOriginalCastGameObjectRef*out)
{Probe*p=v;assert(owns(p,r));*out=p->found;return mark(p,'F');}
static bool set_object(void*v,const MarvelOriginalPlayerCastRef*r,MarvelOriginalCastGameObjectRef found)
{Probe*p=v;assert(owns(p,r)&&found.object==p->found.object&&found.lifetime==p->found.lifetime);p->backing=p->replace_backing?obj(&p->b):found;if(p->replace_previous)p->retained=player(&p->a);return mark(p,'B');}
static bool previous(void*v,const MarvelOriginalPlayerCastRef*r,MarvelOriginalCastIPlayerRef*out)
{Probe*p=v;assert(owns(p,r));*out=p->retained;return mark(p,'P');}
static bool backing(void*v,const MarvelOriginalPlayerCastRef*r,MarvelOriginalCastGameObjectRef*out)
{Probe*p=v;assert(owns(p,r));*out=p->backing;return mark(p,'G');}
static bool cast(void*v,MarvelOriginalCastGameObjectRef in,MarvelOriginalCastIPlayerRef*out)
{Probe*p=v;assert(p->live&&in.object==p->backing.object&&in.lifetime==p->backing.lifetime);*out=player(p->bad_iplayer?&p->a:in.object==&p->a||in.object==&p->b?in.object:0);return mark(p,'I');}
static bool set_player(void*v,const MarvelOriginalPlayerCastRef*r,MarvelOriginalCastIPlayerRef next)
{Probe*p=v;assert(owns(p,r));p->retained=next;return mark(p,'N');}
static MarvelOriginalPlayerCastResolveOps ops(Probe*p)
{return (MarvelOriginalPlayerCastResolveOps){p,owns,find,set_object,previous,backing,cast,set_player};}
static void trace(Probe*p,const char*s){assert(!strcmp(p->trace,s));}
static void clear(Probe*p){p->n=0;p->trace[0]=0;}
static void expect(Probe*p,const MarvelOriginalPlayerCastResolveResult*r,const void*old,const void*now)
{assert(r->previous_player.object==old&&r->previous_player.lifetime==(old?11:0)&&r->new_player.object==now&&r->new_player.lifetime==(now?11:0)&&r->original_return==(old!=0)&&p->retained.object==now);trace(p,"FBPGIN");}
int main(void){
    Probe p={.live=true};MarvelOriginalPlayerCastResolveOps op=ops(&p);MarvelOriginalPlayerCastRef r=ref(&p);MarvelOriginalPlayerCastResolveOwner o={0};MarvelOriginalPlayerCastResolveResult result={0};
    assert(marvel_original_player_cast_resolve(&o,&r,&result)==MARVEL_ORIGINAL_PLAYERCAST_UNAVAILABLE);trace(&p,"");
    assert(marvel_original_player_cast_resolve_bind(&o,&r,&op));assert(!marvel_original_player_cast_resolve_bind(&o,&r,&op));trace(&p,"");
    p.found=obj(&p.a);assert(marvel_original_player_cast_resolve(&o,&r,&result)==MARVEL_ORIGINAL_PLAYERCAST_RETURNED);expect(&p,&result,0,&p.a);
    clear(&p);p.found=obj(&p.b);assert(marvel_original_player_cast_resolve(&o,&r,&result)==MARVEL_ORIGINAL_PLAYERCAST_RETURNED);expect(&p,&result,&p.a,&p.b);
    clear(&p);p.found=obj(0);assert(marvel_original_player_cast_resolve(&o,&r,&result)==MARVEL_ORIGINAL_PLAYERCAST_RETURNED);expect(&p,&result,&p.b,0);
    clear(&p);p.found=obj(0);assert(marvel_original_player_cast_resolve(&o,&r,&result)==MARVEL_ORIGINAL_PLAYERCAST_RETURNED);expect(&p,&result,0,0);
    clear(&p);p.found=obj(&p.nonplayer);assert(marvel_original_player_cast_resolve(&o,&r,&result)==MARVEL_ORIGINAL_PLAYERCAST_RETURNED);expect(&p,&result,0,0);
    /* Verify exact current backing reread and old property read after
     * base callback, not premature cache or inferred newly found value. */
    clear(&p);p.found=obj(&p.a);p.replace_backing=true;p.replace_previous=true;
    assert(marvel_original_player_cast_resolve(&o,&r,&result)==MARVEL_ORIGINAL_PLAYERCAST_RETURNED);expect(&p,&result,&p.a,&p.b);
    clear(&p);MarvelOriginalPlayerCastRef wrong=r;wrong.lifetime++;assert(marvel_original_player_cast_resolve(&o,&wrong,&result)==MARVEL_ORIGINAL_PLAYERCAST_UNAVAILABLE);trace(&p,"");
    for(size_t i=0;i<6;++i){
        Probe x={.live=true};x.found=obj(&x.a);x.fault="FBPGIN"[i];MarvelOriginalPlayerCastResolveOps xo=ops(&x);MarvelOriginalPlayerCastRef xr=ref(&x);MarvelOriginalPlayerCastResolveOwner xown={0};
        assert(marvel_original_player_cast_resolve_bind(&xown,&xr,&xo));MarvelOriginalPlayerCastResolveResult out={.previous_player=player(&x.b),.new_player=player(&x.b),.original_return=true};
        assert(marvel_original_player_cast_resolve(&xown,&xr,&out)==MARVEL_ORIGINAL_PLAYERCAST_INCOMPLETE&&xown.failed);
        assert(out.previous_player.object==&x.b&&out.new_player.object==&x.b&&out.original_return);assert(x.n==i+1&&!strncmp(x.trace,"FBPGIN",x.n));
        size_t prior=x.n;assert(marvel_original_player_cast_resolve(&xown,&xr,&out)==MARVEL_ORIGINAL_PLAYERCAST_UNAVAILABLE&&x.n==prior);
    }
    for(unsigned i=0;i<3;++i){
        Probe x={.live=true};x.found=obj(&x.b);if(i==0)x.bad_iplayer=true;if(i==1)x.found.lifetime=0;if(i==2)x.lose_after='B';
        MarvelOriginalPlayerCastResolveOps xo=ops(&x);MarvelOriginalPlayerCastRef xr=ref(&x);MarvelOriginalPlayerCastResolveOwner xown={0};MarvelOriginalPlayerCastResolveResult out={0};
        assert(marvel_original_player_cast_resolve_bind(&xown,&xr,&xo));assert(marvel_original_player_cast_resolve(&xown,&xr,&out)==MARVEL_ORIGINAL_PLAYERCAST_INCOMPLETE&&xown.failed);
        assert(!out.previous_player.object&&!out.new_player.object&&!out.original_return);trace(&x,i==0?"FBPGI":i==1?"F":"FB");
    }
    Probe x={.live=true};MarvelOriginalPlayerCastResolveOps xo=ops(&x);MarvelOriginalPlayerCastRef xr=ref(&x);MarvelOriginalPlayerCastResolveOwner xown={0};xo.as_iplayer=0;
    assert(!marvel_original_player_cast_resolve_bind(&xown,&xr,&xo));trace(&x,"");
    puts("PASS original PlayerCast.ResolvePlayer ordering, previous/new/null/nonplayer, repeat, wrong identity and six callback failures; no product cast/actor");
    return 0;
}
